// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/PauseMenuPageControllerItem.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageController::PauseMenuPageControllerItem::vfunc_05 (0x005E2230, 294 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries settings for an entry and applies them to its flag and two optional display objects, saving the resulting state.
// ============================================================================
// bin: pc
// va: 0x005E2230
// what: Queries settings for an entry and applies them to its flag and two optional display objects, saving the resulting state.
// tool: gpt-6.1-sol
// how: read

struct Arg { char pad[8]; int id; void sub_005C4510(int); };
extern "C" {
 int __cdecl sub_00491A70(const char*, int);
 bool __cdecl IsNonEmptyNonExcludedName(int);
 extern char DAT_00757C1C, DAT_00757BF8, DAT_00757BD8, DAT_00757BB0, DAT_00757B88, DAT_00757B68;
}
struct VObj {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual void v16(); virtual void v17(int); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
 virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
 virtual void v32(); virtual void v33(int,int); virtual void v34(int*,int*); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(int,int,int);
};
struct Self {
 char pad[0x34];
 VObj* p34;
 VObj* p38;
 char pad2[8];
 bool p44;
 void sub_005E2230(Arg* a);
};
void Self::sub_005E2230(Arg* a) {
 int id = a->id;
 bool f1 = IsNonEmptyNonExcludedName(sub_00491A70((const char*)&DAT_00757C1C, id));
 a->sub_005C4510(*(int*)&f1);
 unsigned char f2 = IsNonEmptyNonExcludedName(sub_00491A70((const char*)&DAT_00757BF8, id));
 int ebp = sub_00491A70((const char*)&DAT_00757BD8, id);
 if (p34) {
  int a14=0;
  int a18 = 0;
  p34->v34(&a14, &a18);
  int v = f2 ? 0xe6 : 0xd2;
  p34->v33(v, a18);
  p34->v39(ebp, 0, 0);
 }
 bool f3 = IsNonEmptyNonExcludedName(sub_00491A70((const char*)&DAT_00757BB0, id));
 bool f4 = IsNonEmptyNonExcludedName(sub_00491A70((const char*)&DAT_00757B88, id));
 int edi = sub_00491A70((const char*)&DAT_00757B68, id);
 if (p38) {
  p38->v17(1);
  if (f4) p38->v39(edi, 0, 1);
  else p38->v39(edi, 0, 0);
 }
 p44 = f3;
}

// ============================================================================
// [VERIFIED] PauseMenuPageController::PauseMenuPageControllerItem::vfunc_01 (0x005E2580, 93 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Highlights a controller pause menu item, passing its on/off byte to both toggles.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E2580.cpp --va 0x005E2580 --bin pc --match '?sub_005E2580@'
// bin: pc
// va: 0x005E2580
// what: Highlights a controller pause menu item, passing its on/off byte to both toggles.
// how: clean room, written from docs/cleanroom/SPEC-048-pause-menu-pages-and-items.md section 1
// tool: claude-opus-5-5

struct Colour3
{
    unsigned char m_Field00;
    unsigned char m_Field01;
    unsigned char m_Field02;
    unsigned char m_Field03;
};
extern Colour3 DAT_007D597C;

class MenuText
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
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29(unsigned char alpha);
    virtual void vfunc_30();
    virtual void vfunc_31(unsigned char a, unsigned char b, unsigned char c);
};
class MenuToggle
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
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(bool value);
};

namespace PauseMenuPageController
{
    class PauseMenuPageControllerItem
    {
    public:
        void sub_005E2580();
        char m_pad00[0x30];
        MenuText* m_Field30;        // +0x30
        MenuText* m_Field34;        // +0x34
        char m_pad38[0x3C - 0x38];
        MenuToggle* m_Field3C;      // +0x3C
        MenuToggle* m_Field40;      // +0x40
        bool m_Field44;             // +0x44
    };
}

void PauseMenuPageController::PauseMenuPageControllerItem::sub_005E2580()
{
    if (m_Field34)
        m_Field34->vfunc_31(DAT_007D597C.m_Field02, DAT_007D597C.m_Field01, DAT_007D597C.m_Field00);
    if (m_Field30)
        m_Field30->vfunc_29(150);
    if (m_Field3C)
        m_Field3C->vfunc_17(m_Field44);
    if (m_Field40)
        m_Field40->vfunc_17(m_Field44);
}

