// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ObjectDeclNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ObjectDeclNode::vfunc_04 (0x0048F1F0, 166 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits a fixed three-word prefix and a child instruction, appends a code selected by the requested kind and returns the index.
// ============================================================================
// bin: pc
// va: 0x0048F1F0
// what: Emits a fixed three-word prefix and a child instruction, appends a code selected by the requested kind and returns the index.
// tool: gpt-6-luna
// how: read

class Emit{public:int sub_0048F080(unsigned short*,int,int);int sub_0048F1F0(unsigned short*,int,int);};
int Emit::sub_0048F1F0(unsigned short*buf,int i,int kind){
buf[(unsigned short)i++]=0x45;
buf[(unsigned short)i++]=0;
buf[(unsigned short)i++]=0;
i=sub_0048F080(buf,i,1);
if(kind!=1){
 int c;
 switch(kind){
 case 0:c=0x44;break;
 case 2:c=0x42;break;
 case 3:c=0x43;break;
 default:c=0x59;break;
 }
 buf[(unsigned short)i++]=(unsigned short)c;
}
return(unsigned short)i;
}

// ============================================================================
// [VERIFIED] ObjectDeclNode::vfunc_03 (0x0048FFF0, 23 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0048FFF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048FFF0.cpp --va 0x0048FFF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@ObjectDeclNode@@|vfunc_03@ObjectDeclNode@' --size 23

// unit: same source as xb 0x0006E8B0 (ObjectDeclNode::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ObjectDeclNode::vfunc_03 (0x0006E8B0, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __stdcall sub_0048FF30(int);

class ObjectDeclNode {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1);
};

int ObjectDeclNode::vfunc_03(int a1) {
    int value;

    value = sub_0048FF30(1);
    value += 3;
    if (a1 != 1) {
        value += 1;
    }
    return value;
}

