// t_c4: same as t_c1 but the virtual callee's body is defined above the caller.
struct ObjC4 { virtual void vfunc_c4(int a1); };
extern "C" ObjC4* DAT_GC4;
extern "C" int DAT_GC4B;
void ObjC4::vfunc_c4(int a1) { DAT_GC4B += a1; }
struct LightC4 { virtual void vfunc_11(int a1); int m_Field10; };
void LightC4::vfunc_11(int a1)
{
    DAT_GC4->vfunc_c4(m_Field10);
}
