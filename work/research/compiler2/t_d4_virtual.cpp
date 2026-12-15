// t_d4: same as t_d1 but the callee is virtual (call through vtable).
extern "C" int __cdecl AllocD4(int size);
struct ClassD4 { virtual int sub_d4(int a1); };
struct DevD4 { virtual int vfunc_07(int a1); int m_Field10; };
int DevD4::vfunc_07(int a1)
{
    int t1 = AllocD4(0x4B8);
    if (t1) {
        return ((ClassD4*)t1)->sub_d4(m_Field10);
    }
    return 0;
}
