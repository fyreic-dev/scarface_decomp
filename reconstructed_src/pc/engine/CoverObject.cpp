// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CoverObject.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CoverObject::vfunc_00 (0x0051BEE0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CoverObject::vfunc_00 (0x0051BEE0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824768[];

class CoverObject
{
public:
    virtual void* vfunc_00();
};

void* CoverObject::vfunc_00()
{
    return DAT_00824768;
}

// ============================================================================
// [VERIFIED] CoverObject::vfunc_01 (0x0051C200, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CoverObject::vfunc_01 (0x0051C200, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0051BE70(void);
extern "C" void __cdecl sub_0043CE70(int);

class CoverObject
{
public:
    virtual void vfunc_00();
    virtual CoverObject* vfunc_01(int a1);
};

CoverObject* CoverObject::vfunc_01(int a1)
{
    sub_0051BE70();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CoverObject::vfunc_29 (0x0051C220, 54 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0051C220
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0051C220.cpp --va 0x0051C220 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@CoverObject@@|vfunc_29@CoverObject@' --size 54

// Same machine code as CoverObject::vfunc_29 (0x00113100), which was matched first;
// its addresses and names were swapped for this function's.
// CoverObject::vfunc_29 (0x0051C220, 54 bytes)

struct Unk_0051C220 {
    int field_00; /* off 0x00 */
    int field_04; /* off 0x04 */
    int field_08; /* off 0x08 */
};

struct Object {
    int sub_0051AF90(int, int);
};

extern "C" Object *DAT_008239E8;

class CoverObject {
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
    virtual int vfunc_29(int a1);
    char m_pad04[0x60];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    char m_pad70[0x4];
    int m_Field74; // +0x74
};

int CoverObject::vfunc_29(int arg0) {
    Unk_0051C220 *ptr = (Unk_0051C220 *)arg0;
    int result = arg0;

    m_Field64 = ptr->field_00;
    m_Field68 = ptr->field_04;
    m_Field6C = ptr->field_08;
    if ((m_Field74 & 0x7F0) != 0x7F0) {
        result = DAT_008239E8->sub_0051AF90((int)this, arg0);
    }
    return result;
}

// ============================================================================
// [VERIFIED] CoverObject::vfunc_30 (0x0051C260, 174 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Updates orientation, rotates the prior direction by the change, and writes the adjusted direction back when indexed state is available.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0051C260.cpp --va 0x0051C260 --bin pc --match sub_0051C260@C
// bin: pc
// what: Updates orientation, rotates the prior direction by the change, and writes the adjusted direction back when indexed state is available.
// va: 0x0051C260
// tool: gpt-6.1-sol
// how: read

extern "C" void* __cdecl memcpy(void*,const void*,unsigned);
struct Vec {
 float x,y,z;
 Vec(){}
 Vec(float a,float b,float c):x(a),y(b),z(c){}
 Vec(const Vec& v){memcpy(this,&v,12);}
};
struct Quat {
 float x,y,z,w;
 void sub_006627E0(const Vec*,const Vec*);
 Vec* sub_00662610(const Vec*,Vec*);
};
struct C;
struct Mgr {
 void sub_0051AFC0(Vec*,C*);
 void sub_0051B830(C*,Vec*);
};
extern "C" Mgr* DAT_008239E8;
struct C {
 char pad[0x54];Vec pos;char pad60[0x14];unsigned flags;
 void sub_00442160(const Vec*);
 void sub_0051C260(const Vec*);
};
void C::sub_0051C260(const Vec* v) {
 struct Frame{Vec work,orig;Quat q; Frame(const Vec& p):orig(p){}} f(pos);
 Vec& orig=f.orig;Vec& work=f.work;Quat& q=f.q;
 if((flags&0x7f0)!=0x7f0)DAT_008239E8->sub_0051AFC0(&work,this);
 else {work.x=0;work.y=0;work.z=1;}
 sub_00442160(v);
 q.sub_006627E0(&orig,v);
 q.sub_00662610(&work,&work);
 if((flags&0x7f0)!=0x7f0)DAT_008239E8->sub_0051B830(this,&work);
}

// ============================================================================
// [VERIFIED] CoverObject::vfunc_32 (0x0051C310, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CoverObject::vfunc_32 (0x00113140), which was matched first;
// its addresses and names were swapped for this function's.
// CoverObject::vfunc_32 (0x0051C310, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CoverObject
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
    virtual void vfunc_30(int);
    virtual void vfunc_31();
    virtual void vfunc_32(int a1);
    void sub_00442090(int);
};

void CoverObject::vfunc_32(int a1)
{
    vfunc_30(a1 + 32);
    sub_00442090(a1);
}

// ============================================================================
// [VERIFIED] CoverObject::vfunc_13 (0x0051C7D0, 113 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably flags this object and, when it has a linked target, passes the matching sub-entry to one of two handlers.
// ============================================================================
// bin: pc
// va: 0x0051C7D0
// what: Probably flags this object and, when it has a linked target, passes the matching sub-entry to one of two handlers.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0051C7D0.cpp --va 0x0051C7D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@CoverObject@@|vfunc_13@CoverObject@' --size 113

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007BA6C8[];
extern "C" char DAT_007C94BC[];
extern "C" int __cdecl sub_004447B0(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Class_0051C7D0 {
  public:
    void sub_0051C7D0();
    void sub_0051C6B0(int);
    void sub_0051C710(int);
    char m_pad00[0x1E];
    unsigned char m_Field1E; // +0x1E
    char m_pad1F[0x59];
    unsigned char m_Field78; // +0x78
    char m_pad79[0x7];
    int m_Field80; // +0x80
};

void Class_0051C7D0::sub_0051C7D0() {
    int value = m_Field80;
    m_Field1E |= 2;
    if (!m_Field80) {
        return;
    }
    if (!(m_Field78 & 1)) {
        int ptr = sub_007027CC(sub_004447B0(value), 0, (int)DAT_007B8C70, (int)DAT_007BA6C8, 0);
        if (ptr) {
            sub_0051C6B0(ptr);
        }
    } else {
        int ptr = sub_007027CC(sub_004447B0(value), 0, (int)DAT_007B8C70, (int)DAT_007C94BC, 0);
        if (ptr) {
            sub_0051C710(ptr);
        }
    }
}

