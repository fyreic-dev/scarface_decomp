// t_d3: same as t_d1 but the member callee's body is defined above the caller.
extern "C" int __cdecl AllocD3(int size);
extern "C" int DAT_GD3;
struct ClassD3 { int sub_d3(int a1); int m_X; };
int ClassD3::sub_d3(int a1) { return DAT_GD3 + a1 + m_X; }
struct DevD3 { virtual int vfunc_07(int a1); int m_Field10; };
int DevD3::vfunc_07(int a1)
{
    int t1 = AllocD3(0x4B8);
    if (t1) {
        return ((ClassD3*)t1)->sub_d3(m_Field10);
    }
    return 0;
}
