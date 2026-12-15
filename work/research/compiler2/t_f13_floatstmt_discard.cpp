// t_f13: float virtual callee called as a statement in a void member caller (control).
struct ObjF13 { virtual float vfunc_f13(int a1); };
extern "C" ObjF13* DAT_GF13;
struct LightF13 { virtual void vfunc_11(int a1); int m_Field10; };
void LightF13::vfunc_11(int a1)
{
    DAT_GF13->vfunc_f13(m_Field10);
}
