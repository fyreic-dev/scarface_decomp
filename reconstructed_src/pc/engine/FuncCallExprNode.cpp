// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FuncCallExprNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FuncCallExprNode::vfunc_04 (0x0048EBA0, 314 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Compiles a function call: the call-start opcode, each argument followed by a push opcode, the call opcode for its kind, the encoded namespace and function ids,
// ============================================================================
// bin: pc
// va: 0x0048EBA0
// what: Compiles a function call: the call-start opcode, each argument followed by a push opcode, the call opcode for its kind, the encoded namespace and function ids, the argument kind, and a conversion code for the wanted type.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0048EBA0.cpp --va 0x0048EBA0 --bin pc --match 'vfunc_04@FuncCallExprNode@'

extern "C" unsigned (__cdecl* DAT_007C1ECC)(int, unsigned short);

struct Node_0048EBA0
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned vfunc_04(unsigned short*, unsigned short, unsigned);
    Node_0048EBA0* m_Next;
};

class FuncCallExprNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned vfunc_04(unsigned short* out, unsigned short ip, unsigned type);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    Node_0048EBA0* m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

unsigned FuncCallExprNode::vfunc_04(unsigned short* out, unsigned short ip, unsigned type)
{
    out[ip++] = 0x55;
    for (Node_0048EBA0* arg = m_Field18; arg; arg = arg->m_Next) {
        ip = arg->vfunc_04(out, ip, 3);
        out[ip++] = 0x54;
    }
    if (m_Field1C == 1 || m_Field1C == 2) {
        out[ip++] = 0x4b;
    } else {
        out[ip++] = 0x4a;
    }
    unsigned value = DAT_007C1ECC(m_Field10, ip);
    out[ip++] = (unsigned short)(value >> 16);
    out[ip++] = (unsigned short)value;
    value = DAT_007C1ECC(m_Field14, ip);
    out[ip++] = (unsigned short)(value >> 16);
    out[ip++] = (unsigned short)value;
    out[ip++] = (unsigned short)m_Field1C;
    if (type != 3) {
        unsigned short code;
        switch (type) {
        case 0:
            code = 62;
            break;
        case 1:
            code = 60;
            break;
        case 2:
            code = 61;
            break;
        default:
            code = 89;
            break;
        }
        out[ip++] = code;
    }
    return ip;
}

// ============================================================================
// [VERIFIED] FuncCallExprNode::vfunc_03 (0x0048FD40, 115 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0048FD40
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048FD40.cpp --va 0x0048FD40 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@FuncCallExprNode@@|vfunc_03@FuncCallExprNode@' --size 115

// unit: same source as xb 0x0006E600 (FuncCallExprNode::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_0048FD40 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
    Unk_0048FD40 *next; /* off 0x04 */
};

struct Unk_0048FD40_2 {
    void sub_0048F890(int, int, int);
};

struct Unk_0048FD40_3 {
    char pad_00[0x10];   /* off 0x00 */
    int unk10;           /* off 0x10 */
    int unk14;           /* off 0x14 */
    Unk_0048FD40 *unk18; /* off 0x18 */
};

extern "C" Unk_0048FD40_2 DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

class FuncCallExprNode {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1);
};

int FuncCallExprNode::vfunc_03(int arg0) {
    Unk_0048FD40_3 *self = (Unk_0048FD40_3 *)this;
    int value = 0;
    Unk_0048FD40 *ptr;

    if (arg0 != 3) {
        value = 1;
    }
    if (self->unk10) {
        DAT_00815068.sub_0048F890(sub_00498A00(self->unk10), 1, 0);
    }
    if (self->unk14) {
        DAT_00815068.sub_0048F890(sub_00498A00(self->unk14), 1, 0);
    }
    for (ptr = self->unk18; ptr != 0; ptr = ptr->next) {
        value += ptr->vfunc_03(3) + 1;
    }
    return value + 7;
}

