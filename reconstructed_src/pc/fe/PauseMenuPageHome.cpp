// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageHome.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageHome::vfunc_00 (0x005E32A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageHome::vfunc_00 (0x005E32A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AA70[];

class PauseMenuPageHome
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageHome::vfunc_00()
{
    return DAT_0082AA70;
}

// ============================================================================
// [VERIFIED] PauseMenuPageHome::vfunc_63 (0x005E32B0, 187 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E32B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E32B0.cpp --va 0x005E32B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_63@PauseMenuPageHome@@|vfunc_63@PauseMenuPageHome@' --size 187

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005E32B0 (PC 0x005E32B0, 187 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005E32B0_2 {
    char pad_00[0x8]; /* off 0x0 */
    int unk8;         /* off 0x8 */
};

struct Unk_005E32B0_3 {
    char pad_00[0x78];   /* off 0x0 */
    unsigned char unk78; /* off 0x78 */
};

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int, int);
    virtual int vfunc_07();
    void sub_004310C0(int, int, int);
    void sub_005D9F50(int, int, int, int);
    void sub_005DAAE0(int, int, int, int, int, int, int, int);
    int sub_005E1760(int);
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_0073940C[];
extern "C" char DAT_00758590[];
extern "C" char DAT_007586C0[];
extern "C" char DAT_007586D8[];
extern "C" int DAT_0082A2A8;
extern "C" int __cdecl sub_00430570(void);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" int __cdecl sub_005E14B0(void);

class Class_005E32B0 {
  public:
    void sub_005E32B0();
    char m_pad00[0x68]; /* off 0x0 */
    Object *m_Field68;  /* off 0x68 */
    char m_pad6C[0x10]; /* off 0x6C */
    int m_Field7C;      /* off 0x7C */
};

