// t_i12: like t_i10 but callee body leaves eax alone (works in edx), caller returns t1.
extern "C" int __cdecl AllocI12(int size);
extern "C" int DAT_GI12;
struct ClassI12 { __declspec(noinline) void sub_i12(int a1); int m_X; int m_Y; };
void ClassI12::sub_i12(int a1) { m_X = a1 + m_Y + DAT_GI12; }
struct DevI12 { virtual int vfunc_07(int a1); int m_Field10; };
int DevI12::vfunc_07(int a1)
{
    int t1 = AllocI12(0x4B8);
    if (t1) {
        ((ClassI12*)t1)->sub_i12(m_Field10);
        return t1;
    }
    return 0;
}
