// t_f6: 0x292320 shape with float callee and float caller, direct return in branch.
extern "C" int __cdecl AllocF6(int size);
struct ClassF6 { float sub_f6(int a1); };
struct DevF6 { virtual float vfunc_07(int a1); int m_Field10; };
float DevF6::vfunc_07(int a1)
{
    int t1 = AllocF6(0x4B8);
    if (t1) {
        return ((ClassF6*)t1)->sub_f6(m_Field10);
    }
    return 0.0f;
}
