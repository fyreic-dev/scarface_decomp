// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_DestroyObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_DestroyObject::vfunc_01 (0x005437A0, 44 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005437A0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005437A0.cpp --va 0x005437A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_DestroyObject@AICommandMods@@|vfunc_01@Mod_DestroyObject@AICommandMods@' --size 44

// Same machine code as AICommandMods::Mod_DestroyObject::vfunc_01 (Proto 0x00119E10), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// AICommandMods::Mod_DestroyObject::vfunc_01 (Proto 0x005437A0, 44 bytes)

struct Unk_005437A0 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

struct Object {
    int sub_004FB7D0();
    int sub_00574010();
};

namespace AICommandMods {

class Mod_DestroyObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, int a2);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

void Mod_DestroyObject::vfunc_01(int arg0, int arg1) {
    Unk_005437A0 *ptr = (Unk_005437A0 *)((Object *)((Object *)arg1)->sub_00574010())->sub_004FB7D0();

    if (ptr) {
        m_Field10 = ptr->unk10;
        return;
    }
    m_Field10 = 0;
}

} // namespace AICommandMods

// ============================================================================
// [VERIFIED] AICommandMods::Mod_DestroyObject::vfunc_02 (0x005437D0, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up an entry, resets two of its values, and applies a stored state to it when a lookup succeeds; returns true.
// ============================================================================
// bin: pc
// va: 0x005437D0
// what: Looks up an entry, resets two of its values, and applies a stored state to it when a lookup succeeds; returns true.
// tool: claude-haiku
extern "C" char DAT_007b8c70[];
extern "C" char DAT_007b8c8c[];
extern "C" int sub_00443A30(int a, int b);
extern "C" int sub_007027CC(int a, int b, int c, int d, int e);

struct Ent {
    void sub_004FB760(int a);
    void sub_004FF480(int a);
    void sub_004FF6C0(int a, int b, unsigned char c);
};

struct Arg {
    Ent* sub_00574010();
};

struct Self {
    char pad00[8];
    int m08;
    int m0c;
    char pad10[4];
    unsigned char m14;
    bool sub_005437D0(int a1, Arg* a2);
};

bool Self::sub_005437D0(int a1, Arg* a2)
{
    Ent* e = a2->sub_00574010();
    e->sub_004FB760(0);
    e->sub_004FF480(0);
    int x = sub_00443A30(m08, 0);
    int r = sub_007027CC(x, 0, (int)DAT_007b8c70, (int)DAT_007b8c8c, 0);
    if (r) {
        e->sub_004FF6C0(r, m0c, m14);
    }
    return true;
}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_DestroyObject::vfunc_03 (0x00543830, 62 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up the entry for this object's stored id and passes the resolved value to the given manager.
// ============================================================================
// bin: pc
// va: 0x00543830
// what: Looks up the entry for this object's stored id and passes the resolved value to the given manager.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00543830.cpp --va 0x00543830 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@Mod_DestroyObject@AICommandMods@@|vfunc_03@Mod_DestroyObject@AICommandMods@' --size 62

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8CBC[];
extern "C" int __cdecl sub_00443A30(int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Mgr_A_00543830 {
  public:
    int sub_00574010();
};

class Mgr_B_00543830 {
  public:
    void sub_004FB760(int);
};

class Class_00543830 {
  public:
    void sub_00543830(int arg0, int arg1);
    char m_pad00[0x10]; /* off 0x0 */
    int m_Field10;      /* off 0x10 */
};

void Class_00543830::sub_00543830(int arg0, int arg1) {
    int value = ((Mgr_A_00543830 *)arg1)->sub_00574010();
    int value2 = m_Field10;
    int result = sub_00443A30(value2, 0);
    int value3 = sub_007027CC(result, 0, (int)DAT_007B8C70, (int)DAT_007B8CBC, 0);
    ((Mgr_B_00543830 *)value)->sub_004FB760(value3);
}

