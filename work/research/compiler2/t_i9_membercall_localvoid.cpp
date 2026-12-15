// t_i9: control - int member call in branch, result assigned to local declared above if.
extern "C" int __cdecl AllocI9(int size);
struct ClassI9 { int sub_i9(int a1); };
struct DevI9 { virtual int vfunc_07(int a1); int m_Field10; };
int DevI9::vfunc_07(int a1)
{
    int t1 = AllocI9(0x4B8);
    int r = 0;
    if (t1) {
        r = ((ClassI9*)t1)->sub_i9(m_Field10);
        return r;
    }
    return r;
}
