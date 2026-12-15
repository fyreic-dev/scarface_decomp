// t_i8: placement-new constructor, result through a named local.
extern "C" void* __cdecl AllocI8(unsigned int size);
inline void* operator new(unsigned int, void* place) { return place; }
struct ClassI8 { ClassI8(int a1); int m_X; };
struct DevI8 { virtual void* vfunc_07(int a1); int m_Field10; };
void* DevI8::vfunc_07(int a1)
{
    void* mem = AllocI8(0x4B8);
    if (mem) {
        ClassI8* o = new (mem) ClassI8(m_Field10);
        return o;
    }
    return 0;
}
