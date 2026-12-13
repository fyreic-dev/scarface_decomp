// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TapeTrackLibrary.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TapeTrackLibrary::vfunc_00 (0x005F0BD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// TapeTrackLibrary::vfunc_00 (0x005F0BD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B674[];

class TapeTrackLibrary
{
public:
    virtual void* vfunc_00();
};

void* TapeTrackLibrary::vfunc_00()
{
    return DAT_0082B674;
}

// ============================================================================
// [VERIFIED] TapeTrackLibrary::vfunc_01 (0x005F0BE0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TapeTrackLibrary::vfunc_01 (0x005F0BE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F0C00(void);
extern "C" void __cdecl sub_0043CE70(int);

class TapeTrackLibrary
{
public:
    virtual void vfunc_00();
    virtual TapeTrackLibrary* vfunc_01(int a1);
};

TapeTrackLibrary* TapeTrackLibrary::vfunc_01(int a1)
{
    sub_005F0C00();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TapeTrackLibrary::vfunc_00 (0x005F0C20, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as TapeTrackLibrary::vfunc_00 (0x001D78D0), which was matched first;
// its addresses and names were swapped for this function's.
// TapeTrackLibrary::vfunc_00 (0x005F0C20, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class TapeTrackLibrary
{
public:
    virtual int vfunc_00();
};

int TapeTrackLibrary::vfunc_00()
{
    return *(short*)((char*)this - 0x8);
}

// ============================================================================
// [VERIFIED] TapeTrackLibrary::vfunc_03 (0x005F0C30, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as TapeTrackLibrary::vfunc_03 (Proto 0x0019F920), which was matched first;
// its addresses and names were swapped for this function's.
// TapeTrackLibrary::vfunc_03 (Proto 0x005F0C30, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class TapeTrackLibrary
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int TapeTrackLibrary::vfunc_03()
{
    return *(int*)((char*)this - 0x30);
}

// ============================================================================
// [VERIFIED] TapeTrackLibrary::vfunc_01 (0x005F0D10, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as TapeTrackLibrary::vfunc_01 (0x001D7940), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005F0D10
// what: Returns the 32-bit element at the signed 16-bit index from the array pointer at -0x10.
// tool: Gemini 4 Neon

class TapeTrackLibrary
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(short index);
};

int TapeTrackLibrary::vfunc_01(short index)
{
    return (*(int**)((char*)this - 0x10))[index];
}

// ============================================================================
// [VERIFIED] TapeTrackLibrary::vfunc_02 (0x005F1A30, 73 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds the first matching table value and returns its index or minus one.
// ============================================================================
// bin: pc
// va: 0x005F1A30
// what: Finds the first matching table value and returns its index or minus one.
// how: read
// tool: claude-haiku
class Class_005F1A30
{
public:
    virtual unsigned int vfunc_00();
    int sub_005F1A30(int v);
};

int Class_005F1A30::sub_005F1A30(int v)
{
    int r = -1;
    int i = 0;
    unsigned int n = vfunc_00();
    if (n > 0) {
        do {
            int* tbl = *(int**)((char*)this - 16);
            if (v == tbl[(short)i]) { r = i; break; }
            i++;
            n = vfunc_00();
        } while ((unsigned int)i < n);
    }
    return r;
}

