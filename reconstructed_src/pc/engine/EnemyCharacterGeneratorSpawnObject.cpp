// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/EnemyCharacterGeneratorSpawnObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] EnemyCharacterGeneratorSpawnObject::vfunc_00 (0x005F8490, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// EnemyCharacterGeneratorSpawnObject::vfunc_00 (0x005F8490, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BD08[];

class EnemyCharacterGeneratorSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* EnemyCharacterGeneratorSpawnObject::vfunc_00()
{
    return DAT_0082BD08;
}

// ============================================================================
// [VERIFIED] EnemyCharacterGeneratorSpawnObject::vfunc_01 (0x005F84B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// EnemyCharacterGeneratorSpawnObject::vfunc_01 (0x005F84B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F84A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class EnemyCharacterGeneratorSpawnObject
{
public:
    virtual void vfunc_00();
    virtual EnemyCharacterGeneratorSpawnObject* vfunc_01(int a1);
};

EnemyCharacterGeneratorSpawnObject* EnemyCharacterGeneratorSpawnObject::vfunc_01(int a1)
{
    sub_005F84A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] EnemyCharacterGeneratorSpawnObject::vfunc_50 (0x005FAAF0, 121 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Uses the first listed node's flag for a shared query and optional fixed output, or runs a fallback query when the list is empty.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005FAAF0.cpp --va 0x005FAAF0 --bin pc --match sub_005FAAF0@Self
// bin: pc
// what: Uses the first listed node's flag for a shared query and optional fixed output, or runs a fallback query when the list is empty.
// va: 0x005FAAF0
// tool: claude-haiku
// how: read

struct Node { char p0[0x1f]; unsigned char b1f; };
template<class T> struct Vec { T* m_begin; T* m_end; unsigned size() const { return m_end - m_begin; } T& operator[](unsigned i){ return m_begin[i]; } };
struct G {
    int sub_004E9A70(unsigned p1, int p2, int p3, int p4, int p5);
    int sub_004E9720(int a, int b, int c, float d);
};
extern "C" G* DAT_00822AF8;
struct Self {
    char p0[0xac];
    Vec<Node*> list;
    int sub_005FAAF0(int a1, int a2, int a3, int a4, float* a5);
};
int Self::sub_005FAAF0(int a1, int a2, int a3, int a4, float* a5) {
    if (list.size() > 0) {
        Node* first = list[0];
        unsigned flag = 1;
        if (first) flag = first->b1f >> 4;
        int r = DAT_00822AF8->sub_004E9A70(flag, a2, a3, a4, 0);
        if (a5) *a5 = 14.0f;
        return r;
    }
    return DAT_00822AF8->sub_004E9720(a1, a2, a3, -1.0f);
}

