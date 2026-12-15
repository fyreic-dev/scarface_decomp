// t_f5: 0x292320 shape with float callee and float caller, named local in branch.
extern "C" int __cdecl AllocF5(int size);
struct ClassF5 { float sub_f5(int a1); };
struct DevF5 { virtual float vfunc_07(int a1); int m_Field10; };
float DevF5::vfunc_07(int a1)
{
    int t1 = AllocF5(0x4B8);
    if (t1) {
        float r = ((ClassF5*)t1)->sub_f5(m_Field10);
        return r;
    }
    return 0.0f;
}
