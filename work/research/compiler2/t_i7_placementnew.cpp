// t_i7: 0x292320 shape as placement-new constructor call, pointer return.
extern "C" void* __cdecl AllocI7(unsigned int size);
inline void* operator new(unsigned int, void* place) { return place; }
struct ClassI7 { ClassI7(int a1); int m_X; };
struct DevI7 { virtual void* vfunc_07(int a1); int m_Field10; };
void* DevI7::vfunc_07(int a1)
{
    void* mem = AllocI7(0x4B8);
    if (mem) {
        return new (mem) ClassI7(m_Field10);
    }
    return 0;
}
