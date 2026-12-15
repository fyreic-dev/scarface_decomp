// t_c1: 0x260660 shape baseline. Member caller (thiscall, ret 4) calls virtual on a global object.
struct ObjC1 { virtual void vfunc_c1(int a1); };
extern "C" ObjC1* DAT_GC1;
struct LightC1 { virtual void vfunc_11(int a1); int m_Field10; };
void LightC1::vfunc_11(int a1)
{
    DAT_GC1->vfunc_c1(m_Field10);
}
