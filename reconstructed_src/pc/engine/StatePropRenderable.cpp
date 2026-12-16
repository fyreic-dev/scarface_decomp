// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropRenderable.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::StatePropRenderable::vfunc_03 (0x00477D10, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::StatePropRenderable::vfunc_03 (0x00477D10, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00477C50(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class StatePropRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual StatePropRenderable* vfunc_03(int a1);
};

StatePropRenderable* StatePropRenderable::vfunc_03(int a1)
{
    sub_00477C50();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::StatePropRenderable::vfunc_09 (0x00478070, 225 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards an input value to list objects under the first entry's flags, calls follow-up methods, and optionally updates its retained reference.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00478070.cpp --va 0x00478070 --bin pc --match sub_00478070@Class_00478070
// bin: pc
// what: Forwards an input value to list objects under the first entry's flags, calls follow-up methods, and optionally updates its retained reference.
// va: 0x00478070
// tool: floor-recovery
// how: read

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int);
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    void sub_0043C710(int);
    void sub_0043C730();
};

extern "C" char DAT_0070D338[];
struct Class_0043C730 {int value; void sub_0043C710(int); void sub_0043C730(); Class_0043C730(int n){sub_0043C710(n);} ~Class_0043C730(){sub_0043C730();}};

class Class_00478070
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    void sub_00478070(int a1);
    Object* sub_00473FC0(int);
    void sub_00473CC0();
    int sub_00473FE0();
    char m_pad04[0x84];
    bool sub_00477E10();
    bool m_Field88; // +0x88
    char m_pad89[0x7];
    bool m_Field90; // +0x90
};

void Class_00478070::sub_00478070(int a1){
 if(m_Field88){
  Object*p=sub_00473FC0(0);
  if(sub_00477E10()){
   {Class_0043C730 lock(8);p->vfunc_08(*(int*)(a1+8),0);}
   vfunc_14();
   int count=sub_00473FE0();
   for(int i=1;i<count;++i){Object*q=sub_00473FC0(i);if(q)q->vfunc_08(*(int*)(a1+8),0);}
   p->vfunc_14();
  }
 }
 if(m_Field90)sub_00473CC0();
}

