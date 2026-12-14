// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/OceanRenderable.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::OceanRenderable::vfunc_03 (0x00470BA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::OceanRenderable::vfunc_03 (0x00470BA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004709B0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class OceanRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual OceanRenderable* vfunc_03(int a1);
};

OceanRenderable* OceanRenderable::vfunc_03(int a1)
{
    sub_004709B0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::OceanRenderable::vfunc_09 (0x00470BE0, 77 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00470BE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00470BE0.cpp --va 0x00470BE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@OceanRenderable@renderer@@|vfunc_09@OceanRenderable@renderer@' --size 77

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
    virtual void vfunc_24(int);
    void sub_00689C20(int, int);
};

extern "C" int __cdecl sub_00461AC0(void);

/* object at this->m_Field84 */
struct Unk_00470BE0_A {
    char pad_00[0x44]; /* off 0x0 */
    void *field_44;    /* off 0x44 */
};

/* object at A->field_44; its first word is the vtable pointer */
struct Unk_00470BE0_B {
    void *vtable; /* off 0x0 */
};

/* argument object a1 */
struct Unk_00470BE0_C {
    char pad_00[0x4]; /* off 0x0 */
    int field_04;     /* off 0x4 */
};

/* vtable table of B */
struct Unk_00470BE0_Vtbl {
    char pad_00[0x38]; /* off 0x0 */
    void *field_38;    /* off 0x38 */
};

class Class_00470BE0 {
  public:
    void sub_00470BE0(int a1);
    char m_pad00[0x84];
    int m_Field84; // +0x84
};

void Class_00470BE0::sub_00470BE0(int a1) {
    char buf[12];
    int ptr, vtbl;

    if (m_Field84) {
        ptr = sub_00461AC0();
        vtbl = (int)((Unk_00470BE0_B *)((Unk_00470BE0_A *)m_Field84)->field_44)->vtable;
        if ((int)((Unk_00470BE0_Vtbl *)vtbl)->field_38) {
            ((Object *)ptr)->vfunc_24((int)(&buf));
            ((Object *)((Unk_00470BE0_Vtbl *)vtbl)->field_38)->sub_00689C20(ptr, ((Unk_00470BE0_C *)a1)->field_04);
        }
    }
}

