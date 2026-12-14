// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LayeredAnimationAction.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LayeredAnimationAction::vfunc_04 (0x004193C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads flag bit 0 of the byte at +0x10.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004193C0.cpp --va 0x004193C0 --bin pc --match 'vfunc_04@LayeredAnimationAction@@|vfunc_04@LayeredAnimationAction@'
// bin: pc
// va: 0x004193C0
// what: Reads flag bit 0 of the byte at +0x10.
// how: twin
// unit: byte twin of xb 0x000E5280 (LayeredAnimationAction::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'read one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_004193C0
{
public:
    bool sub_004193C0();
    char m_pad00[0x10];
    unsigned char m_Flag0 : 1;
};

bool Class_004193C0::sub_004193C0()
{
    return m_Flag0;
}

// ============================================================================
// [VERIFIED] LayeredAnimationAction::vfunc_07 (0x004193D0, 141 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries values from the source object, passes the resulting pair to the destination, sets a completion bit and returns true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004193D0.cpp --va 0x004193D0 --bin pc --match sub_004193D0@Cls_004193D0
// bin: pc
// what: Queries values from the source object, passes the resulting pair to the destination, sets a completion bit and returns true.
// va: 0x004193D0
// tool: gpt-6.1-sol
// how: read

struct Obj8;

struct Class_005E1BB0 {
    char pad[4];
    Class_005E1BB0(Obj8* o, int* out);
    ~Class_005E1BB0();
};

struct Obj8 {
    char pad[4];
    void* sub_0041E4D0(Class_005E1BB0* g);
    int sub_0041E500();
    float sub_006736F0(int a);
    float sub_006736E0(float f);
    int sub_004E6DA0(float f);
};

struct Obj0c {
    char pad[4];
    void sub_0040C510(int a, int b);
};



Class_005E1BB0::Class_005E1BB0(Obj8* o, int* out) {
    *out = (int)o->sub_0041E4D0(this);
}



class Cls_004193D0 {
public:
    char m_pad00[8];
    Obj8* m_08;
    Obj0c* m_0c;
    unsigned char m_10;

    bool sub_004193D0(int unused);
};

bool Cls_004193D0::sub_004193D0(int unused) {
    {
        int edi;
        Class_005E1BB0 g(m_08, &edi);
        int v = m_08->sub_0041E500();
        int c = m_08->sub_004E6DA0(m_08->sub_006736E0(m_08->sub_006736F0(v)));
        m_0c->sub_0040C510(edi, c);
    }
    m_10 |= 1;
    return true;
}

// ============================================================================
// [VERIFIED] LayeredAnimationAction::vfunc_08 (0x00419460, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LayeredAnimationAction::vfunc_07 (Proto 0x000D30E0), which was matched first;
// its addresses and names were swapped for this function's.
// LayeredAnimationAction::vfunc_08 (Proto 0x00419460, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C
{
    void sub_0040AA80();
};

class LayeredAnimationAction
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
    char m_pad04[0x8];
    Field0C* m_Field0C; // +0x0C
};

void LayeredAnimationAction::vfunc_08()
{
    m_Field0C->sub_0040AA80();
}

// ============================================================================
// [VERIFIED] LayeredAnimationAction::vfunc_03 (0x00419550, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LayeredAnimationAction::vfunc_03 (0x00419550, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004194F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class LayeredAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual LayeredAnimationAction* vfunc_03(int a1);
};

LayeredAnimationAction* LayeredAnimationAction::vfunc_03(int a1)
{
    sub_004194F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

