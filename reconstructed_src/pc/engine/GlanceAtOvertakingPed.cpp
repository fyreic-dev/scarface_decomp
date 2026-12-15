// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GlanceAtOvertakingPed.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_07 (0x004F88C0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether sub_000CA1C0 on the member at +0x14 answers no.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F88C0.cpp --va 0x004F88C0 --bin pc --match 'vfunc_07@GlanceAtOvertakingPed@@|vfunc_07@GlanceAtOvertakingPed@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F88C0
// what: Says whether sub_000CA1C0 on the member at +0x14 answers no.
// how: twin
// unit: same source as xb 0x000EFCF0 (GlanceAtOvertakingPed::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'not of a member's answer', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Member_004F88C0
{
public:
    bool sub_00401220();
};

class Class_004F88C0
{
public:
    int sub_004F88C0();
    char m_pad00[0x14];
    Member_004F88C0 m_Field14; // +0x14
};

int Class_004F88C0::sub_004F88C0()
{
    return !m_Field14.sub_00401220();
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_01 (0x004F88D0, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_01 (0x000EFD00), which was matched first;
// its addresses and names were swapped for this function's.
// GlanceAtOvertakingPed::vfunc_01 (0x004F88D0, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00401460(int, int);
};

class GlanceAtOvertakingPed
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void GlanceAtOvertakingPed::vfunc_01()
{
    ((Object*)(int)this + 20)->sub_00401460(350, 600);
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_08 (0x004F88F0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// GlanceAtOvertakingPed::vfunc_08 (0x004F88F0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072FA34;

class GlanceAtOvertakingPed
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
    virtual float vfunc_08();
};

float GlanceAtOvertakingPed::vfunc_08()
{
    return DAT_0072FA34;
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_02 (0x004F8A90, 130 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves the owner, builds a type-3 record from its selected three-component value, and returns the target handler's result.
// ============================================================================
// bin: pc
// va: 0x004F8A90
// what: Resolves the owner, builds a type-3 record from its selected three-component value, and returns the target handler's result.
// tool: gpt-6.1-sol
// how: read

extern "C" int __cdecl sub_00443A00(int);
extern "C" float __cdecl sub_005709D0(void);

struct Vec{int x;unsigned y;int z;};
struct RBlk{int a;int x;unsigned y;int z;unsigned b;};

extern "C" void __cdecl sub_00571310(int* x, RBlk* r, float t);

class Obj572480 {
public:
    Vec* sub_00572480(int arg);
};

class ObjX {
public:
    char pad00[0x24];
    void sub_005709C0();
};

class Obj51EB30 {
public:
    int sub_0051EB30(int self, int* x);
};

class Class_004F8A90
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_04();
    virtual void vfunc_03();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual int vfunc_10();
    int sub_004F8A90(int arg0);
    char pad_04[0xC]; /* off 0x4 */
    int m_Field10; // +0x10
};

int Class_004F8A90::sub_004F8A90(int arg0)
{
    RBlk block;
    ObjX xobj;
    int zero = 0;

    vfunc_06();
    int obj = sub_00443A00(m_Field10);
    Vec* vec = ((Obj572480*)obj)->sub_00572480(vfunc_10());
    block.a = zero;
    block.x = vec->x;
    block.y = vec->y;
    block.z = vec->z;
    block.b = zero;
    sub_00571310((int*)&xobj, &block, sub_005709D0());
    xobj.sub_005709C0();
    return ((Obj51EB30*)arg0)->sub_0051EB30(zero, (int*)&xobj);
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_09 (0x004F8B20, 178 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: AI check: true when a query built from this behaviour's owner succeeds against the shared table looked up once, and the given pedestrian accepts the owner's dat
// ============================================================================
// bin: pc
// va: 0x004F8B20
// what: AI check: true when a query built from this behaviour's owner succeeds against the shared table looked up once, and the given pedestrian accepts the owner's data at +0x64.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_004F8B20.cpp --va 0x004F8B20 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@GlanceAtOvertakingPed@'

// GlanceAtOvertakingPed::vfunc_09 (PC 0x004F8B20, 178 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Owner_004F8B20
{
    char m_pad00[0x64];
    char m_Field64[4]; // +0x64
};

struct Ped_004F8B20
{
    int sub_00572FE0(char*);
};

struct Query_004F8B20
{
    char m_Data[24];
    void sub_004014A0(Owner_004F8B20*);
};

bool __cdecl sub_0050EE50(Query_004F8B20*, int, int, int);

class GlanceAtOvertakingPed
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
    virtual int vfunc_09(Ped_004F8B20* a1, int a2);
    int* sub_004F8860();
    Owner_004F8B20* m_Field04; // +0x04
};

int GlanceAtOvertakingPed::vfunc_09(Ped_004F8B20* a1, int a2)
{
    static int* s_00823680 = sub_004F8860();
    Query_004F8B20 query;
    query.sub_004014A0(m_Field04);
    if (sub_0050EE50(&query, a2, *s_00823680, 0)) {
        char* p = m_Field04->m_Field64;
        if (a1->sub_00572FE0(p))
            return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_03 (0x004F8F10, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F8F10
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// GlanceAtOvertakingPed::vfunc_03 (PC 0x004F8F10, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_00401200(int);
};

extern "C" int __cdecl sub_00401330(int, int);

class GlanceAtOvertakingPed
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
};

void GlanceAtOvertakingPed::vfunc_03()
{
    m_Field08.sub_00401200(sub_00401330(5000, 10000));
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_00 (0x004F9110, 41 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F9110
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F9110.cpp --va 0x004F9110 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@GlanceAtOvertakingPed@@|vfunc_00@GlanceAtOvertakingPed@' --size 41

// Same machine code as GlanceAtOvertakingPed::vfunc_00 (Proto 0x000DCE50), which was matched first;
// its addresses and names were swapped for this function's.
// GlanceAtOvertakingPed::vfunc_00 (Proto 0x004F9110, 41 bytes)

extern "C" int __cdecl sub_00443A00(int);

class GlanceAtOvertakingPed {
  public:
    virtual int vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual bool vfunc_07();
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int GlanceAtOvertakingPed::vfunc_00() {
    if (sub_00443A00(m_Field10) && vfunc_07()) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_04 (0x004F94D0, 269 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Searches the selected nearby-object list for the nearest qualifying object within a virtual radius and stores it when found.
// ============================================================================
// bin: pc
// va: 0x004F94D0
// what: Searches the selected nearby-object list for the nearest qualifying object within a virtual radius and stores it when found.
// tool: gpt-6.1-sol
// how: read

struct Vec3 { float x, y, z; };
struct Ent { char pad[0x64]; Vec3 pos; };
struct List {
    char pad0[8];
    Ent** begin;
    Ent** end;
    char pad1[8];
    unsigned char flag;
    void sub_004F9030();
};
struct Sub {
    void sub_004BF5B0(Ent* e);
};
struct Obj {
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual float v8() = 0;
    virtual bool v9(Ent* e, Vec3* p) = 0;
    virtual void v10() = 0;
    virtual bool v11() = 0;
    Ent* owner;
    char pad[8];
    Sub sub;
    bool sub_004F94D0(List* arg);
};

bool Obj::sub_004F94D0(List* arg) {
    unsigned i;
    float r=v8();
    struct Locals { Ent* best; float trial; unsigned n; float nearest; float spare; } loc;
    loc.nearest=r*r;
    Vec3* c=&owner->pos;
    loc.best=0;
    List* L=arg;
    if(v11()) L=(List*)((char*)arg+0x1c);
    if(!L->flag) L->sub_004F9030();
    loc.n=L->end-L->begin;
    i=0;
    if(loc.n) {
        do {
            Ent* e=L->begin[i];
            Vec3* p=&e->pos;
            float dx=p->x-c->x;
            float dy=p->y-c->y;
            float dz=p->z-c->z;
            loc.trial=dz*dz;
            loc.trial+=dx*dx;
            loc.trial+=dy*dy;
            if(v9(e,p)) {
                if(loc.trial<loc.nearest) loc.nearest=loc.trial;
                if(loc.trial==loc.nearest) loc.best=e;
            }
        } while(++i<loc.n);
        if(loc.best) sub.sub_004BF5B0(loc.best);
    }
    return loc.best!=0;
}

// ============================================================================
// [VERIFIED] GlanceAtOvertakingPed::vfunc_10 (0x006E4010, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: GlanceAtOvertakingPed: Always returns 13.
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_10 (Proto 0x0026CAA0), which was matched first;
// its addresses and names were swapped for this function's.
// GlanceAtOvertakingPed::vfunc_10 (Proto 0x006E4010, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GlanceAtOvertakingPed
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
    virtual int vfunc_10();
};

int GlanceAtOvertakingPed::vfunc_10()
{
    return 13;
}

