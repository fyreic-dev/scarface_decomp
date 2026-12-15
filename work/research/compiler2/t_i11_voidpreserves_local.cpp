// t_i11: same as t_i10 but the returned pointer goes through a named local.
extern "C" int __cdecl AllocI11(int size);
extern "C" int DAT_GI11;
struct ClassI11 { __declspec(noinline) void sub_i11(int a1); int m_X; };
void ClassI11::sub_i11(int a1) { m_X += DAT_GI11; }
struct DevI11 { virtual int vfunc_07(int a1); int m_Field10; };
int DevI11::vfunc_07(int a1)
{
    int t1 = AllocI11(0x4B8);
    if (t1) {
        ((ClassI11*)t1)->sub_i11(m_Field10);
        int r = t1;
        return r;
    }
    return 0;
}
