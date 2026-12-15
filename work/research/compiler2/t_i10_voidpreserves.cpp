// t_i10: 0x292320 hypothesis: void member callee defined above (noinline, leaves eax alone),
// caller calls it as a statement and returns the allocation pointer.
extern "C" int __cdecl AllocI10(int size);
extern "C" int DAT_GI10;
struct ClassI10 { __declspec(noinline) void sub_i10(int a1); int m_X; };
void ClassI10::sub_i10(int a1) { m_X += DAT_GI10; }
struct DevI10 { virtual int vfunc_07(int a1); int m_Field10; };
int DevI10::vfunc_07(int a1)
{
    int t1 = AllocI10(0x4B8);
    if (t1) {
        ((ClassI10*)t1)->sub_i10(m_Field10);
        return t1;
    }
    return 0;
}
