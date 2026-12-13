// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatEnginePivotProperties.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatEnginePivotProperties::vfunc_04 (0x0061C630, 130 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves a named object of the expected type and caches a pointer to its embedded data.
// ============================================================================
// bin: pc
// va: 0x0061C630
// what: Resolves a named object of the expected type and caches a pointer to its embedded data.
// how: read
// tool: gpt-6.1-sol
struct Helper20{void sub_004C4DA0();char pad[44];};
struct Helper50{int v;void sub_004BF5B0(void*);};
extern "C" void* sub_00444540(const char*,int);
extern "C" void* sub_007027CC(void*,int,void*,void*,int);
extern "C" void* sub_00443A00(int);
extern "C" char DAT_007B8C70[],DAT_007E02A0[];
struct Root{char pad[32];Helper20 a;const char*s;Helper50 b;void*result;void sub_004444D0(int);void sub_0061C630(int);};
void Root::sub_0061C630(int p){sub_004444D0(p);a.sub_004C4DA0();void*r=0;if(s&&*s){void*base=sub_00444540(s,0);void*v=sub_007027CC(base,0,DAT_007B8C70,DAT_007E02A0,0);b.sub_004BF5B0(v);if(sub_00443A00(b.v))r=(char*)sub_00443A00(b.v)+32;}result=r;}

// ============================================================================
// [VERIFIED] BoatEnginePivotProperties::vfunc_00 (0x0061C990, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatEnginePivotProperties::vfunc_00 (0x0061C990, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D580[];

class BoatEnginePivotProperties
{
public:
    virtual void* vfunc_00();
};

void* BoatEnginePivotProperties::vfunc_00()
{
    return DAT_0082D580;
}

