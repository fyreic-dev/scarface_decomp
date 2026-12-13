// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatTemplate.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatTemplate::vfunc_00 (0x0061C600, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatTemplate::vfunc_00 (0x0061C600, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D5D8[];

class BoatTemplate
{
public:
    virtual void* vfunc_00();
};

void* BoatTemplate::vfunc_00()
{
    return DAT_0082D5D8;
}

// ============================================================================
// [VERIFIED] BoatTemplate::vfunc_11 (0x0061C610, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BoatTemplate::vfunc_11 (0x00201300), which was matched first;
// its addresses and names were swapped for this function's.
// BoatTemplate::vfunc_11 (0x0061C610, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldEC
{
    void sub_004C4E90(int, int);
};

extern "C" void __cdecl sub_0062D870(void);

class BoatTemplate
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
    char m_pad04[0xE8];
    FieldEC* m_FieldEC; // +0xEC
};

void BoatTemplate::vfunc_11()
{
    sub_0062D870();
    if (m_FieldEC) {
        m_FieldEC->sub_004C4E90(0, 0);
    }
}

// ============================================================================
// [VERIFIED] BoatTemplate::vfunc_01 (0x0061C750, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// BoatTemplate::vfunc_01 (0x0061C750, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0061C5F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class BoatTemplate
{
public:
    virtual void vfunc_00();
    virtual BoatTemplate* vfunc_01(int a1);
};

BoatTemplate* BoatTemplate::vfunc_01(int a1)
{
    sub_0061C5F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] BoatTemplate::vfunc_04 (0x0061C770, 324 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates several references and caches pointers into the resolved objects.
// ============================================================================
// bin: pc
// va: 0x0061C770
// what: Updates several references and caches pointers into the resolved objects.
// how: read
// tool: gpt-6.1-sol
struct Handle { int value; void sub_004BF5B0(void*); };
extern "C" {
 char* sub_00443A00(int);
 void* sub_00444540(const char*,int);
 char* sub_007027CC(void*,int,const void*,const void*,int);
 extern char DAT_007E0320[],DAT_007E02F8[],DAT_007E02D0[],DAT_007B8C70[];
}
struct Obj {
 char pad[0x90]; int h90,h94,h98,h9c; char gap[0x4c];
 char *pec,*pf0,*pf4,*pf8,*pfc; Handle h100,h104; const char* name;
 void sub_0062E510(void*);
 void sub_0061C770(void*);
};
void Obj::sub_0061C770(void* arg) {
 sub_0062E510(arg);
 char* raw=sub_00443A00(h90);
 h100.sub_004BF5B0(raw);
 if(sub_00443A00(h100.value)) pec=sub_00443A00(h100.value)+0x12c;
 char* cast=sub_007027CC(sub_00443A00(h9c),0,DAT_007E02F8,DAT_007E0320,0);
 sub_00443A00(h9c);
 if(cast) pf0=cast+0xd4;
 char* p=sub_00443A00(h94);
 pf4=p?p+0x70:0;
 p=sub_00443A00(h98);
 pf8=p?p+0x70:0;
 char* result=0;
 if(name && *name) {
  void* found=sub_00444540(name,0);
  char* cast2=sub_007027CC(found,0,DAT_007B8C70,DAT_007E02D0,0);
  h104.sub_004BF5B0(cast2);
  if(sub_00443A00(h104.value)) { result=sub_00443A00(h104.value)+0x20; }
 }
 pfc=result;
}

// ============================================================================
// [VERIFIED] BoatTemplate::vfunc_10 (0x0061C8C0, 66 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: The boat template slot 10: the vehicle one, then links the art model.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0061C8C0.cpp --va 0x0061C8C0 --bin pc --match '?sub_0061C8C0@'
// bin: pc
// va: 0x0061C8C0
// what: The boat template slot 10: the vehicle one, then links the art model.
// how: clean room, written from docs/cleanroom/SPEC-053-vehicle-templates-properties-and-explosion-decal-templates.md
// tool: claude-opus-5-5

extern "C" void* __cdecl sub_00443A00(unsigned int handle);      // LookUpHandle

struct ArtModelAttributes
{
    int m_Field00;
};

class VehicleArtTemplate
{
public:
    char m_pad00[0x34];
    ArtModelAttributes m_Model;         // +0x34
};

template <class T> class ScriptPtr
{
public:
    T* operator->() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class Class_004C4E90
{
public:
    void sub_004C4E90(ArtModelAttributes* model, int value);
};

class VehicleTemplate
{
public:
    void sub_0062E910();                // slot 10
    char m_pad00[0x90];
    ScriptPtr<VehicleArtTemplate> m_ArtTemplate;    // +0x90
    char m_pad94[0xEC - 0x94];
};

class BoatTemplate : public VehicleTemplate
{
public:
    void sub_0061C8C0();
    Class_004C4E90* m_FieldEC;          // +0xEC
    int* m_FieldF0;                     // +0xF0
};

void BoatTemplate::sub_0061C8C0()
{
    VehicleTemplate::sub_0062E910();
    if (m_FieldEC)
        m_FieldEC->sub_004C4E90(&m_ArtTemplate->m_Model, m_FieldF0 ? *m_FieldF0 : 0);
}

