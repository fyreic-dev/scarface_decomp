// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SequenceAction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::SequenceAction::vfunc_08 (0x00649170, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up an eligible target and applies the value obtained from the source.
// ============================================================================
// bin: pc
// va: 0x00649170
// what: Looks up an eligible target and applies the value obtained from the source.
// how: read
// tool: gpt-6-luna
struct Ch;
struct X { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual int f11(Ch*); };
struct Ch { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual int f4(int); };
struct Y { void sub_006440F0(Ch*,int); };
struct Helper { bool sub_00644710(Ch*,int); };
struct Mid { char pad00[0x18]; X* m18; int m1c; Helper h20; };
struct Self { char pad00[8]; Mid* volatile m08; Ch* m0c; void sub_00649170(); };
void Self::sub_00649170() {
 if(m08->h20.sub_00644710(m0c,0)) {
  X* x=m08->m18;
  if(x) {
   Y* y=(Y*)(int)x->f11(m0c);
   if(y) {
    int r4=m08->m1c;
    int value=m0c->f4(r4);
    y->sub_006440F0(m0c,value);
   }
  }
 }
}

// ============================================================================
// [VERIFIED] fight::SequenceAction::vfunc_03 (0x00649470, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::SequenceAction::vfunc_03 (0x00649470, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00649260(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace fight {

class SequenceAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SequenceAction* vfunc_03(int a1);
};

SequenceAction* SequenceAction::vfunc_03(int a1)
{
    sub_00649260();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] fight::SequenceAction::vfunc_04 (0x006E5E70, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::SequenceAction::vfunc_04 (Proto 0x0026E750), which was matched first;
// its addresses and names were swapped for this function's.
// fight::SequenceAction::vfunc_04 (Proto 0x006E5E70, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
};

namespace fight {

class SequenceAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    char m_pad04[0x8];
    Field0C* m_Field0C; // +0x0C
};

void SequenceAction::vfunc_04()
{
    m_Field0C->vfunc_07();
}

}

