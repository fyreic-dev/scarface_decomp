// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VarNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VarNode::vfunc_04 (0x0048E370, 253 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Appends 16-bit operation codes, an encoded identifier, and optional child output to a buffer and returns the new position.
// ============================================================================
// bin: pc
// va: 0x0048E370
// what: Appends 16-bit operation codes, an encoded identifier, and optional child output to a buffer and returns the new position.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048E370.cpp --va 0x0048E370 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_0048E370

// unit: same source as xb 0x0006B840 (sub_0006B840): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_0048E370 (0x0006B840, 253 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int, unsigned short, int);
};

extern "C" int DAT_007C1ECC;

class Class_0048E370
{
public:
    int sub_0048E370(int a1, int a2, int a3);
    char m_pad00[0x10];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    bool m_Field18; // +0x18
};

int Class_0048E370::sub_0048E370(int a1, int a2, int a3)
{
 if(!a3)return (unsigned short)a2;
 int code;
 if(m_Field14)code=73;
 else code=36+(m_Field18!=0);
 unsigned short* buf=(unsigned short*)a1;
 unsigned short p=(unsigned short)a2;
 buf[p++]=(unsigned short)code;
 unsigned v=((unsigned (__cdecl*)(int,unsigned short))DAT_007C1ECC)(m_Field10,p);
 buf[p++]=(unsigned short)(v>>16);
 buf[p++]=(unsigned short)v;
 if(m_Field14){
  buf[p++]=77;
  p=((Object*)m_Field14)->vfunc_04(a1,p,3);
  buf[p++]=81;
  buf[p++]=40+(m_Field18!=0);
 }
 switch(a3){
 case 3:buf[p++]=46;return p;
 case 2:buf[p++]=45;return p;
 case 1:buf[p++]=44;
 }
 return p;
}

// ============================================================================
// [VERIFIED] VarNode::vfunc_03 (0x0048F9E0, 79 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0048F9E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048F9E0.cpp --va 0x0048F9E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@VarNode@@|vfunc_03@VarNode@' --size 79

struct Field14
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Object
{
    void sub_0048F890(int, int, int);
};

extern "C" Object DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

class Class_0048F9E0
{
public:
    int sub_0048F9E0(int a1);
    char m_pad00[0x10];
    int m_Field10; // +0x10
    Field14* m_Field14; // +0x14
};

int Class_0048F9E0::sub_0048F9E0(int a1)
{
    int value;

    if (!a1) {
        return 0;
    }
    value = m_Field10;
    if (m_Field10) {
        DAT_00815068.sub_0048F890(sub_00498A00(value), 1, 0);
    }
    if (m_Field14) {
        return m_Field14->vfunc_03(3) + 7;
    }
    return 4;
}

