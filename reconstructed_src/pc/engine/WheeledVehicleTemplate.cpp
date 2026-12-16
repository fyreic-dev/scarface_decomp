// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WheeledVehicleTemplate.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheeledVehicleTemplate::vfunc_00 (0x0062FE50, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledVehicleTemplate::vfunc_00 (0x0062FE50, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082E0B8[];

class WheeledVehicleTemplate
{
public:
    virtual void* vfunc_00();
};

void* WheeledVehicleTemplate::vfunc_00()
{
    return DAT_0082E0B8;
}

// ============================================================================
// [VERIFIED] WheeledVehicleTemplate::vfunc_01 (0x0062FEF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledVehicleTemplate::vfunc_01 (0x0062FEF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062FE40(void);
extern "C" void __cdecl sub_0043CE70(int);

class WheeledVehicleTemplate
{
public:
    virtual void vfunc_00();
    virtual WheeledVehicleTemplate* vfunc_01(int a1);
};

WheeledVehicleTemplate* WheeledVehicleTemplate::vfunc_01(int a1)
{
    sub_0062FE40();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WheeledVehicleTemplate::vfunc_04 (0x0062FF10, 192 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies derived values into this object's fields, zeroing each when its source is zero, and returns the last one.
// ============================================================================
// bin: pc
// va: 0x0062FF10
// what: Copies derived values into this object's fields, zeroing each when its source is zero, and returns the last one.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0062FF10.cpp --va 0x0062FF10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@WheeledVehicleTemplate@@|vfunc_04@WheeledVehicleTemplate@' --size 192

extern "C" int __cdecl sub_00443A00(int);
extern "C" void __stdcall sub_0062E510(int);

struct Unk_0062FF10_2 {
    void sub_004BF5B0(int);
    int m_Field00; /* off 0x0 */
};

class Class_0062FF10 {
  public:
    int sub_0062FF10(int a1);
    char m_pad00[0x90];       /* off 0x0 */
    int m_Field90;            /* off 0x90 */
    int m_Field94;            /* off 0x94 */
    int m_Field98;            /* off 0x98 */
    int m_Field9C;            /* off 0x9C */
    char m_padA0[0x4C];       /* off 0xA0 */
    int m_FieldEC;            /* off 0xEC */
    int m_FieldF0;            /* off 0xF0 */
    int m_FieldF4;            /* off 0xF4 */
    int m_FieldF8;            /* off 0xF8 */
    Unk_0062FF10_2 m_FieldFC; /* off 0xFC */
};

int Class_0062FF10::sub_0062FF10(int a1) {
    int result;

    result = a1;
    sub_0062E510(a1);
    result = sub_00443A00(m_Field90);
    m_FieldFC.sub_004BF5B0(result);
    result = sub_00443A00(m_FieldFC.m_Field00);
    if (result) {
        result = sub_00443A00(m_FieldFC.m_Field00);
        result += 300;
        m_FieldEC = result;
    }
    result = sub_00443A00(m_Field9C);
    if (result) {
        result += 212;
    } else {
        result = 0;
    }
    m_FieldF0 = result;
    result = sub_00443A00(m_Field94);
    if (result) {
        result += 112;
    } else {
        result = 0;
    }
    m_FieldF4 = result;
    result = sub_00443A00(m_Field98);
    if (result) {
        result += 112;
    } else {
        result = 0;
    }
    m_FieldF8 = result;
    return result;
}

// ============================================================================
// [VERIFIED] WheeledVehicleTemplate::vfunc_10 (0x0062FFD0, 263 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Updates linked objects and cached lookups, then adds a shared returned value to three floats, with an extra 0.3 added to two.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0062FFD0.cpp --va 0x0062FFD0 --bin pc --match sub_0062FFD0@Obj
// bin: pc
// what: Updates linked objects and cached lookups, then adds a shared returned value to three floats, with an extra 0.3 added to two.
// va: 0x0062FFD0
// tool: floor-recovery
// how: read

struct Class_0043C730{int value;void sub_0043C710(int);void sub_0043C730();Class_0043C730(int n){sub_0043C710(n);}~Class_0043C730(){sub_0043C730();}};
struct Part{void sub_004E4280(void*,void*);};
struct Other{char pad[0x138];Part part;void sub_0062F7C0(Other*);};
struct Obj{char pad[0x40];void** ptr;char pad44[0x50];int id94;char pad98[0x54];int ec;char padf0[12];int idfc;void sub_0062E910();void sub_0062FFD0();};
extern "C" Other* __cdecl sub_00443A00(int);
extern "C" float __cdecl sub_004E1200();
extern "C" float DAT_0073050C;
void Obj::sub_0062FFD0(){
 sub_0062E910();
 Class_0043C730 guard(13);
 if(sub_00443A00(idfc)&&sub_00443A00(id94)){
  Other* x=sub_00443A00(id94);
  sub_00443A00(idfc)->sub_0062F7C0(x);
 }
 if(sub_00443A00(idfc)){
  sub_00443A00(idfc)->part.sub_004E4280(&ptr,&ec);
 }
 char* p=(char*)*ptr+0x38;
 float r=sub_004E1200();
 *(float*)(p+8)+=r;
 *(float*)(p+0x10)=r+*(float*)(p+0x10)+0.3f;
 *(float*)(p+0xc)=r+*(float*)(p+0xc)+0.3f;
}

// ============================================================================
// [VERIFIED] WheeledVehicleTemplate::vfunc_11 (0x006300E0, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WheeledVehicleTemplate::vfunc_11 (0x00211960), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledVehicleTemplate::vfunc_11 (0x006300E0, 33 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0062F770();
};

extern "C" int __cdecl sub_00443A00(int);

class WheeledVehicleTemplate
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
    void sub_0062D870();
    char m_pad04[0xF8];
    int m_FieldFC; // +0xFC
};

void WheeledVehicleTemplate::vfunc_11()
{
    ((Object*)sub_00443A00(m_FieldFC))->sub_0062F770();
    sub_0062D870();
}

