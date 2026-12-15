// Probe z1f: like z1a, but one named zero local feeds the memset and the pointer.
extern "C" void* __cdecl Alloc(unsigned int size);
extern "C" void* __cdecl memset(void* dst, int value, unsigned int size);
#pragma intrinsic(memset)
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
    unsigned int m_Count;        // +0x08
    Handler* m_Handlers[8];      // +0x0C
    Handler* m_Extra;            // +0x2C
};

Loader::Loader()
    : m_Count(0), m_Extra(0)
{
    unsigned int zero = 0;
    memset(m_Handlers, zero, sizeof(m_Handlers));
    Handler* p = (Handler*)zero;
    if (void* block = Handler::operator new(sizeof(Handler)))
        p = ::new (block) Handler;
    Assign(m_Extra, p);
}
