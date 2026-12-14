// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AssignExprNode.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AssignExprNode::vfunc_04 (0x0048E7F0, 331 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits child operations, an encoded identifier, mode-specific codes, and any required conversion code, returning the buffer position.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048E7F0.cpp --va 0x0048E7F0 --bin pc --match sub_0048E7F0@Self
// bin: pc
// what: Emits child operations, an encoded identifier, mode-specific codes, and any required conversion code, returning the buffer position.
// va: 0x0048E7F0
// tool: gpt-6.1-sol
// how: read

static __declspec(noinline) unsigned short sub_0048D260(unsigned sel,unsigned code) {
if(sel==3){switch(code){case 0:return 62;case 1:return 60;case 2:return 61;}}
else if(sel==2){switch(code){case 0:return 65;case 1:return 63;case 3:return 64;}}
else if(sel==1){switch(code){case 0:return 68;case 2:return 66;case 3:return 67;}}
return 89;
}
extern "C" unsigned (__cdecl *DAT_007C1ECC)(int,unsigned short);
struct V{virtual void v0();virtual void v1();virtual void v2();virtual void v3();
 virtual unsigned v4(unsigned short*,unsigned short,unsigned);
};
struct Self{
 char p0[0x10];int id;bool flag;char p15[3];V*a,*b;unsigned mode;
 unsigned sub_0048E7F0(unsigned short*,unsigned short,unsigned);
};
unsigned Self::sub_0048E7F0(unsigned short*out,unsigned short initial,unsigned other){
 unsigned short n=a->v4(out,initial,mode);
 if(b){
  if(mode==3)out[n++]=0x4d;
  out[n++]=0x49;
  unsigned value=DAT_007C1ECC(id,n);
  out[n++]=(unsigned short)(value>>16);
  out[n++]=(unsigned short)value;
  out[n++]=0x4d;
  n=b->v4(out,n,3);
  out[n++]=0x51;
  out[n++]=(flag?1:0)+0x2a;
  if(mode==3)out[n++]=0x52;
 }else{
  out[n++]=(flag?1:0)+0x26;
  unsigned value=DAT_007C1ECC(id,n);
  out[n++]=(unsigned short)(value>>16);
  out[n++]=(unsigned short)value;
 }
 switch(mode){
 case 1:out[n++]=0x2f;break;
 case 2:out[n++]=0x30;break;
 case 3:out[n++]=0x31;break;
 }
 if(other!=mode)out[n++]=sub_0048D260(mode,other);
 return n;
}

// ============================================================================
// [VERIFIED] AssignExprNode::vfunc_05 (0x0048E940, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048E940.cpp --va 0x0048E940 --bin pc --match 'vfunc_05@AssignExprNode@@|vfunc_05@AssignExprNode@'
// bin: pc
// va: 0x0048E940
// unit: byte twin of xb 0x0006D2D0 (AssignExprNode::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// AssignExprNode::vfunc_05 (0x0006D2D0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field18
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
};

class AssignExprNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    char m_pad04[0x14];
    Field18* m_Field18; // +0x18
};

void AssignExprNode::vfunc_05()
{
    m_Field18->vfunc_05();
}

// ============================================================================
// [VERIFIED] AssignExprNode::vfunc_03 (0x0048FC30, 155 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably computes an expression's encoded length including optional operands and type conversion.
// ============================================================================
// bin: pc
// va: 0x0048FC30
// what: Probably computes an expression's encoded length including optional operands and type conversion.
// how: read
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_0048FC30.cpp --va 0x0048FC30 --bin pc --match 'sub_0048FC30' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// sub_0048FC30 (155 bytes): thiscall with one stack arg, returns int.

struct Field18
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
    virtual void vfunc_04();
    virtual int vfunc_05();
};

struct Field1C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Object
{
    void sub_0048F890(char*, int, int);
};

extern "C" Object DAT_00815068;
extern "C" char* __cdecl sub_00498A00(unsigned int v);

class Class_0048FC30
{
public:
    int sub_0048FC30(int a1);
    char m_pad00[0x10];
    int m_Field10;
    char m_pad14[0x4];
    Field18* m_Field18;
    Field1C* m_Field1C;
    int m_Field20;
};

int Class_0048FC30::sub_0048FC30(int a1)
{
    int ebx, edi;
    m_Field20 = m_Field18->vfunc_05();
    if (!m_Field20) {
        m_Field20 = a1;
    }
    if (m_Field20 == 0) {
        m_Field20 = 3;
    }
    ebx = 0;
    if (a1 != m_Field20) {
        ebx = 1;
    }
    edi = m_Field18->vfunc_03(m_Field20);
    if (m_Field10) {
        DAT_00815068.sub_0048F890(sub_00498A00(m_Field10), 1, 0);
    }
    if (m_Field1C) {
        if (m_Field20 == 3) {
            return m_Field1C->vfunc_03(3) + edi + ebx + 9;
        }
        return m_Field1C->vfunc_03(3) + edi + ebx + 7;
    }
    return edi + ebx + 4;
}

