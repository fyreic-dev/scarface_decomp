// Probe z1k: parked 0x271180 shape in miniature -- the allocated object is a
// generator loader with its own handler list; AddHandler is called through it.
extern "C" void* __cdecl Alloc(unsigned int size);
extern "C" void* __cdecl memset(void* dst, int value, unsigned int size);
#pragma intrinsic(memset)
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int size);
#pragma function(memcpy)
inline void* operator new(unsigned int, void* place) { return place; }

struct Base
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    int m_Count;
    Base() : m_Count(0) {}
};

struct Handler : Base
{
    Handler();
    static void* operator new(unsigned int size) { return Alloc(size); }
};

struct DefaultDefaultHandler : Handler
{
    DefaultDefaultHandler();
    virtual void vfunc_02();
};

struct GenBase : Base
{
    GenBase();
};

struct GeneratorLoader : GenBase
{
    GeneratorLoader() : m_HandlerCount(0)
    {
        memset(m_Handlers, 0, sizeof(m_Handlers));
    }
    static void* operator new(unsigned int size) { return Alloc(size); }
    virtual void vfunc_02();
    void AddHandler(Handler* handler)
    {
        if (handler)
        {
            memcpy(&m_Handlers[1], &m_Handlers[0], m_HandlerCount * sizeof(Handler*));
            m_Handlers[0] = handler;
            handler->vfunc_00();
            m_HandlerCount++;
        }
    }
    unsigned int m_HandlerCount;   // +0x08
    Handler* m_Handlers[8];        // +0x0C
};

template <class T> inline void Assign(T*& slot, T* value)
{
    if (value)
        value->vfunc_00();
    if (slot)
        slot->vfunc_01();
    slot = value;
}

struct LoaderBase : Base
{
    LoaderBase();
};

struct Loader : LoaderBase
{
    Loader();
    unsigned int m_HandlerCount;          // +0x08
    Handler* m_Handlers[8];               // +0x0C (this loader's own list, cleared in body)
    GeneratorLoader* m_Generators;        // +0x2C
};

Loader::Loader()
    : m_HandlerCount(0), m_Generators(0)
{
    memset(m_Handlers, 0, sizeof(m_Handlers));
    GeneratorLoader* p = 0;
    if (void* block = GeneratorLoader::operator new(sizeof(GeneratorLoader)))
        p = ::new (block) GeneratorLoader;
    Assign(m_Generators, p);
    m_Generators->AddHandler(new DefaultDefaultHandler);
}
