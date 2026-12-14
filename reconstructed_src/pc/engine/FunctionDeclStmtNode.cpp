// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FunctionDeclStmtNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FunctionDeclStmtNode::vfunc_01 (0x0048F2A0, 307 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes a node header, its values and child instructions followed by an end marker.
// ============================================================================
// bin: pc
// va: 0x0048F2A0
// what: Writes a node header, its values and child instructions followed by an end marker.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0048F2A0.cpp --va 0x0048F2A0 --bin pc --match sub_0048F2A0@24 --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
struct Node {int unused;Node* next;int a,b;unsigned value;};
struct Child {virtual void f0();virtual unsigned short write(unsigned short*,unsigned short,int,int);Child* next;};
struct Self {char pad[16];unsigned value;Node* nodes;Child* children;unsigned value2,value3;unsigned short offset,pad24;unsigned short extra;};
extern "C" {extern unsigned (__cdecl *DAT_007C1ECC)(unsigned,unsigned short);extern unsigned char DAT_0081517C;}
inline void emit(unsigned short* out,unsigned short& index,unsigned value) {
unsigned n=DAT_007C1ECC(value,index);out[index++]=(unsigned short)(n>>16);out[index++]=(unsigned short)n;
}
extern "C" unsigned __fastcall sub_0048F2A0(Self* s,int,unsigned short* out,unsigned short index,int,int) {
unsigned start=index;out[start]=0;++index;
unsigned n=DAT_007C1ECC(s->value,index);out[index++]=(unsigned short)(n>>16);out[index++]=(unsigned short)n;
n=DAT_007C1ECC(s->value2,index);out[index++]=(unsigned short)(n>>16);out[index++]=(unsigned short)n;
n=DAT_007C1ECC(s->value3,index);out[index++]=(unsigned short)(n>>16);out[index++]=(unsigned short)n;
unsigned char present=s->children!=0;out[index++]=(unsigned short)present;out[index++]=s->offset+start;out[index++]=s->extra;
for(Node* n=s->nodes;n;n=n->next)emit(out,index,n->value);
Child* c=s->children;DAT_0081517C=1;
unsigned short result=index;
for(;c;c=c->next)result=c->write(out,result,0,0);
out[result++]=13;DAT_0081517C=0;return result;
}

// ============================================================================
// [VERIFIED] FunctionDeclStmtNode::vfunc_00 (0x00490010, 220 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sizes a function declaration: counts its parameters, registers its name strings in the string table, sums its statements' sizes with the output tables switched,
// ============================================================================
// bin: pc
// va: 0x00490010
// what: Sizes a function declaration: counts its parameters, registers its name strings in the string table, sums its statements' sizes with the output tables switched, and stores and returns the total.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_00490010.cpp --va 0x00490010 --bin pc --match 'vfunc_00@FunctionDeclStmtNode@'

struct Table_00815068
{
    void sub_0048F890(int, int, int);
};

struct Node_00490010
{
    virtual int vfunc_00(int);
    Node_00490010* m_Next;
};

extern "C" char DAT_00814F48[];
extern "C" char DAT_00815050[];
extern "C" char DAT_00815058[];
extern "C" void* DAT_00815060;
extern "C" Table_00815068 DAT_00815068;
extern "C" void* DAT_00815170;
static bool DAT_0081517C;    // file-local: the game's instruction order needs it
extern "C" int __cdecl sub_00498A00(int);

class FunctionDeclStmtNode
{
public:
    virtual int vfunc_00(int a1);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    Node_00490010* m_Field14; // +0x14
    Node_00490010* m_Field18; // +0x18
    int m_Field1C; // +0x1C
    int m_Field20; // +0x20
    int m_Field24; // +0x24
    int m_Field28; // +0x28
};

int FunctionDeclStmtNode::vfunc_00(int a1)
{
    DAT_00815170 = DAT_00814F48;
    DAT_00815060 = DAT_00815050;
    m_Field28 = 0;
    for (Node_00490010* p = m_Field14; p; p = p->m_Next) {
        m_Field28++;
    }
    DAT_0081517C = true;
    if (m_Field10) {
        DAT_00815068.sub_0048F890(sub_00498A00(m_Field10), 1, 0);
    }
    if (m_Field1C) {
        DAT_00815068.sub_0048F890(sub_00498A00(m_Field1C), 1, 0);
    }
    if (m_Field20) {
        DAT_00815068.sub_0048F890(sub_00498A00(m_Field20), 1, 0);
    }
    int size = 0;
    for (Node_00490010* s = m_Field18; s; s = s->m_Next) {
        size += s->vfunc_00(0);
    }
    DAT_00815170 = &DAT_00815068;
    DAT_00815060 = DAT_00815058;
    int total = size + m_Field28 * 2 + 11;
    m_Field24 = total;
    DAT_0081517C = false;
    return total;
}

