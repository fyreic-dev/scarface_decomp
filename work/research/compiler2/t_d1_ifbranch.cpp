// t_d1: 0x292320 shape baseline. Result returned from inside an if branch.
extern "C" int __cdecl AllocD1(int size);
struct ClassD1 { int sub_d1(int a1); };
struct DevD1 { virtual int vfunc_07(int a1); int m_Field10; };
int DevD1::vfunc_07(int a1)
{
    int t1 = AllocD1(0x4B8);
    if (t1) {
        return ((ClassD1*)t1)->sub_d1(m_Field10);
    }
    return 0;
}
