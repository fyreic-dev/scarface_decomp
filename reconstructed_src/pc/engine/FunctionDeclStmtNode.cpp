// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FunctionDeclStmtNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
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

