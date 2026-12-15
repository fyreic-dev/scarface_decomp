// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_Flee.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_Flee::vfunc_01 (0x0053C210, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_Flee::vfunc_01 (Proto 0x00112830), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0053C210
// what: Runs the flee AI command: sets the character's on-foot or in-vehicle behaviour to fleeing from the stored target.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00541560 { int sub_00541560(unsigned int); };
extern "C" void __cdecl sub_005424E0(...);
extern "C" void __cdecl sub_005426B0(...);
extern "C" int __cdecl sub_005426F0(...);
extern "C" int __cdecl sub_00542850(...);
extern "C" void __cdecl sub_005428C0(...);
struct C_00575620 { int sub_00575620(); };

extern "C" void __fastcall sub_0053C210(char* self, int edx_unused, int a4, int a8)
{
    int t1002;
    int t1005;
    int t1006;
    int t1007;
    int t1010;
    int t1011;
    int t1012;
    int t1018;
    int t1027;
    t1002 = (int)((int)(a8));
    t1005 = (int)((int)(self));
    t1006 = (int)(t1002);
    t1007 = (int)((C_00575620*)(t1006))->sub_00575620();
    t1010 = (int)(t1007);
    if (t1010 == (int)1 || (t1011 = (int)((int)(a4)), t1012 = (int)((C_00541560*)(t1011))->sub_00541560((unsigned int)((int)3)), t1012 != (int)0)) {
        sub_005424E0((unsigned int)(t1002), (unsigned int)((int)7));
        t1018 = (int)(*(int*)((char*)(t1005) + 8));
        sub_005428C0((unsigned int)(t1002), (unsigned int)(t1018));
        t1012 = (int)sub_00542850((unsigned int)(t1002), (unsigned int)((int)0), (unsigned int)((int)(-1)));
    }
    if (t1010 == (int)2) {
        sub_005426B0((unsigned int)(t1002), (unsigned int)((int)5));
        t1027 = (int)(*(int*)((char*)(t1005) + 8));
        t1012 = (int)sub_005426F0((unsigned int)(t1002), (unsigned int)(t1027));
    }
    return;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_Flee::vfunc_08 (0x0053C280, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: The flee command: gets an object from its second argument (0x1655C0) and calls 0xF2770 on it with 1 and 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0053C280.cpp --va 0x0053C280 --bin pc --match 'vfunc_08@Cmd_Flee@AICommands@'
// bin: pc
// va: 0x0053C280
// what: The flee command: gets an object from its second argument (0x1655C0) and calls 0xF2770 on it with 1 and 0.
// how: twin
// unit: byte twin of xb 0x0012E740 (xb_0012E740): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class Class_004FB480
{
public:
    void sub_004FB480(int a1, int a2);
};

class Class_00574010
{
public:
    Class_004FB480* sub_00574010();
};

namespace AICommands {

class Cmd_Flee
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
    virtual void vfunc_08(int a1, Class_00574010* a2, int a3);
};

void Cmd_Flee::vfunc_08(int a1, Class_00574010* a2, int a3)
{
    Class_004FB480* target = a2->sub_00574010();
    target->sub_004FB480(1, 0);
}

}

// ============================================================================
// [VERIFIED] AICommands::Cmd_Flee::vfunc_05 (0x0053CB40, 168 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs the flee command on an AI actor: refreshes the actor, then has it flee from the stored object or, without one, the stored point, with the stored distances.
// ============================================================================
// bin: pc
// va: 0x0053CB40
// what: Runs the flee command on an AI actor: refreshes the actor, then has it flee from the stored object or, without one, the stored point, with the stored distances.
// tool: Claude Opus 5.5 (matching swarm)
// verify: --match ?vfunc_05@Cmd_Flee@AICommands@@

extern "C" void* sub_007027CC(void* p, int a, void* src, void* dst, int b);
extern "C" char DAT_007c89a0[];
extern "C" char DAT_007c8e14[];

struct Vector
{
    Vector() : x(0), y(0), z(0) {}
    float x, y, z;
};

class Class_004016E0
{
public:
    Class_004016E0() : m_Field00(0), m_Field10(0) {}
    void SetObject(int o)
    {
        m_Field00 = o;
        sub_004015D0();
    }
    void SetPosition(const Vector& v)
    {
        m_Field00 = 0;
        m_Field04.x = v.x;
        m_Field04.y = v.y;
        m_Field04.z = v.z;
        m_Field10 = 0;
    }
    void sub_004015D0();
    int m_Field00;
    Vector m_Field04;
    int m_Field10;
};

struct Class_00574010
{
    void sub_00574010();
};

struct Class_0050F910
{
    void sub_0050F910(Class_004016E0* where, int a2, int a3);
};

namespace AICommands {

class Cmd_Flee
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(int a1, Class_00574010* actor, Class_0050F910* ctx);
    int m_Field04;
    int m_Field08;
    Vector m_Field0C;
    int m_Field18;
    int m_Field1C;
};

bool Cmd_Flee::vfunc_05(int a1, Class_00574010* actor, Class_0050F910* ctx)
{
    if (sub_007027CC(ctx, 0, DAT_007c89a0, DAT_007c8e14, 0)) {
        actor->sub_00574010();
        Class_004016E0 where;
        if (m_Field08)
            where.SetObject(m_Field08);
        else
            where.SetPosition(m_Field0C);
        ctx->sub_0050F910(&where, m_Field18, m_Field1C);
    }
    return true;
}

}

