// t_c2: same as t_c1 but callee is a COM-style __stdcall virtual (this on the stack).
struct ObjC2 { virtual void __stdcall vfunc_c2(int a1); };
extern "C" ObjC2* DAT_GC2;
struct LightC2 { virtual void vfunc_11(int a1); int m_Field10; };
void LightC2::vfunc_11(int a1)
{
    DAT_GC2->vfunc_c2(m_Field10);
}
