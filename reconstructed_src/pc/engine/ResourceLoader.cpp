// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ResourceLoader.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ResourceLoader::vfunc_00 (0x005FE540, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ResourceLoader::vfunc_00 (0x005FE540, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BF70[];

class ResourceLoader
{
public:
    virtual void* vfunc_00();
};

void* ResourceLoader::vfunc_00()
{
    return DAT_0082BF70;
}

// ============================================================================
// [VERIFIED] ResourceLoader::vfunc_42 (0x005FE550, 42 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true if any entry in the object's list has a nonzero status in its low seven bits.
// ============================================================================
// bin: pc
// va: 0x005FE550
// what: Returns true if any entry in the object's list has a nonzero status in its low seven bits.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FE550.cpp --va 0x005FE550 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_42@ResourceLoader@@|vfunc_42@ResourceLoader@' --size 42

// unit: byte twin of xb 0x001E6760 (sub_001E6760): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_005FE550 {
    char pad_00[0x16];   /* off 0x0 */
    unsigned char unk16; /* off 0x16 */
};

class Class_005FE550 {
  public:
    bool sub_005FE550();
    char m_pad00[0x78];         /* off 0x0 */
    int m_Field78;              /* off 0x78 */
    Unk_005FE550 *m_Field7C[1]; /* off 0x7C */
};

bool Class_005FE550::sub_005FE550() {
    int count = m_Field78;
    for (int i = 0; i < count; i++) {
        if (m_Field7C[i]->unk16 & 0x7f) {
            return true;
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] ResourceLoader::vfunc_37 (0x005FE600, 63 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FE600
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FE600.cpp --va 0x005FE600 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@ResourceLoader@@|vfunc_37@ResourceLoader@' --size 63

// unit: same source as xb 0x001E5160 (ResourceLoader::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ResourceLoader::vfunc_37 (0x001E5160, 63 bytes)

struct Object {
    void sub_005F76A0(int);
};

class ResourceLoader {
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
    char m_pad04[0x74];
    int m_Field78; // +0x78
    int m_Field7C; // +0x7C
    char m_pad80[0x38];
    bool m_FieldB8; // +0xB8
};

void ResourceLoader::vfunc_37() {
    if (m_FieldB8) {
        int i = 0;
        if (m_Field78 > 0) {
            int *ptr = &m_Field7C;
            do {
                Object *obj = (Object *)*ptr;
                obj->sub_005F76A0(64);
                i++;
                ptr++;
            } while (i < m_Field78);
        }
        m_FieldB8 = false;
    }
}

// ============================================================================
// [VERIFIED] ResourceLoader::vfunc_38 (0x005FE640, 119 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FE640
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FE640.cpp --va 0x005FE640 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_38@ResourceLoader@@|vfunc_38@ResourceLoader@' --size 119

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005FE640 (PC 0x005FE640, 119 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_005F76A0(int);
    void sub_005F7980(int);
};

class Class_005FE640 {
  public:
    void sub_005FE640(int a1);
    char m_pad00[0x77];
    unsigned char m_Field77; // +0x77
    int m_Field78;           // +0x78
    int m_Field7C;           // +0x7C
    char m_pad80[0x38];
    unsigned char m_FieldB8; // +0xB8
};

void Class_005FE640::sub_005FE640(int a1) {
    int i;
    int *slot;

    if (m_Field77 & 1) {
        if (!m_FieldB8) {
            i = 0;
            if (m_Field78 > 0) {
                slot = &m_Field7C;
                do {
                    ((Object *)*slot)->sub_005F7980(64);
                    i += 1;
                    slot += 1;
                } while (i < m_Field78);
            }
            m_FieldB8 = 1;
        }
        return;
    }
    if (m_FieldB8) {
        i = 0;
        if (m_Field78 > 0) {
            slot = &m_Field7C;
            do {
                ((Object *)*slot)->sub_005F76A0(64);
                i += 1;
                slot += 1;
            } while (i < m_Field78);
        }
        m_FieldB8 = 0;
    }
}

// ============================================================================
// [VERIFIED] ResourceLoader::vfunc_01 (0x005FE6F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ResourceLoader::vfunc_01 (0x005FE6F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005FE580(void);
extern "C" void __cdecl sub_0043CE70(int);

class ResourceLoader
{
public:
    virtual void vfunc_00();
    virtual ResourceLoader* vfunc_01(int a1);
};

ResourceLoader* ResourceLoader::vfunc_01(int a1)
{
    sub_005FE580();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

