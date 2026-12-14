// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_CarRace.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_CarRace::vfunc_01 (0x0053C7D0, 99 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: For a type-1 actor, sets its behaviour state to 6 and copies a resolved target, two stored integers, and a float into the behaviour.
// ============================================================================
// bin: pc
// va: 0x0053C7D0
// what: For a type-1 actor, sets its behaviour state to 6 and copies a resolved target, two stored integers, and a float into the behaviour.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0053C7D0.cpp --va 0x0053C7D0 --bin pc --match sub_0053C7D0

extern "C" int __cdecl sub_00542360(int a1, int a2);
extern "C" int __cdecl sub_00443A00(int a1);

struct Unk_0053C7D0 {
    char pad_00[0x54];   /* off 0x0 */
    char unk54[4];       /* off 0x54 */
    int unk58;           /* off 0x58 */
    char pad_5C[0xC];    /* off 0x5C */
    int unk68;           /* off 0x68 */
    char pad_6C[4];      /* off 0x6C */
    float unk70;         /* off 0x70 */
    char pad_74[8];      /* off 0x74 */
    unsigned char unk7C; /* off 0x7C */
};

class Base_0053C7D0 {
  public:
    int sub_00575620();
    void sub_00554A60(int a1);
    void sub_004BF5B0(int a1);
};

class Class_0053C7D0 {
  public:
    void sub_0053C7D0(int a1, int a2);
    char pad[8];
    int m_Field08;   // +0x08
    int m_Field0C;   // +0x0C
    int m_Field10;   // +0x10
    float m_Field14; // +0x14
};

void Class_0053C7D0::sub_0053C7D0(int a1, int a2) {
    int x;
    int r;
    float c;
    int b;
    int d;
    int s;
    Unk_0053C7D0 *obj;

    r = ((Base_0053C7D0 *)a2)->sub_00575620();
    if (r == 1) {
        s = sub_00542360(a2, r);
        ((Base_0053C7D0 *)s)->sub_00554A60(6);
        x = sub_00443A00(m_Field08);
        c = m_Field14;
        b = m_Field10;
        d = m_Field0C;
        obj = (Unk_0053C7D0 *)s;
        obj->unk7C = 1;
        ((Base_0053C7D0 *)&obj->unk54[0])->sub_004BF5B0(x);
        obj->unk68 = b;
        obj->unk58 = d;
        obj->unk70 = c;
    }
}

