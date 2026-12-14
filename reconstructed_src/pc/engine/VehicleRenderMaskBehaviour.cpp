// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleRenderMaskBehaviour.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleRenderMaskBehaviour::vfunc_00 (0x004DBC60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleRenderMaskBehaviour::vfunc_00 (0x004DBC60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004DAD60(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleRenderMaskBehaviour
{
public:
    virtual VehicleRenderMaskBehaviour* vfunc_00(int a1);
};

VehicleRenderMaskBehaviour* VehicleRenderMaskBehaviour::vfunc_00(int a1)
{
    sub_004DAD60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleRenderMaskBehaviour::vfunc_02 (0x004DBC80, 52 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a routine on a linked entry, if one is set.
// ============================================================================
// bin: pc
// va: 0x004DBC80
// what: Calls a routine on a linked entry, if one is set.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004DBC80.cpp --va 0x004DBC80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@VehicleRenderMaskBehaviour@@|vfunc_02@VehicleRenderMaskBehaviour@' --size 52

// unit: byte twin of xb 0x000B7760 (sub_000B7760): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_00462370(int, int);

class Class_004DBC80 {
  public:
    void sub_004DBC80();
    char m_pad00[0x8]; // +0x00
    int m_Field08;     // +0x08
    int m_Field0C;     // +0x0C
};

void Class_004DBC80::sub_004DBC80() {
    if (m_Field0C && sub_00443A00(m_Field08)) {
        sub_00462370(m_Field0C, sub_00443A00(m_Field08) + 52);
    }
}

// ============================================================================
// [VERIFIED] VehicleRenderMaskBehaviour::vfunc_03 (0x004DBCC0, 139 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates a sub-object's value from a linked entry, forwarding the result to a handler when all pointers are present.
// ============================================================================
// bin: pc
// va: 0x004DBCC0
// what: Updates a sub-object's value from a linked entry, forwarding the result to a handler when all pointers are present.
// how: read
// tool: claude-haiku
// sub_004DBCC0 (PC 0x004DBCC0, 139 bytes)

extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_00462370(int, int);

class VX_004DBCC0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void* v39();   // +0x9C
};

class Class_004DA940 { public: float sub_004DA940(); };
class Class_00473D40 { public: void sub_00473D40(float f); };

class Class_004DBCC0
{
public:
    void sub_004DBCC0(int unused);
    char m_pad00[8];
    int m_Field08;  // +0x08
    int m_Field0C;  // +0x0C
};

void Class_004DBCC0::sub_004DBCC0(int unused)
{
    if (m_Field0C) {
        if (sub_00443A00(m_Field08)) {
            int b = sub_00443A00(m_Field08);
            sub_00462370(m_Field0C, b + 0x34);
        }
    }
    int a = sub_00443A00(m_Field08);
    if (!a)
        return;
    int c = sub_00443A00(m_Field08);
    if (!c)
        return;
    int w = (int)((VX_004DBCC0*)c)->v39();
    if (!w)
        return;
    int w4 = *(int*)(w + 4);
    if (!w4)
        return;
    if (!m_Field0C)
        return;
    int q = *(int*)(m_Field0C + 4);
    if (!q)
        return;
    ((Class_00473D40*)q)->sub_00473D40(((Class_004DA940*)w4)->sub_004DA940());
}

