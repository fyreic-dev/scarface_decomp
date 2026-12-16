// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/MultiController.cpp (15 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 15 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_19 (0x0055EFB0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::MultiController::vfunc_19 (Proto 0x00242680), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::MultiController::vfunc_19 (Proto 0x0055EFB0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class MultiController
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
    virtual int vfunc_19();
    char m_pad04[0x30];
    int m_Field34; // +0x34
};

int MultiController::vfunc_19()
{
    return m_Field34;
}

}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_08 (0x00692820, 28 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a timer by the frame time times a rate, and fires an event when the flag is set.
// ============================================================================
// bin: pc
// va: 0x00692820
// what: Advances a timer by the frame time times a rate, and fires an event when the flag is set.
// tool: claude-haiku
class Self_00692820
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    void sub_00692820(float dt, unsigned char flag);
    char m_pad04[0xc];
    float m_10;
    float m_14;
    float m_18;
};

void Self_00692820::sub_00692820(float dt, unsigned char flag)
{
    m_10 = dt * m_18 + m_10;
    if (flag == 1) {
        v9();
    }
}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_10 (0x00692840, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a number at +0x18.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00692840.cpp --va 0x00692840 --bin pc --match 'sub_00692840'
// bin: pc
// va: 0x00692840
// what: Stores a number at +0x18.
// how: twin
// unit: same source as xb 0x000CE7F0 (sub_000CE7F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'set float field', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_00692840
{
public:
    void sub_00692840(float value);
    char m_pad00[0x18];
    float m_Field18; // +0x18
};

void Class_00692840::sub_00692840(float value)
{
    m_Field18 = value;
}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_17 (0x00692860, 27 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::MultiController::vfunc_17 (Proto 0x002240A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::MultiController::vfunc_17 (Proto 0x00692860, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class MultiController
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
    virtual int vfunc_17(int a1, int a2);
    char m_pad04[0x10];
    float m_Field14; // +0x14
    char m_pad18[0x8];
    float m_Field20; // +0x20
    float m_Field24; // +0x24
};

int MultiController::vfunc_17(int a1, int a2)
{
    *(float*)a1 = m_Field20 * m_Field14;
    *(float*)a2 = m_Field24 * m_Field14;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_20 (0x00692880, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the animation controller's mode and, when it changes, refreshes its frame and whether it is playing.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00692880.cpp --va 0x00692880 --bin pc --match 'vfunc_20@MultiController@pure3d@@|vfunc_20@MultiController@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00692880
// what: Sets the animation controller's mode and, when it changes, refreshes its frame and whether it is playing.
// how: twin
// unit: same source as proto 0x002240C0 (pure3d::MultiController::vfunc_20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the proto match), carried over by port_twins.py

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual double Unk_16();
};

extern "C" int __fastcall sub_00692880(char* value, int unused, int value2)
{
    int value3;
    int result = value2;
    if (*(int*)((char*)(int)value + 0x30) != result) {
        *(int*)((char*)(int)value + 0x30) = result;
        *(float*)((char*)(int)value + 0x2c) = (float)((VObject*)(int)value)->Unk_16();
        value3 = *(int*)((char*)(int)value + 0x34);
        if (value3 != 3) {
            if (value3 != 5) {
                *(unsigned char*)((char*)(int)value + 0x38) = 1;
                return 1;
            }
        }
        result = 0;
        *(unsigned char*)((char*)(int)value + 0x38) = (unsigned char)result;
    }
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_14 (0x006928C0, 226 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clamps playback position to scaled bounds, propagates normalized time and mode to children, and updates derived direction state.
// ============================================================================
// bin: pc
// va: 0x006928C0
// what: Clamps playback position to scaled bounds, propagates normalized time and mode to children, and updates derived direction state.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_0072f994;
struct Child {
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual float c12();
    virtual void c13();
    virtual void c14(float);
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18(int);
};

class Obj {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual float v22();
    void sub_006928C0(float x);
};

struct Unk_006928C0 {
    char pad_00[0x14];   /* off 0x0 */
    float unk14;         /* off 0x14 */
    char pad_18[0x4];    /* off 0x18 */
    float unk1c;         /* off 0x1c */
    float unk20;         /* off 0x20 */
    float unk24;         /* off 0x24 */
    char pad_28[0x4];    /* off 0x28 */
    float unk2c;         /* off 0x2c */
    char pad_30[0x4];    /* off 0x30 */
    int unk34;           /* off 0x34 */
    unsigned char unk38; /* off 0x38 */
    char pad_39[0x3];    /* off 0x39 */
    unsigned unk3c;      /* off 0x3c */
    void *unk40;         /* off 0x40 */
};

void Obj::sub_006928C0(float x) {
    Unk_006928C0 *self = (Unk_006928C0 *)this;
    float value_a = self->unk24 * self->unk14;
    float value_b = self->unk20 * self->unk14;
    float r = (x >= value_b && x <= value_a) ? x : (x > value_a ? value_a : value_b);
    self->unk1c = r;
    if (r > 0.0f) {
        r = r / self->unk14;
    } else {
        r = 0.0f;
    }
    x = r;
    for (unsigned i = 0; i < self->unk3c; ++i) {
        float t = ((Child **)self->unk40)[i]->c12();
        ((Child **)self->unk40)[i]->c18(self->unk34);
        ((Child **)self->unk40)[i]->c14(t * x);
    }
    self->unk2c = v22();
    int k = self->unk34;
    self->unk38 = (k == 3 || k == 5) ? 0 : 1;
}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_16 (0x006929B0, 271 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Normalizes new playback bounds, clamps current time, updates every child's scaled range and mode, and refreshes direction state.
// ============================================================================
// bin: pc
// va: 0x006929B0
// what: Normalizes new playback bounds, clamps current time, updates every child's scaled range and mode, and refreshes direction state.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_00763ffc;

struct Ent {
  virtual void e00(); virtual void e01(); virtual void e02(); virtual void e03();
  virtual void e04(); virtual void e05(); virtual void e06(); virtual void e07();
  virtual void e08(); virtual void e09(); virtual void e10(); virtual void e11();
  virtual float e12();
  virtual void e13(); virtual void e14(); virtual void e15();
  virtual void e16(float a, float b);
  virtual void e17();
  virtual void e18(int x);
};

class Cls {
public:
  virtual void c00(); virtual void c01(); virtual void c02(); virtual void c03();
  virtual void c08(); virtual void c09(); virtual void c10(); virtual void c11();
  virtual void c04(); virtual void c05(); virtual void c06(); virtual void c07();
  virtual void c12(); virtual void c13(); virtual void c14(); virtual void c15();
  virtual void c16(); virtual void c17(); virtual void c18(); virtual void c19();
  virtual void c20(); virtual void c21();
  virtual float c22();
  int pad00[4];
  void sub_006929B0(float a, float b);
  float f14;
  int pad28;
  volatile float f1c;
  float f20;
  float f24;
  float pad18;
  float f2c;
  int f30;
  int f34;
  unsigned char f38;
  unsigned char pad39[3];
  unsigned int f3c;
  Ent** f40;
};

void Cls::sub_006929B0(float arg0, float arg1) {
    float value1 = DAT_00763ffc / f14;
    float value2 = arg0 * value1;
    float value3 = value1 * arg1;
    if (value2 == f20 && value3 == f24) return;

    f24 = value3;
    float& value = f20;
    value = value2;

    float value4;
    if (f1c >= arg0 && f1c <= arg1) {
        value4 = f1c;
    } else if (f1c > arg1) {
        value4 = arg1;
    } else {
        value4 = arg0;
    }
    f1c = value4;

    unsigned i = 0;
    if (f3c > 0) {
        do {
            float value5 = f40[i]->e12();
            f40[i]->e18(f34);
            f40[i]->e16(value5 * f20, value5 * f24);
            ++i;
        } while (i < (unsigned)f3c);
    }

    f2c = c22();
    f38 = (f34 == 3 || f34 == 5) ? 0 : 1;
}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_18 (0x00692AC0, 91 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Propagates a changed mode to all children and refreshes the cached state.
// ============================================================================
// bin: pc
// va: 0x00692AC0
// what: Propagates a changed mode to all children and refreshes the cached state.
// how: read
// tool: claude-haiku
class VB_692AC0 {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18(int a);
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual float v22();
};

class Self_692AC0 : public VB_692AC0 {
public:
  char pad_04[0x28];
  float m_2c;
  int m_30;
  int m_34;
  bool m_38;
  char pad_39[3];
  unsigned int m_3c;
  VB_692AC0** m_40;
  void sub_00692AC0(int a1);
};

void Self_692AC0::sub_00692AC0(int a1) {
  if (m_34 == a1) return;
  m_34 = a1;
  for (unsigned int i = 0; i < m_3c; i++) {
    m_40[i]->v18(a1);
  }
  m_2c = v22();
  m_38 = !(m_34 == 3 || m_34 == 5);
}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_21 (0x00692B20, 58 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Gives the controller's frame count, or (in cycle mode 0) whether every track says yes.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00692B20.cpp --va 0x00692B20 --bin pc --match 'vfunc_21@MultiController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00692B20
// what: Gives the controller's frame count, or (in cycle mode 0) whether every track says yes.
// how: twin
// unit: same source as xb 0x00272580 (xb_00272580): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

// Drops the reference p holds and clears it.
template <class T> inline void Release(T*& p)
{
    if (p)
    {
        p->vfunc_01();
        p = 0;
    }
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10();
    virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual void vfunc_23();
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();
    char m_pad0C[0x20];
    float m_Field2C;      // +0x2C
};

class MultiController : public FrameController
{
public:
    virtual ~MultiController();
    virtual void vfunc_18(unsigned int cycle);
    virtual void vfunc_20(unsigned int frames);
    virtual int vfunc_21();
    virtual bool vfunc_24();
    unsigned int m_Frames;            // +0x30
    unsigned int m_Cycle;             // +0x34
    bool m_Field38;                   // +0x38
    char m_pad39[0x03];
    unsigned int m_TrackCount;        // +0x3C
    FrameController** m_Tracks;       // +0x40
};

int MultiController::vfunc_21()
{
    if (!m_Cycle)
    {
        for (unsigned int i = 0; i < m_TrackCount; i++)
            if (!m_Tracks[i]->vfunc_21())
                return 0;
        return 1;
    }
    return m_Frames;
}

}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_22 (0x00692B60, 324 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a value based on mode, scaled bounds, current position and count, or a constant selected by mode, zero count or object checks.
// ============================================================================
// bin: pc
// va: 0x00692B60
// what: Returns a value based on mode, scaled bounds, current position and count, or a constant selected by mode, zero count or object checks.
// tool: gpt-6.1-sol
// how: read

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_03();
    virtual void vfunc_02();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_11();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual int vfunc_21();
};

extern "C" float DAT_0072F994;
extern "C" float DAT_0076AC30;

class Class_00692B60
{
public:
    float sub_00692B60();
    char m_pad00[0x14];
    float m_Field14;
    char m_pad18[0x4];
    float m_Field1C;
    float m_Field20;
    float m_Field24;
    char m_pad28[0x8];
    unsigned int m_Field30;
    unsigned m_Field34;
    char m_pad38[0x4];
    unsigned int m_Field3C;
    Object **m_Field40;
};

float Class_00692B60::sub_00692B60() {
 float B;
 float A=m_Field20*m_Field14;
 B=m_Field24*m_Field14;
 float C=B-A;
 switch(m_Field34) {
 case 4: if(!m_Field30)goto empty;
 return (float)m_Field30*C*2.0f-(m_Field1C-A);
 case 5: if(!m_Field30)goto empty;
 return (float)m_Field30*C*2.0f-(B-m_Field1C);
 case 2: if(!m_Field30)goto empty;
 return (float)m_Field30*C-(m_Field1C-A);
 case 3: if(!m_Field30){empty:return DAT_0076AC30;}
 return (float)m_Field30*C-(B-m_Field1C);
 case 0: for(unsigned i=0;i<m_Field3C;++i)if(!m_Field40[i]->vfunc_21())return DAT_0076AC30;return C;
 case 1: default:return DAT_0072F994;
 }
}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_24 (0x00692CB0, 79 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether the controller is done: in cycle mode 0 when every track is, otherwise when its length is 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00692CB0.cpp --va 0x00692CB0 --bin pc --match 'vfunc_24@MultiController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00692CB0
// what: Says whether the controller is done: in cycle mode 0 when every track is, otherwise when its length is 0.
// how: twin
// unit: same source as xb 0x00272700 (xb_00272700): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

// Drops the reference p holds and clears it.
template <class T> inline void Release(T*& p)
{
    if (p)
    {
        p->vfunc_01();
        p = 0;
    }
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10();
    virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual void vfunc_23();
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();
    char m_pad0C[0x20];
    float m_Field2C;      // +0x2C
};

class MultiController : public FrameController
{
public:
    virtual ~MultiController();
    virtual void vfunc_18(unsigned int cycle);
    virtual void vfunc_20(unsigned int frames);
    virtual int vfunc_21();
    virtual bool vfunc_24();
    unsigned int m_Frames;            // +0x30
    unsigned int m_Cycle;             // +0x34
    bool m_Field38;                   // +0x38
    char m_pad39[0x03];
    unsigned int m_TrackCount;        // +0x3C
    FrameController** m_Tracks;       // +0x40
};

bool MultiController::vfunc_24()
{
    if (!m_Cycle)
    {
        for (unsigned int i = 0; i < m_TrackCount; i++)
            if (!m_Tracks[i]->vfunc_24())
                return false;
        return true;
    }
    return m_Field2C == 0.0f;
}

}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_25 (0x00692D00, 171 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets the controller: 30 frames a second, at frame 0, its end from its frame count, and resets every track to the same range.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00692D00.cpp --va 0x00692D00 --bin pc --match 'vfunc_25@MultiController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00692D00
// what: Resets the controller: 30 frames a second, at frame 0, its end from its frame count, and resets every track to the same range.
// how: twin
// unit: same source as xb 0x00272760 (xb_00272760): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

// Drops the reference p holds and clears it.
template <class T> inline void Release(T*& p)
{
    if (p)
    {
        p->vfunc_01();
        p = 0;
    }
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

extern "C" float __cdecl sub_00275E40(float* length, bool* playing, float frame, float delta, float start, float end, bool once, unsigned int cycle);

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual void vfunc_13();
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual void vfunc_23();
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                      // +0x64: resets
    char m_pad0C[0x04];
    float m_Field10;      // +0x10: time to advance by
    float m_Rate;         // +0x14: frames a second
    float m_Field18;      // +0x18
    float m_Frame;        // +0x1C
    float m_Start;        // +0x20
    float m_End;          // +0x24
    float m_Field28;      // +0x28
    float m_Field2C;      // +0x2C
};

class MultiController : public FrameController
{
public:
    virtual ~MultiController();
    virtual void vfunc_18(unsigned int cycle);
    virtual void vfunc_20(unsigned int frames);
    virtual int vfunc_21();
    virtual bool vfunc_24();
    virtual void vfunc_09();
    virtual void vfunc_14(float frame);
    virtual void vfunc_25();
    unsigned int m_Frames;            // +0x30
    unsigned int m_Cycle;             // +0x34
    bool m_Field38;                   // +0x38
    char m_pad39[0x03];
    unsigned int m_TrackCount;        // +0x3C
    FrameController** m_Tracks;       // +0x40
};

void MultiController::vfunc_25()
{
    m_Field10 = 0;
    m_Rate = 30.0f;
    m_Field18 = 1.0f;
    m_Frame = 0;
    m_Start = 0;
    float end = (m_Field28 - 1.0f) * (1.0f / 30.0f);
    if (end < 0.0f)
        end = 0.0f;
    m_End = end;
    m_Field2C = 3.402823466e+38f;
    m_Frames = 0;
    m_Cycle = 0;
    for (unsigned int i = 0; i < m_TrackCount; i++)
    {
        m_Tracks[i]->vfunc_25();
        float length = m_Tracks[i]->vfunc_12();
        m_Tracks[i]->vfunc_16(length * m_Start, length * m_End);
        m_Tracks[i]->vfunc_18(0);
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_09 (0x00692E50, 137 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances the controller by the time waiting at +0x10 and, while it still has length, every track by the same time.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00692E50.cpp --va 0x00692E50 --bin pc --match 'vfunc_09@MultiController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00692E50
// what: Advances the controller by the time waiting at +0x10 and, while it still has length, every track by the same time.
// how: twin
// unit: same source as xb 0x002728B0 (xb_002728B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

// Drops the reference p holds and clears it.
template <class T> inline void Release(T*& p)
{
    if (p)
    {
        p->vfunc_01();
        p = 0;
    }
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

extern "C" float __cdecl sub_0066EB90(float* length, bool* playing, float frame, float delta, float start, float end, bool once, unsigned int cycle);

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual void vfunc_13();
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual void vfunc_23();
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                      // +0x64: resets
    char m_pad0C[0x04];
    float m_Field10;      // +0x10: time to advance by
    float m_Rate;         // +0x14: frames a second
    float m_Field18;      // +0x18
    float m_Frame;        // +0x1C
    float m_Start;        // +0x20
    float m_End;          // +0x24
    float m_Field28;      // +0x28
    float m_Field2C;      // +0x2C
};

class MultiController : public FrameController
{
public:
    virtual ~MultiController();
    virtual void vfunc_18(unsigned int cycle);
    virtual void vfunc_20(unsigned int frames);
    virtual int vfunc_21();
    virtual bool vfunc_24();
    virtual void vfunc_09();
    virtual void vfunc_14(float frame);
    virtual void vfunc_25();
    unsigned int m_Frames;            // +0x30
    unsigned int m_Cycle;             // +0x34
    bool m_Field38;                   // +0x38
    char m_pad39[0x03];
    unsigned int m_TrackCount;        // +0x3C
    FrameController** m_Tracks;       // +0x40
};

void MultiController::vfunc_09()
{
    m_Frame = sub_0066EB90(&m_Field2C, &m_Field38, m_Frame, m_Rate * m_Field10 * 0.001f, m_Start * m_Rate, m_End * m_Rate, vfunc_21() == 0, m_Cycle);
    if (m_Field2C > 0.0f)
    {
        for (unsigned int i = 0; i < m_TrackCount; i++)
            m_Tracks[i]->vfunc_08(m_Field10, true);
    }
    m_Field10 = 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_05 (0x00693230, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00693230
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00693230.cpp --va 0x00693230 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@MultiController@pure3d@@|vfunc_05@MultiController@pure3d@' --size 31

// unit: byte twin of xb 0x00272D40 (pure3d::MultiController::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::MultiController::vfunc_05 (Proto 0x00224AA0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::MultiController::vfunc_05 (Proto 0x00272D40, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00693230 {
    int sub_006930E0(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class MultiController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int MultiController::vfunc_05() {
    int value;

    value = sub_006E97D0(76);
    if (value) {
        return ((Unk_00693230 *)value)->sub_006930E0((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::MultiController::vfunc_03 (0x00693250, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::MultiController::vfunc_03 (0x00693250, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006931E0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class MultiController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual MultiController* vfunc_03(int a1);
};

MultiController* MultiController::vfunc_03(int a1)
{
    sub_006931E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

