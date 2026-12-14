// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtFrameBufferTexture.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtFrameBufferTexture::vfunc_01 (0x0064F6F0, 107 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0064F6F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0064F6F0.cpp --va 0x0064F6F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@d3dExtFrameBufferTexture@pure3d@@|vfunc_01@d3dExtFrameBufferTexture@pure3d@' --size 107

// origin-what: 
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dExtFrameBufferTexture::vfunc_01 (PC 0x0064F6F0, 107 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_00655B20(int);
};

struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void __stdcall vfunc_02();
};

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
    virtual void __stdcall vfunc_38(int, int);
    int sub_00655960(int, int);
};

struct Unk_0064F6F0_2
{
    char pad_00[0x10];   /* off 0x0 */
    void *unk10;         /* off 0x10 */
};

struct Unk_0064F6F0
{
    char pad_00[0x21C];  /* off 0x0 */
    void *unk21C;        /* off 0x21C */
};

extern "C" int __cdecl sub_0043CE00(int);

namespace pure3d {

class d3dExtFrameBufferTexture
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
    int m_Field04; // +0x04
    Field08* m_Field08; // +0x08
    Field0C* m_Field0C; // +0x0C
};

int d3dExtFrameBufferTexture::vfunc_01(int a1)
{
    int value;

    if (!m_Field08) {
        value = sub_0043CE00(252);
        if (value) {
            value = ((Object*)value)->sub_00655960(m_Field04, 0);
        } else {
            value = 0;
        }
        m_Field08 = (Field08*)value;
        ((Object*)value)->vfunc_00();
        value = (int)((Unk_0064F6F0*)m_Field04)->unk21C;
        value = (int)((Unk_0064F6F0_2*)value)->unk10;
        ((Object*)value)->vfunc_38(0, (int)(&m_Field0C));
        value = (int)m_Field0C;
        m_Field08->sub_00655B20(value);
        m_Field0C->vfunc_02();
    }
    value = (int)m_Field08;
    return value;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtFrameBufferTexture::vfunc_02 (0x0064F760, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Releases the frame-buffer texture's surface and texture and clears both pointers.
// ============================================================================
// bin: pc
// va: 0x0064F760
// what: Releases the frame-buffer texture's surface and texture and clears both pointers.
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dExtFrameBufferTexture::vfunc_02 (PC 0x0064F760, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    void sub_00655B20(int);
};

struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void __stdcall vfunc_02();
};

namespace pure3d {

class d3dExtFrameBufferTexture
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    Field0C* m_Field0C; // +0x0C
};

void d3dExtFrameBufferTexture::vfunc_02()
{
    if (m_Field08) {
        m_Field08->sub_00655B20(0);
        m_Field08->vfunc_01();
        m_Field0C->vfunc_02();
        m_Field0C = 0;
        m_Field08 = 0;
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtFrameBufferTexture::vfunc_00 (0x0064F7A0, 42 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtFrameBufferTexture::vfunc_00 (Proto 0x002398A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtFrameBufferTexture::vfunc_00 (Proto 0x0064F7A0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007676AC[];
extern "C" char DAT_00767A18[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_0064F760(void);

namespace pure3d {

class d3dExtFrameBufferTexture
{
public:
    virtual d3dExtFrameBufferTexture* vfunc_00(int a1);
};

d3dExtFrameBufferTexture* d3dExtFrameBufferTexture::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00767A18;
    sub_0064F760();
    *(int*)this = (int)DAT_007676AC;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