// ============================================================================
// [VERIFIED] AICommands::Cmd_Flee::vfunc_04 (0x0053CF60, 143 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when a point lies farther than a stored radius from a computed position, or a linked object is missing.
// ============================================================================
// bin: pc
// va: 0x0053CF60
// what: Returns true when a point lies farther than a stored radius from a computed position, or a linked object is missing.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int __cdecl sub_00443A00(int);

struct V3 {
    float x, y, z;
};

struct Src {
    char pad[0x64];
    float f64, f68, f6c;
};

class Obj {
public:
    char pad0[8];
    int m8;
    char pad1[0x1c - 0xc];
    float m1c;
    void sub_0053CBF0(int a, int b, V3* out);
    bool sub_0053CF60(int a, Src* b);
};

bool Obj::sub_0053CF60(int a, Src* b) {
    V3 v;
    sub_0053CBF0(a, (int)b, &v);
    if (m8 != 0 && sub_00443A00(m8) == 0) return true;
    float dx = b->f64 - v.x;
    float dy = b->f68 - v.y;
    float dz = b->f6c - v.z;
    float dot = dx * dx + dy * dy + dz * dz;
    return dot > m1c * m1c;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_Flee::vfunc_07 (0x0053CFF0, 162 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: For the selected runtime type, resolves a position and rejects it when both the placement and radius checks succeed.
// ============================================================================
// bin: pc
// va: 0x0053CFF0
// what: For the selected runtime type, resolves a position and rejects it when both the placement and radius checks succeed.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007C89A0[];
extern "C" char DAT_007C917C[];
extern "C" int __cdecl sub_007027CC(int a, int b, int c, int d, int e);

struct V3 { int x, y, z; };

struct Tmp {
    void sub_004F9BC0(V3* p);
    bool sub_00501E90(V3 p, int flag);
    bool sub_004F9C20(V3* p);
};

struct Src {
    int sub_00574010();
};

struct Self {
    bool sub_0053CBF0(int a, Src* s, V3* out);
    bool sub_0053CFF0(int a1, Src* a2, int a3);
};

bool Self::sub_0053CFF0(int a1, Src* a2, int a3) {
    if (sub_007027CC(a3, 0, (int)DAT_007C89A0, (int)DAT_007C917C, 0)) {
        Tmp* t = (Tmp*)a2->sub_00574010();
        V3 v;
        bool ok=this->sub_0053CBF0(a1,a2,&v);
        if(ok) {
            t->sub_004F9BC0(&v);
            if(t->sub_00501E90(v,1) && t->sub_004F9C20(&v))return false;
            ok=true;
        }
        return ok;
    }
    return true;
}

