// t_i3: 0x292320 shape, float caller, else branch written return 0 (int literal).
extern "C" int __cdecl AllocI3(int size);
struct ClassI3 { float sub_i3(int a1); };
struct DevI3 { virtual float vfunc_07(int a1); int m_Field10; };
float DevI3::vfunc_07(int a1)
{
    int t1 = AllocI3(0x4B8);
    if (t1) {
        float r = ((ClassI3*)t1)->sub_i3(m_Field10);
        return r;
    }
    return 0;
}
