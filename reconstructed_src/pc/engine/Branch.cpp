// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Branch.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::Branch::vfunc_07 (0x006454F0, 36 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006454F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006454F0.cpp --va 0x006454F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@Branch@fight@@|vfunc_07@Branch@fight@' --size 36

// Same machine code as fight::Branch::vfunc_07 (Proto 0x001F83F0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Branch::vfunc_07 (Proto 0x006454F0, 36 bytes)

namespace fight {

class Branch {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
};

struct Unk_006454F0 {
    char pad_00[0x20]; /* off 0x00 */
    int field_20;      /* off 0x20 */
    Branch **field_24; /* off 0x24 */
};

void Branch::vfunc_07() {
    int count, index;
    Unk_006454F0 *self = (Unk_006454F0 *)this;

    count = self->field_20;
    index = 0;
    if (count > 0) {
        do {
            self->field_24[index]->vfunc_07();
            index += 1;
        } while (index < count);
    }
}

} // namespace fight

// ============================================================================
// [VERIFIED] fight::Branch::vfunc_10 (0x00645520, 72 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Releases two lists of objects in reverse order and resets their counts.
// ============================================================================
// bin: pc
// va: 0x00645520
// what: Releases two lists of objects in reverse order and resets their counts.
// how: read
// tool: claude-haiku
// sub_00645520 (Proto 0x00645520, 72 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    char pad_04[0x4]; /* off 0x4 */
};

struct Unk_00645520_2 {
    int unk00; /* off 0x0 */
};

struct Unk_00645520_3 {
    int unk00; /* off 0x0 */
};

class Class_00645520 {
  public:
    void sub_00645520();
    char m_pad00[0x14];     /* off 0x0 */
    volatile int m_Field14; /* off 0x14 */
    int m_Field18;          /* off 0x18 */
    char m_pad1C[0x4];      /* off 0x1C */
    volatile int m_Field20; /* off 0x20 */
    int m_Field24;          /* off 0x24 */
};

void Class_00645520::sub_00645520() {
    int index;

    index = m_Field14;
    index -= 1;
    if (index >= 0) {
        do {
            ((Object *)((Unk_00645520_2 *)m_Field18)[index].unk00)->vfunc_01();
            index -= 1;
        } while (index >= 0);
    }
    m_Field14 = 0;
    index = m_Field20;
    index -= 1;
    if (index >= 0) {
        do {
            ((Object *)((Unk_00645520_3 *)m_Field24)[index].unk00)->vfunc_01();
            index -= 1;
        } while (index >= 0);
    }
    m_Field20 = 0;
}

// ============================================================================
// [VERIFIED] fight::Branch::vfunc_08 (0x006455B0, 45 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006455B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006455B0.cpp --va 0x006455B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@Branch@fight@@|vfunc_08@Branch@fight@' --size 45

// Same machine code as fight::Branch::vfunc_08 (Proto 0x001F84B0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Branch::vfunc_08 (Proto 0x006455B0, 45 bytes)

struct Field10 {
    void sub_006446B0(int);
};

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
};

namespace fight {

class Branch {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual bool vfunc_08();
    char m_pad04[0xC];
    Field10 m_Field10; // +0x10
    char m_pad11[0xF];
    int m_Field20; // +0x20
    int m_Field24; // +0x24
};

bool Branch::vfunc_08() {
    int count, index;

    m_Field10.sub_006446B0((int)this);
    count = m_Field20;
    for (index = 0; index < count; index += 1) {
        ((Object *)*(int *)(m_Field24 + (index * 4)))->vfunc_08();
    }
    return true;
}

} // namespace fight

// ============================================================================
// [VERIFIED] fight::Branch::vfunc_09 (0x006455E0, 44 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006455E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006455E0.cpp --va 0x006455E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@Branch@fight@@|vfunc_09@Branch@fight@' --size 44

// Same machine code as fight::Branch::vfunc_09 (Proto 0x001F84E0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Branch::vfunc_09 (Proto 0x006455E0, 44 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10 {
    void sub_006446E0(int);
};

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
};

namespace fight {

class Branch {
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
    virtual bool vfunc_09();
    char m_pad04[0xC];
    Field10 m_Field10; // +0x10
    char m_pad11[0xF];
    int m_Field20; // +0x20
    int m_Field24; // +0x24
};

bool Branch::vfunc_09() {
    int index = m_Field20;
    index -= 1;
    if (index >= 0) {
        do {
            ((Object *)((int *)m_Field24)[index])->vfunc_09();
            index -= 1;
        } while (index >= 0);
    }
    m_Field10.sub_006446E0((int)this);
    return true;
}

} // namespace fight

// ============================================================================
// [VERIFIED] fight::Branch::vfunc_03 (0x00645D00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Branch::vfunc_03 (0x00645D00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00645880(void);
extern "C" void __cdecl sub_006E9810(int);

namespace fight {

class Branch
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Branch* vfunc_03(int a1);
};

Branch* Branch::vfunc_03(int a1)
{
    sub_00645880();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

