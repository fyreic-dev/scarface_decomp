// t_d2: same as t_d1 but branch result goes through a named local.
extern "C" int __cdecl AllocD2(int size);
struct ClassD2 { int sub_d2(int a1); };
struct DevD2 { virtual int vfunc_07(int a1); int m_Field10; };
int DevD2::vfunc_07(int a1)
{
    int t1 = AllocD2(0x4B8);
    if (t1) {
        int r = ((ClassD2*)t1)->sub_d2(m_Field10);
        return r;
    }
    return 0;
}
