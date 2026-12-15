// t_c3: same as t_c1 but the argument goes through a named local first.
struct ObjC3 { virtual void vfunc_c3(int a1); };
extern "C" ObjC3* DAT_GC3;
struct LightC3 { virtual void vfunc_11(int a1); int m_Field10; };
void LightC3::vfunc_11(int a1)
{
    int v = m_Field10;
    DAT_GC3->vfunc_c3(v);
}
