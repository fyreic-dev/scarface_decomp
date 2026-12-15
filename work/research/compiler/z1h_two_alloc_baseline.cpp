// Probe z1h: the parked 0x271180 shape in miniature: memset, allocate+Assign,
// then AddHandler(new DefaultHandler) with an inline AddHandler (memcpy shift).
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

struct DefaultHandler : Handler
{
    DefaultHandler();
    virtual void vfunc_02();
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
    void AddHandler(Handler* handler)
    {
        if (handler)
        {
            memcpy(&m_Handlers[1], &m_Handlers[0], m_Count * sizeof(Handler*));
            m_Handlers[0] = handler;
            handler->vfunc_00();
            m_Count++;
        }
    }
    unsigned int m_Count;        // +0x08
    Handler* m_Handlers[8];      // +0x0C
    Handler* m_Extra;            // +0x2C
};

Loader::Loader()
    : m_Count(0), m_Extra(0)
{
    memset(m_Handlers, 0, sizeof(m_Handlers));
    Handler* p = 0;
    if (void* block = Handler::operator new(sizeof(Handler)))
        p = ::new (block) Handler;
    Assign(m_Extra, p);
    AddHandler(new DefaultHandler);
}
