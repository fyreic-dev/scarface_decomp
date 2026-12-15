// t_f12: 0x2DDB0/0x260660 twin shape: __cdecl caller (ret 0), virtual thiscall callee (ret 4).
struct ObjF12 { virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_f12(int a1); };
void __cdecl caller_f12(int a1, int a2, int a3)
{
    ((ObjF12*)a1)->vfunc_f12(*(int*)(a3 + 4));
}
