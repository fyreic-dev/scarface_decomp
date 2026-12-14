// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/IntBinaryExprNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] IntBinaryExprNode::vfunc_03 (0x0048DD80, 74 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a count from two virtual lookups plus one, adjusted by a mode field and the argument.
// ============================================================================
// bin: pc
// va: 0x0048DD80
// what: Returns a count from two virtual lookups plus one, adjusted by a mode field and the argument.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048DD80.cpp --va 0x0048DD80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@IntBinaryExprNode@@|vfunc_03@IntBinaryExprNode@' --size 74

class Vt_0048DD80
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual int v3(int a) { return 0; }
};

class Class_0048DD80
{
public:
    int sub_0048DD80(int a1);
    char m_pad00[0x14];
    void sub_0048DB60();
    Vt_0048DD80* m_Field14;  // +0x14
    Vt_0048DD80* m_Field18;  // +0x18
    int m_Field1C;           // +0x1c
    int m_Field20;           // +0x20
};

int Class_0048DD80::sub_0048DD80(int a1)
{
    sub_0048DB60();
    unsigned int r = (m_Field18->v3(m_Field1C)) + (m_Field14->v3(m_Field1C)) + 1;
    if (m_Field20 == 0x1e || m_Field20 == 0x1d) {
        r++;
    }
    if (a1 != 1) {
        r++;
    }
    return r;
}

// ============================================================================
// [VERIFIED] IntBinaryExprNode::vfunc_04 (0x0048DDD0, 258 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes two child results and operation markers into a 16-bit buffer, returning the final position.
// ============================================================================
// bin: pc
// va: 0x0048DDD0
// what: Writes two child results and operation markers into a 16-bit buffer, returning the final position.
// tool: gpt-6.1-sol
// how: read

struct Sub {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual int v4(unsigned short* b, int a, int c);
};

class Cls {
public:
  unsigned sub_0048DDD0(unsigned short* buf, int a2, int a3);
  int pad00[5];
  Sub* f14;
  Sub* f18;
  int f1c;
  int f20;
};

unsigned Cls::sub_0048DDD0(unsigned short* buf,int a2,int a3){
 int ax;
 if(f20!=30 && f20!=29){
  ax=f18->v4(buf,a2,f1c);
  ax=f14->v4(buf,ax,f1c);
  buf[(unsigned short)ax++]=(unsigned short)f20;
 }else{
  ax=f14->v4(buf,a2,f1c);
  buf[(unsigned short)ax++]=(f20==30)+10;
  int mark=(unsigned short)ax++;
  ax=f18->v4(buf,ax,f1c);
  buf[mark]=ax;
 }
 if(a3!=1){
  unsigned short code;
  switch(a3){
  case 0:code=0x44;break;
  case 2:code=0x42;break;
  case 3:code=0x43;break;
  default:code=0x59;break;
  }
  buf[(unsigned short)ax++]=code;
 }
 return (unsigned short)ax;
}

