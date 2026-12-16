// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_ChallengeTony.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_ChallengeTony::vfunc_38 (0x0050E070, 24 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_ChallengeTony::vfunc_35 (Proto 0x000EF1A0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ChallengeTony::vfunc_38 (Proto 0x0050E070, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00443A00(int);

class AITask_ChallengeTony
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
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    char m_pad24[0x28];
    int m_Field4C; // +0x4C
};

void AITask_ChallengeTony::vfunc_38()
{
    sub_00443A00(m_Field20);
    m_Field4C = 0;
}

// ============================================================================
// [VERIFIED] AITask_ChallengeTony::vfunc_37 (0x0050E090, 85 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably builds a target record from a global id, sends it to a manager, and triggers the resulting action.
// ============================================================================
// bin: pc
// va: 0x0050E090
// what: Probably builds a target record from a global id, sends it to a manager, and triggers the resulting action.
// how: read
// tool: gemini-4 (high effort)
struct Target
{
    void sub_004015D0();
    int m_Id;
    float m_x, m_y, m_z;
    int m_Callback;
};

struct Object577040
{
    void sub_00577040(int, int);
};

struct ObjectFB550
{
    void sub_004FB550();
};

struct Global825A78
{
    char m_pad00[0x10];
    int m_Field10;
};

extern "C" Global825A78* DAT_00825A78;
extern "C" Object577040* __cdecl sub_00443A00(int);

class Class_0050E090
{
public:
    void sub_0050E090();
    ObjectFB550* sub_0050D6C0(Target*, int);
    char m_pad00[0x20];
    int m_Field20; // +0x20
};

void Class_0050E090::sub_0050E090()
{
    Object577040* obj = sub_00443A00(m_Field20);
    obj->sub_00577040(3, 1);
    Target t;
    t.m_Id = DAT_00825A78->m_Field10;
    t.m_Callback = 0;
    t.sub_004015D0();
    sub_0050D6C0(&t, 1)->sub_004FB550();
}

// ============================================================================
// [VERIFIED] AITask_ChallengeTony::vfunc_39 (0x0050E0F0, 53 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0050E0F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0050E0F0.cpp --va 0x0050E0F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_39@AITask_ChallengeTony@@|vfunc_39@AITask_ChallengeTony@' --size 53

// origin-tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_0050E0F0 (PC 0x0050E0F0, 53 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004F9C80(int);
    void sub_00577040(int, int);
};

extern "C" int __cdecl sub_00443A00(int);

struct Unk_0050E0F0_2 {
    char pad_00[0xAC]; /* off 0x0 */
    int unkAC;         /* off 0xAC */
};

class Class_0050E0F0 {
  public:
    void sub_0050E0F0();
    int sub_0050D6C0();
    char pad_00[0x20]; /* off 0x0 */
    int unk20;         /* off 0x20 */
};

void Class_0050E0F0::sub_0050E0F0() {
    Unk_0050E0F0_2 *value = (Unk_0050E0F0_2 *)sub_00443A00(unk20);
    if (value->unkAC == 3) {
        ((Object *)value)->sub_00577040(2, 0);
    }
    ((Object *)sub_0050D6C0())->sub_004F9C80(1);
}

// ============================================================================
// [VERIFIED] AITask_ChallengeTony::vfunc_40 (0x0050E130, 253 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a configured integer when the shared object's slot 25 value is zero and its distance is within strict bounds, otherwise returns 0.
// ============================================================================
// bin: pc
// va: 0x0050E130
// what: Returns a configured integer when the shared object's slot 25 value is zero and its distance is within strict bounds, otherwise returns 0.
// tool: floor-recovery
// how: read

struct Vec3{float x,y,z;};
struct Other{char pad[0x64];Vec3 pos;unsigned sub_005723B0(int);int sub_005723F0(int);};
extern "C" Other* DAT_00825A78;
extern "C" Other* __cdecl sub_00443A00(int);
extern "C" float __cdecl sub_004BF9A0(Vec3,Vec3);
extern "C" int __cdecl sub_004920B0(const char*,int) throw(...);
extern "C" char DAT_0073F2C8[];
extern "C" float DAT_00746164,DAT_00763FFC;
struct Obj{char pad[0x20];int id;int sub_0050E130();};
int Obj::sub_0050E130(){
 Other* other=sub_00443A00(id);
 Other* p=DAT_00825A78;
 if(p){
  float distance=sub_004BF9A0(other->pos,p->pos);
  if(p->sub_005723B0(p->sub_005723F0(25))<=0u && distance<DAT_00746164 &&distance>DAT_00763FFC){
   static int result=sub_004920B0(DAT_0073F2C8,0);
   return result;
  }
 }
 return 0;
}

// ============================================================================
// [VERIFIED] AITask_ChallengeTony::vfunc_00 (0x0050E4D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ChallengeTony::vfunc_00 (0x0050E4D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008240E0[];

class AITask_ChallengeTony
{
public:
    virtual void* vfunc_00();
};

void* AITask_ChallengeTony::vfunc_00()
{
    return DAT_008240E0;
}

// ============================================================================
// [VERIFIED] AITask_ChallengeTony::vfunc_01 (0x0050E540, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ChallengeTony::vfunc_01 (0x0050E540, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0050E4E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_ChallengeTony
{
public:
    virtual void vfunc_00();
    virtual AITask_ChallengeTony* vfunc_01(int a1);
};

AITask_ChallengeTony* AITask_ChallengeTony::vfunc_01(int a1)
{
    sub_0050E4E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

