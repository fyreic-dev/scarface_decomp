// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FloatNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FloatNode::vfunc_04 (0x0048E520, 200 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits the bytecode that pushes a float constant: its two halves as an integer for one kind, or a two-word reference for the others.
// ============================================================================
// bin: pc
// va: 0x0048E520
// what: Emits the bytecode that pushes a float constant: its two halves as an integer for one kind, or a two-word reference for the others.
// tool: claude-opus-5-5 (swarm2 T8)
class FloatNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned int vfunc_04(unsigned short* buf, unsigned short i, int kind);
    char m_pad04[0xC];
    float m_Value;          // +0x10
    unsigned short m_Field14; // +0x14
};

unsigned int FloatNode::vfunc_04(unsigned short* buf, unsigned short i, int kind)
{
    switch (kind) {
    case 1:
        buf[i++] = 0x45;
        buf[i++] = (unsigned int)(int)m_Value >> 16;
        buf[i++] = (unsigned short)m_Value;
        break;
    case 2:
        buf[i++] = 0x46;
        goto tail;
    case 3:
        buf[i++] = 0x48;
    tail:
        buf[i++] = 0;
        buf[i++] = m_Field14;
        break;
    }
    return i;
}

// ============================================================================
// [VERIFIED] FloatNode::vfunc_03 (0x0048FAB0, 103 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Handles a request code, copying data for one code and looking up an index for another.
// ============================================================================
// bin: pc
// va: 0x0048FAB0
// what: Handles a request code, copying data for one code and looking up an index for another.
// tool: claude-haiku
extern "C" char* DAT_00815170;
extern "C" char* DAT_00815060;
extern "C" void __cdecl sub_004C0AD0(char* p, int v);

class Mgr_N {
public:
    int sub_0048F890(char* p, int x, int y);
};

class Sub_N {
public:
    int sub_0048D180(int a);
};

class Scar_N {
public:
    int sub_0048FAB0(int a);
    char m_pad00[0x10];
    int m_10;
    int m_14;
};

int Scar_N::sub_0048FAB0(int a) {
    if (a == 0) {
        return 0;
    }
    if (a == 3) {
        Mgr_N* ebx = (Mgr_N*)DAT_00815170;
        char* esi = DAT_00815170 + 8;
        sub_004C0AD0(esi, m_10);
        m_14 = ebx->sub_0048F890(esi, 1, 0);
        return 3;
    }
    if (a == 2) {
        m_14 = ((Sub_N*)DAT_00815060)->sub_0048D180(m_10);
    }
    return 3;
}

