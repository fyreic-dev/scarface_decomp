// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/RainRenderable.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::RainRenderable::vfunc_11 (0x00472AF0, 256 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: RainRenderable slot 11: when enabled, draws its main rain object and then each of the 30 active drops with its own world matrix through the device.
// ============================================================================
// bin: pc
// va: 0x00472AF0
// what: RainRenderable slot 11: when enabled, draws its main rain object and then each of the 30 active drops with its own world matrix through the device.
// tool: claude-opus-5-5 (swarm2 T0 census)

// renderer::RainRenderable::vfunc_11 (PC 0x00472AF0, 256 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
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
    virtual void vfunc_10(int, int);
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(int);
    virtual void vfunc_18(int);
    virtual void vfunc_19(int, int);
    void sub_006608C0();
    void sub_00660C90(int);
    void sub_00660CB0(int, int, int);
};

extern "C" unsigned char DAT_007C0AF4;
extern "C" Object** DAT_00831688;

struct Drop
{
    char m_Pos[0xC];
    Object* m_Obj;
    bool m_On;
    char m_pad11[3];
};

namespace renderer {

class RainRenderable
{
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
    char m_pad04[0x150];
    Drop m_Drops[30]; // +0x154
};

void RainRenderable::vfunc_11()
{
    char local_40[64], local_80[64];
    int r_edi, r_esi;

    r_esi = (int)this;
    if (*(unsigned char*)(r_esi + 220)) {
        if (!DAT_007C0AF4) goto L_F8;
        if (*(int*)(r_esi + 264)) {
            (*DAT_00831688)->vfunc_17(0);
            (*DAT_00831688)->vfunc_19(0, r_esi + 268);
            ((Object*)*(int*)(r_esi + 264))->vfunc_10(0, 0);
            (*DAT_00831688)->vfunc_18(0);
        }
        ((Object*)((int)(&local_40)))->sub_006608C0();
        ((Object*)((int)(&local_40)))->sub_00660CB0(0x42480000, 0x42480000, 0x42480000);
        ((Object*)((int)(&local_80)))->sub_006608C0();
        for (int i = 0; i < 30; i++) {
            if (m_Drops[i].m_On) {
                ((Object*)((int)(&local_80)))->sub_00660C90((int)&m_Drops[i]);
                (*DAT_00831688)->vfunc_17(0);
                (*DAT_00831688)->vfunc_19(0, (int)(&local_80));
                m_Drops[i].m_Obj->vfunc_10(0, 0);
                (*DAT_00831688)->vfunc_18(0);
            }
        }
    }
L_F8:
    ;
}

}

// ============================================================================
// [VERIFIED] renderer::RainRenderable::vfunc_03 (0x004734E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::RainRenderable::vfunc_03 (0x004734E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00472A60(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class RainRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual RainRenderable* vfunc_03(int a1);
};

RainRenderable* RainRenderable::vfunc_03(int a1)
{
    sub_00472A60();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

