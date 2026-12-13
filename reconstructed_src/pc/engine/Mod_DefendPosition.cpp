// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_DefendPosition.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_DefendPosition::vfunc_03 (0x00542C40, 27 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommandMods::Mod_DefendPosition::vfunc_03 (Proto 0x00119060), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_DefendPosition::vfunc_03 (Proto 0x00542C40, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004F9D00();
    int sub_00574010();
};

namespace AICommandMods {

class Mod_DefendPosition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, int a2);
    char m_pad04[0x14];
    bool m_Field18; // +0x18
};

void Mod_DefendPosition::vfunc_03(int a1, int a2)
{
    ((Object*)((Object*)a2)->sub_00574010())->sub_004F9D00();
    m_Field18 = false;
}

}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_DefendPosition::vfunc_02 (0x00543700, 154 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably starts or stops a tracked effect on an object when its state flag changes, then returns true.
// ============================================================================
// bin: pc
// va: 0x00543700
// what: Probably starts or stops a tracked effect on an object when its state flag changes, then returns true.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
struct Vec3
{
    float x, y, z;
};

struct Object
{
    Object* sub_00574010();
    int sub_005755D0();
    void sub_004F9CD0(Vec3 v, int a);
    void sub_004F9D00();
};

class Class_00543700
{
public:
    bool sub_00543700(int a1, int a2);
    char m_pad00[0x8];
    Vec3 m_Field08; // +0x08
    int m_Field14; // +0x14
    bool m_Field18; // +0x18
    bool m_Field19; // +0x19
};

bool Class_00543700::sub_00543700(int a1, int a2)
{
    Object* self = (Object*)this;
    Object* obj = ((Object*)a2)->sub_00574010();
    if (!m_Field18) {
        if (!((Object*)a2)->sub_005755D0()) {
            if (m_Field19) {
                obj->sub_004F9CD0(*(Vec3*)((char*)a2 + 0x64), m_Field14);
            } else {
                obj->sub_004F9CD0(m_Field08, m_Field14);
            }
            m_Field18 = true;
        }
    } else {
        if (((Object*)a2)->sub_005755D0()) {
            obj->sub_004F9D00();
            m_Field18 = false;
        }
    }
    return true;
}

