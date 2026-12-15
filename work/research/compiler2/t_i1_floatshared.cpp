// t_i1: 0x292320 shape, float result local shared by both paths.
extern "C" int __cdecl AllocI1(int size);
struct ClassI1 { float sub_i1(int a1); };
struct DevI1 { virtual float vfunc_07(int a1); int m_Field10; };
float DevI1::vfunc_07(int a1)
{
    int t1 = AllocI1(0x4B8);
    float r = 0.0f;
    if (t1) {
        r = ((ClassI1*)t1)->sub_i1(m_Field10);
    }
    return r;
}
