// t_i13: callee body touches only memory through ecx (eax preserved), caller returns t1.
extern "C" int __cdecl AllocI13(int size);
struct ClassI13 { __declspec(noinline) void sub_i13(int a1); int m_X; int m_Y; };
void ClassI13::sub_i13(int a1) { m_X = 7; m_Y = 9; }
struct DevI13 { virtual int vfunc_07(int a1); int m_Field10; };
int DevI13::vfunc_07(int a1)
{
    int t1 = AllocI13(0x4B8);
    if (t1) {
        ((ClassI13*)t1)->sub_i13(m_Field10);
        return t1;
    }
    return 0;
}
