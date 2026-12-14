// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Path.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] Path::vfunc_04 (0x0044CBE0, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0044CBE0.cpp --va 0x0044CBE0 --bin pc --match 'vfunc_04@Path@@|vfunc_04@Path@'
// bin: pc
// va: 0x0044CBE0
// unit: byte twin of xb 0x000336C0 (Path::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Path::vfunc_04 (0x000336C0, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Path
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04(bool a1);
    char m_pad04[0x10];
    unsigned char m_Field14; // +0x14
    char m_pad15[0x3];
    bool m_Field18; // +0x18
};

bool Path::vfunc_04(bool a1)
{
    m_Field14 = 2;
    m_Field18 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] Path::vfunc_02 (0x0044CC20, 38 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Frees and clears the data pointer, resets three range fields and marks the object dirty.
// ============================================================================
// bin: pc
// va: 0x0044CC20
// what: Frees and clears the data pointer, resets three range fields and marks the object dirty.
// tool: claude-haiku
// how: read

extern "C" void __cdecl OperatorDelete(void*);

struct Range
{
    unsigned short a;  // +0x0C
    unsigned short b;  // +0x0E
    unsigned short c;  // +0x10
    unsigned short d;  // +0x12
};

struct Data
{
    void* ptr;       // +0x04
    int pad08;
    Range range;     // +0x0C
};

class Class_0044CC20
{
public:
    void sub_0044CC20();
    char m_pad00[0x4];
    Data m_Data;     // +0x04
    bool m_Dirty;    // +0x14
};

void Class_0044CC20::sub_0044CC20()
{
    Data* d = &m_Data;
    OperatorDelete(d->ptr);
    d->ptr = 0;
    d->range.a = 0;
    d->range.b = 0;
    d->range.d = 0;
    m_Dirty = true;
}

// ============================================================================
// [VERIFIED] Path::vfunc_01 (0x0044CE30, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 when the kind byte at +0x14 is neither 0 nor 3 and the 16-bit count at +0x0C is at least 1; otherwise 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0044CE30.cpp --va 0x0044CE30 --bin pc --match 'vfunc_01@Path@'
// bin: pc
// va: 0x0044CE30
// what: Returns 1 when the kind byte at +0x14 is neither 0 nor 3 and the 16-bit count at +0x0C is at least 1; otherwise 0.
// how: twin
// unit: byte twin of xb 0x00033940 (xb_00033940): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Path
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x08];
    short m_Field0C;             // +0x0C
    char m_pad0E[0x06];
    unsigned char m_Field14;     // +0x14
};

int Path::vfunc_01()
{
    if (m_Field14 != 0 && m_Field14 != 3 && m_Field0C >= 1) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] Path::vfunc_00 (0x0044DE50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// Path::vfunc_00 (0x0044DE50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0044D990(void);
extern "C" void __cdecl sub_0043CE70(int);

class Path
{
public:
    virtual Path* vfunc_00(int a1);
};

Path* Path::vfunc_00(int a1)
{
    sub_0044D990();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] Path::vfunc_03 (0x0044DE90, 39 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0044DE90.cpp --va 0x0044DE90 --bin pc --match 'vfunc_03@Path@@|vfunc_03@Path@'
// bin: pc
// va: 0x0044DE90
// unit: byte twin of xb 0x00034A30 (Path::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Path::vfunc_03 (0x00034A30, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Path
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, int a2, int a3);
    void sub_0044DA30(int, int, int, int);
    char m_pad04[0x8];
    short m_Field0C; // +0x0C
};

void Path::vfunc_03(int a1, int a2, int a3)
{
    vfunc_02();
    sub_0044DA30(a1, m_Field0C, a2, a3);
}

