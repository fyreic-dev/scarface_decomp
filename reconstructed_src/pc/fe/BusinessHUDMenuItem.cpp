// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/BusinessHUDMenuItem.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BusinessHUD::BusinessHUDMenuItem::vfunc_00 (0x005B43A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// BusinessHUD::BusinessHUDMenuItem::vfunc_00 (0x005B43A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005B1FC0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace BusinessHUD {

class BusinessHUDMenuItem
{
public:
    virtual BusinessHUDMenuItem* vfunc_00(int a1);
};

BusinessHUDMenuItem* BusinessHUDMenuItem::vfunc_00(int a1)
{
    sub_005B1FC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] BusinessHUD::BusinessHUDMenuItem::vfunc_05 (0x005B43C0, 169 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Formats a value for two optional controls and sets visibility from the input flag.
// ============================================================================
// bin: pc
// va: 0x005B43C0
// what: Formats a value for two optional controls and sets visibility from the input flag.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_005B43C0.cpp --va 0x005B43C0 --bin pc --match sub_005B43C0@Owner
extern "C" const char* __cdecl sub_00491A70(const char*,int);
extern "C" int (__cdecl *DAT_0072F1F0)(const char*);
extern "C" char DAT_00750B5C[], DAT_00750B48[], DAT_00750B2C[];
struct First {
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
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29();
virtual void v30();
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39(const char*,int,int);
};
struct Vector { int* begin; int* end; int* cap; int bytes() { return (end-begin)<<2; } };
struct Collection { char pad[0x34]; Vector vec; };
struct Second {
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
virtual void v17(bool);
char pad[0x24]; Collection* collection;
void sub_00438190(int);
};
struct Arg { char pad[12]; int value; unsigned char flag; };
struct Owner {
 char pad[0x34]; First* first; Second* second;
 void sub_005B43C0(Arg*);
};
void Owner::sub_005B43C0(Arg* a) {
 unsigned char flag=a->flag;
 int value=a->value;
 if (first) {
  if (flag) first->v39(sub_00491A70(DAT_00750B5C,value),0,0);
  else first->v39(DAT_00750B48,0,0);
 }
 Second* p=second;
 if (p) {
  if (flag && p->collection->vec.bytes() >4)
   second->sub_00438190(DAT_0072F1F0(sub_00491A70(DAT_00750B2C,value)));
  second->v17(flag!=0);
 }
}

// ============================================================================
// [VERIFIED] BusinessHUD::BusinessHUDMenuItem::vfunc_01 (0x005D0910, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as InvSelectionHUD::InvMenuItem::vfunc_02 (0x001A5530), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005D0910
// what: Starts the inventory menu item's embedded animation one way, using its preset values.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual int Unk_02(int);
};

extern "C" int DAT_00753B38;
extern "C" int DAT_00753B34;
extern "C" int DAT_00753B3C;
struct C_005db220 { void sub_005DB220(unsigned int, unsigned int, unsigned int, unsigned int); };

extern "C" void __fastcall sub_005D0910(char* value, int unused)
{
    int value2 = DAT_00753B3C;
    int value3 = DAT_00753B38;
    int ptr = (int)value + 12;
    ((C_005db220*)ptr)->sub_005DB220((unsigned int)value3, (unsigned int)DAT_00753B34, (unsigned int)value2, (unsigned int)0);
    ((VObject*)ptr)->Unk_02(1);
    return;
}

// ============================================================================
// [VERIFIED] BusinessHUD::BusinessHUDMenuItem::vfunc_02 (0x005D0940, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as InvSelectionHUD::InvMenuItem::vfunc_02 (0x001A5530), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005D0940
// what: Starts the inventory menu item's embedded animation one way, using its preset values.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual int Unk_02(int);
};

extern "C" int DAT_00753B34;
extern "C" int DAT_00753B38;
extern "C" int DAT_00753B3C;
struct C_005db220 { void sub_005DB220(unsigned int, unsigned int, unsigned int, unsigned int); };

extern "C" void __fastcall sub_005D0940(char* value, int unused)
{
    int value2 = DAT_00753B3C;
    int value3 = DAT_00753B34;
    int ptr = (int)value + 12;
    ((C_005db220*)ptr)->sub_005DB220((unsigned int)value3, (unsigned int)DAT_00753B38, (unsigned int)value2, (unsigned int)0);
    ((VObject*)ptr)->Unk_02(1);
    return;
}

