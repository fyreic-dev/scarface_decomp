// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ExitConditionAction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ExitConditionAction::vfunc_07 (0x004190F0, 282 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: With a provider and eligible bounds, orders the bounds and stores a random interpolated value, then returns true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004190F0.cpp --va 0x004190F0 --bin pc --match sub_004190F0@Self
// bin: pc
// what: With a provider and eligible bounds, orders the bounds and stores a random interpolated value, then returns true.
// va: 0x004190F0
// tool: floor-recovery
// how: read

extern "C" float DAT_0072F994,DAT_00763FFC,DAT_007644EC;
struct Class_006604D0 { int a,b; Class_006604D0(int); float sub_00418F80() throw(); };
struct Provider { float sub_004152B0(); };
struct Value {
 virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual float v25();
virtual void v26(float);
 char pad4[32]; float lower,upper;
};
inline void setUpper(Value* p,float f){p->upper=f;}
struct Self { int a,b;Value* value;char padc[8];float output;int pad18;Provider* provider;bool sub_004190F0(int); };
bool Self::sub_004190F0(int) {
 if(provider && value->lower>DAT_0072F994 && value->upper>DAT_0072F994) {
  if(value->upper<value->lower) {
   float temp=value->lower;value->lower=value->upper;setUpper(value,temp);
  }
  if(value->v25()<DAT_0072F994) value->v26(provider->sub_004152B0());
  float lower=value->lower;
  float span=value->upper-lower;
  static Class_006604D0 DAT_007FD52C(0);
  float r=DAT_007FD52C.sub_00418F80();
  if(r<=DAT_0072F994 || r>DAT_00763FFC) r=DAT_007644EC;
  output=r*span+value->lower;
 }
 return true;
}

// ============================================================================
// [VERIFIED] ExitConditionAction::vfunc_08 (0x00419370, 35 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Triggers an action on a linked item when its stored value matches a fixed constant.
// ============================================================================
// bin: pc
// va: 0x00419370
// what: Triggers an action on a linked item when its stored value matches a fixed constant.
// tool: claude-haiku
extern "C" float DAT_007495E8;
extern "C" void __stdcall sub_00418F10(int);

class Class_00419370
{
public:
    void sub_00419370();
    char m_pad00[0x8];
    int m_Field08; // +0x08
    char m_pad0C[0xC];
    int m_Field18; // +0x18
};

void Class_00419370::sub_00419370()
{
    if (m_Field18) {
        if (*(float*)(m_Field08 + 44) == DAT_007495E8) {
            sub_00418F10(m_Field18);
        }
    }
}

// ============================================================================
// [VERIFIED] ExitConditionAction::vfunc_03 (0x004193A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ExitConditionAction::vfunc_03 (0x004193A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00419070(void);
extern "C" void __cdecl sub_0043CE70(int);

class ExitConditionAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ExitConditionAction* vfunc_03(int a1);
};

ExitConditionAction* ExitConditionAction::vfunc_03(int a1)
{
    sub_00419070();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