void Class_005E32B0::sub_005E32B0() {
    int value;
    int ptr;

    if (m_Field68) {
        value = ((Unk_005E32B0_2 *)m_Field68->vfunc_07())->unk8;
        if (value == 10) {
            ptr = DAT_0082A2A8;
            if (ptr) {
                ((Object *)ptr)
                    ->sub_005D9F50((int)DAT_007586D8, (int)DAT_0072FC64, (int)DAT_0072FC64, (int)DAT_0072FC64);
                ((Object *)ptr)->sub_005DAAE0((int)DAT_0072FC64, (int)DAT_007586C0, 1, 6, 0, 0, 0, 0);
            }
        } else if (((Unk_005E32B0_3 *)((Object *)sub_005E14B0())->sub_005E1760(value))->unk78) {
            m_Field68->vfunc_06(0, (int)DAT_00758590);
            ((Object *)sub_00430570())->sub_004310C0(208, value, 0);
            m_Field7C = value;
            if (value == 4) {
                sub_004922D0((int)DAT_0073940C, 0, 0, 0, -1);
            }
        }
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageHome::vfunc_60 (0x005E34A0, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenuPageHome::vfunc_59 (0x001CB950), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005E34A0
// what: Runs the base pause page step, announces the selected item with event 209 and refreshes the home page.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual int Unk_07();
};

extern "C" int __stdcall sub_00430570(unsigned int, unsigned int, unsigned int);
struct C_004310c0 { void sub_004310C0(); };
struct C_005e1dd0 { void sub_005E1DD0(); };
struct C_005e3370 { void sub_005E3370(); };

extern "C" void __fastcall sub_005E34A0(char* value, int unused)
{
    ((C_005e1dd0*)(int)value)->sub_005E1DD0();
    int ptr = *(int*)((char*)(int)value + 0x68);
    int value2 = *(int*)((char*)((VObject*)ptr)->Unk_07() + 8);
    ((C_004310c0*)(int)sub_00430570(209, value2, 0))->sub_004310C0();
    ((C_005e3370*)(int)value)->sub_005E3370();
    return;
}

// ============================================================================
// [VERIFIED] PauseMenuPageHome::vfunc_44 (0x005E3610, 739 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates a pause-menu page, builds and filters its entries, updates labels and controls, restores the selection, and refreshes the page.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E3610.cpp --va 0x005E3610 --bin pc --match sub_005E3610@Obj
// bin: pc
// what: Activates a pause-menu page, builds and filters its entries, updates labels and controls, restores the selection, and refreshes the page.
// va: 0x005E3610
// tool: gpt-6-astra
// how: read

struct Widget{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void enable(bool);virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void text(const char*,int,int);};
struct Class_005E34D0{char p[0x38];Class_005E34D0(Widget*,Widget*);};
struct Class_005E3430{char p[12];Class_005E3430(int);};
struct Button{void sub_005C4980();};
struct List{char p[0x14];int selected;char tail[0x10];void sub_005C50B0(Class_005E34D0*);Button*sub_0058E810(Widget*);void sub_005C5ED0();};
struct Selected{int a,b,id;};
struct GroupView{virtual void v0();virtual void v1();virtual void v2();virtual void move(int,const char*);virtual void v4();virtual void v5();virtual void v6();virtual Selected*selected();};
struct Class_005C60A0{char p[0x14];List list;char pad[8];Class_005C60A0(int);void sub_005C51E0(Class_005E3430*);void sub_005C5320();__forceinline int selectedId(){return list.selected;}};
struct Command{void sub_004310C0();};
extern "C" {int sub_0043CC30(const char*);Widget*sub_00438F20(const char*);const char*sub_004C0D70(const char*,...);void*sub_0043CE20(unsigned,int);bool IsNonEmptyNonExcludedName(const char*);Command*__stdcall sub_00430570(int,int,int);extern bool DAT_00822C02;extern char DAT_007393E4[],DAT_007587F0[],DAT_007587DC[],DAT_007587C8[],DAT_007587B4[],DAT_007587A0[],DAT_0075878C[],DAT_00758778[],DAT_00758768[],DAT_00758758[],DAT_00758744[],DAT_00758734[],DAT_00758720[],DAT_00758588[];}
namespace Con{const char*evaluate(const char*,int,int,int,int);}
inline void*operator new(unsigned n,int pool){return sub_0043CE20(n,pool);}
struct PauseMenuPage{char p[0x68];bool ActivateElement(int);};
struct Obj:PauseMenuPage{Class_005C60A0*group;char pad[0x10];int selection;Widget*a,*b,*c,*d;bool sub_005E3610(int);void sub_005E3370();};
bool Obj::sub_005E3610(int arg){
 if(PauseMenuPage::ActivateElement(arg))return true;
 int pool=sub_0043CC30(DAT_007393E4);
 d=sub_00438F20(DAT_007587F0);d->enable(true);
 a=sub_00438F20(DAT_007587DC);a->enable(false);
 b=sub_00438F20(DAT_007587C8);b->enable(false);
 c=sub_00438F20(DAT_007587B4);c->enable(false);
 group=new(pool)Class_005C60A0(pool);List*list=&group->list;
 int excluded=0;if(!IsNonEmptyNonExcludedName(Con::evaluate(DAT_007587A0,0,0,0,-1)))excluded=1;
 for(int i=0;i<8;i++){int j=i+1;Widget*label=sub_00438F20(sub_004C0D70(DAT_0075878C,j));list->sub_005C50B0(new(pool)Class_005E34D0(sub_00438F20(sub_004C0D70(DAT_00758778,j)),label));
 if(DAT_00822C02&&label){if(i==0)label->text(DAT_00758768,0,0);else if(i==1)label->text(DAT_00758758,0,0);}
 }
 short hidden=(short)excluded;
 for(int i=0;i<8-hidden;i++){if(!DAT_00822C02||i==3||i==4)group->sub_005C51E0(new(pool)Class_005E3430(i));}
 if(hidden>0&&!DAT_00822C02){group->sub_005C51E0(new(pool)Class_005E3430(10));Widget*w=sub_00438F20(DAT_00758744);if(w)w->text(DAT_00758734,0,0);}
 list->sub_0058E810(sub_00438F20(DAT_00758720))->sub_005C4980();list->sub_005C5ED0();group->sub_005C5320();
 if(!selection)sub_00430570(0xd1,group->selectedId(),0)->sub_004310C0();
 Selected*s=((GroupView*)group)->selected();while(s){if(s->id==selection)break;((GroupView*)group)->move(1,DAT_00758588);s=((GroupView*)group)->selected();}
 sub_005E3370();return false;
}

