// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/pddiLightingState.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::pddiLightingState::vfunc_00 (0x006581B0, 188 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006581B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006581B0.cpp --va 0x006581B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@pddiLightingState@pure3d@@|vfunc_00@pddiLightingState@pure3d@' --size 188

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_006581B0 (PC 0x006581B0, 188 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43(int);
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46(int, bool);
    virtual void vfunc_47();
    virtual void vfunc_48(int, int);
    virtual void vfunc_49();
    virtual void vfunc_50(int, int);
    virtual void vfunc_51();
    virtual void vfunc_52(int, int);
    virtual void vfunc_53();
    virtual void vfunc_54(int, int);
    virtual void vfunc_55();
    virtual void vfunc_56(int, int);
    virtual void vfunc_57();
    virtual void vfunc_58(int, int, int, int);
    virtual void vfunc_59();
    virtual void vfunc_60(int, int, int, int);
};

// One 0x7C-byte entry in the array at this+0x4 (8 entries)
struct Unk_006581B0 {
    int unk00;         /* off 0x0 */
    char pad_04[0x1C]; /* off 0x4 */
    int unk20;         /* off 0x20 */
    char pad_24[0x30]; /* off 0x24 */
    int unk54;         /* off 0x54 */
    int unk58;         /* off 0x58 */
    int unk5C;         /* off 0x5C */
    int unk60;         /* off 0x60 */
    int unk64;         /* off 0x64 */
    int unk68;         /* off 0x68 */
    int unk6C;         /* off 0x6C */
    int unk70;         /* off 0x70 */
    int unk74;         /* off 0x74 */
    bool unk78;        /* off 0x78 */
    char pad_79[0x3];  /* off 0x79 */
};

class Class_006581B0 {
  public:
    void sub_006581B0(int a1);
    char m_pad00[0x4];         /* off 0x0 */
    Unk_006581B0 m_Field04[8]; /* off 0x4 */
    int m_Field3E4;            /* off 0x3E4 */
};

void Class_006581B0::sub_006581B0(int a1) {
    int i;
    Unk_006581B0 *entry;

    ((Object *)a1)->vfunc_43(m_Field3E4);
    for (i = 0; i < 8; i++) {
        entry = &m_Field04[i];
        ((Object *)a1)->vfunc_46(i, entry->unk78);
        ((Object *)a1)->vfunc_48(i, entry->unk70);
        ((Object *)a1)->vfunc_50(i, entry->unk74);
        ((Object *)a1)->vfunc_54(i, (int)&entry->unk20);
        ((Object *)a1)->vfunc_52(i, (int)&entry->unk00);
        ((Object *)a1)->vfunc_56(i, entry->unk54);
        ((Object *)a1)->vfunc_58(i, entry->unk58, entry->unk5C, entry->unk60);
        ((Object *)a1)->vfunc_60(i, entry->unk64, entry->unk68, entry->unk6C);
    }
}

