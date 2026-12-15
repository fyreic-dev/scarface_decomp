// t_i2: 0x292320 shape, int result local shared by both paths (control).
extern "C" int __cdecl AllocI2(int size);
struct ClassI2 { int sub_i2(int a1); };
struct DevI2 { virtual int vfunc_07(int a1); int m_Field10; };
int DevI2::vfunc_07(int a1)
{
    int t1 = AllocI2(0x4B8);
    int r = 0;
    if (t1) {
        r = ((ClassI2*)t1)->sub_i2(m_Field10);
    }
    return r;
}
