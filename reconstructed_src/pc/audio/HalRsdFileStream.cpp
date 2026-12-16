// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/HalRsdFileStream.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_00 (0x006F3460, 67 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Lazily creates a stored resource from the object's text and parameters after activating it, then sets the status field to one.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006F3460.cpp --va 0x006F3460 --bin pc --match sub_006F3460@Obj
// bin: pc
// what: Lazily creates a stored resource from the object's text and parameters after activating it, then sets the status field to one.
// va: 0x006F3460
// tool: model not recorded
// how: read

struct Mid {const char*sub_006EB6D0();};
struct Arg {const char*p;Arg(Mid&s):p(s.sub_006EB6D0()){} Arg(const Arg&a):p(a.p){}};
extern "C" void __cdecl sub_006DCAE0(int*,Arg,int,int,int,int,int,int);

struct Base {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v09();
    virtual void v08();
    virtual void v10();
    virtual void v11();
    virtual void v13();
    virtual void v12();
    virtual void v14();
    virtual void v15(int a);
};

struct Obj : public Base {
    char pad04[0x18];
    int m1c;
    int m20;
    char pad24[0x20];
    unsigned short m44;
    void sub_006F3460();
};

void Obj::sub_006F3460() {
    int*slot=&m20;
    if (*slot == 0) {
        v15(1);
        sub_006DCAE0(slot,Arg(*(Mid*)((char*)this+4)),0,0,m1c,0,1,1);
    }
    m44 = 1;
}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_05 (0x006F34B0, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably adjusts a counter by the argument and forwards a derived value to a method.
// ============================================================================
// bin: pc
// va: 0x006F34B0
// what: Probably adjusts a counter by the argument and forwards a derived value to a method.
// tool: claude-haiku
struct V {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual int v6(int x);
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15(int x);
  virtual int v16();
};

struct Obj {
  void* vt;
  char pad[0x20 - 4];
  V* p20;
  char pad2[8];
  int p2c;
  int p30;
  int p34;
  int sub_006F34B0(int a1);
};

int Obj::sub_006F34B0(int a1) {
  int A = p34;
  if (A == 0) {
    A = p20->v16();
  }
  int d = A - p2c;
  d = d + a1;
  p2c = A - d;
  ((V*)this)->v15(3);
  return p20->v6(p30 + d);
}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_01 (0x006F34F0, 68 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::HalRsdFileStream::vfunc_01 (0x002D6450), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x006F34F0
// what: Returns the audio file stream's status (0 to 3) according to its internal state.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __fastcall sub_006F34F0(char* value, int unused)
{
    int result;
    switch ((unsigned int)(int)*(short*)((char*)(int)value + 0x44)) {
      case 2:
        result = 3;
        return result;
      case 0:
        return 0;
      case 1:
      case 3:
        return 1;
      case 4:
      case 5:
      case 6:
        return 2;
      default:
        result = 3;
        return result;
    }
}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_03 (0x006F3540, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::HalRsdFileStream::vfunc_03 (0x002D64B0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::HalRsdFileStream::vfunc_03 (0x006F3540, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006F1390(int);
extern "C" int __cdecl sub_006F13A0(int);

namespace audio {

class HalRsdFileStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
    char m_pad04[0x24];
    int m_Field28; // +0x28
};

int HalRsdFileStream::vfunc_03()
{
    if (sub_006F1390(m_Field28 & 15)) {
        return sub_006F13A0((int)(&m_Field28));
    }
    return 2048;
}

}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_09 (0x006F3570, 32 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F3570
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F3570.cpp --va 0x006F3570 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@HalRsdFileStream@audio@@|vfunc_09@HalRsdFileStream@audio@' --size 32

// Same machine code as audio::HalRsdFileStream::vfunc_09 (Proto 0x002AD670), which was matched first;
// its addresses and names were swapped for this function's.
// audio::HalRsdFileStream::vfunc_09 (Proto 0x006F3570, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772AD4[];

namespace audio {

class HalRsdFileStream {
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
    virtual int vfunc_09(int a1);
    char m_pad04[0x20];
    int m_Field24; // +0x24
};

int HalRsdFileStream::vfunc_09(int a1) {
    int result;

    result = m_Field24;
    if (!result) {
        result = (int)DAT_00772AD4;
        return result;
    }
    result = (a1 << 4) + result + 164;
    return result;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_10 (0x006F3590, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::CementLibrary::vfunc_01 (0x002ACEB0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::HalRsdFileStream::vfunc_10 (0x006F3590, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_006EB6D0();
};

namespace audio {

class HalRsdFileStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_10();
};

void HalRsdFileStream::vfunc_10()
{
    ((Object*)(int)this + 16)->sub_006EB6D0();
}

}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_07 (0x006F35A0, 117 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Starts reading up to the requested number of bytes from the audio file, capped by what is left, and returns the amount asked for.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006F35A0.cpp --va 0x006F35A0 --bin pc --match 'vfunc_07@HalRsdFileStream@audio@@|vfunc_07@HalRsdFileStream@audio@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x006F35A0
// what: Starts reading up to the requested number of bytes from the audio file, capped by what is left, and returns the amount asked for.
// how: twin
// unit: same source as xb 0x002D6520 (audio::HalRsdFileStream::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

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
    virtual void Unk_0F(int);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04(int, int, int);
};
struct VObject3 {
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
    virtual void Unk_14(int);
};

extern "C" void __cdecl sub_006DF090(...);
extern "C" void __cdecl sub_006DF0B0(...);
extern "C" void __cdecl sub_006DF0C0(...);

extern "C" int __fastcall sub_006F35A0(char* value, int unused, int value2, int value3, int value4)
{
    int value5 = *(int*)((char*)(int)value + 0x2c);
    if ((unsigned int)value5 < (unsigned int)value4) {
        *(int*)((char*)(int)value + 0x3c) = value5;
    } else {
        *(int*)((char*)(int)value + 0x3c) = value4;
    }
    if ((unsigned int)*(int*)((char*)(int)value + 0x3c) > 0) {
        sub_006DF090((unsigned int)(int)&value4, (unsigned int)0);
        ((VObject*)(int)value)->Unk_0F(2);
        ((VObject2*)*(int*)((char*)(int)value + 0x20))->Unk_04(value2, *(int*)((char*)(int)value + 0x3c), value3);
        ((VObject3*)*(int*)((char*)(int)value + 0x20))->Unk_14((int)&value4);
        sub_006DF0C0((unsigned int)(int)&value4);
        sub_006DF0B0((unsigned int)(int)&value4);
    }
    return *(int*)((char*)(int)value + 0x3c);
}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_06 (0x006F3620, 79 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably starts a playback step using the smaller of a stored count and the argument, or sets a finished state if the count is zero.
// ============================================================================
// bin: pc
// va: 0x006F3620
// what: Probably starts a playback step using the smaller of a stored count and the argument, or sets a finished state if the count is zero.
// tool: claude-haiku
struct Sub {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4(int a, int b, int c);
};

struct Obj {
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
  virtual void v15(int x);
  int pad0[(0x20 - 4) / 4];
  Sub* p20;
  int pad1[(0x2c - 0x24) / 4];
  int f2c;
  int pad2[(0x3c - 0x30) / 4];
  int m3c;
  void sub_006F3620(int a1, int a2, int a3);
};

void Obj::sub_006F3620(int a1, int a2, int a3) {
  if ((unsigned int)f2c < (unsigned int)a3) {
    m3c = f2c;
  } else {
    m3c = a3;
  }
  if ((unsigned int)m3c > 0) {
    v15(2);
    p20->v4(a1, m3c, a2);
    *(short*)((char*)this + 0x44) = 5;
  } else {
    *(short*)((char*)this + 0x44) = 6;
  }
}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_08 (0x006F3670, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F3670
// what: 
// tool: the portal's starter code (no AI)

// audio::HalRsdFileStream::vfunc_08 (PC 0x006F3670, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class HalRsdFileStream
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
    virtual bool vfunc_08(int a1);
    char m_pad04[0x38];
    int m_Field3C; // +0x3C
    char m_pad40[0x4];
    unsigned short m_Field44; // +0x44
};

bool HalRsdFileStream::vfunc_08(int a1)
{
    if (m_Field44 == 5) {
        return false;
    }
    *(int*)a1 = m_Field3C;
    m_Field44 = 4;
    return true;
}

}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_11 (0x006F36E0, 255 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances states when operations finish, allocating and processing a buffer, starting the next step, or subtracting an amount from a field.
// ============================================================================
// bin: pc
// va: 0x006F36E0
// what: Advances states when operations finish, allocating and processing a buffer, starting the next step, or subtracting an amount from a field.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F36E0.cpp --va 0x006F36E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_006F36E0

extern "C" char DAT_007F6D44[];
extern "C" void __cdecl sub_005E1BB0(int);
extern "C" void __cdecl sub_006F56E0(int*, int);
extern "C" void* __cdecl sub_006EE870(const char*);
struct Buffer { char data[0x1a4]; static void* operator new(unsigned) { return sub_006EE870(DAT_007F6D44); } };
struct IVt
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(Buffer*, int, int); virtual void v5(); virtual void v6(int); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(int);
    virtual void v16(); virtual void v17(); virtual void v18(int); virtual void v19();
    virtual void v20(); virtual bool v21(); virtual void v22(); virtual void v23();
    virtual char v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(int);
};
class Class_006F36E0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(int);
    void sub_006F36E0();
    void sub_006F3690();
    char pad04[0x1c];
    IVt* m_20;
    Buffer* m_24;
    int m_28;
    int m_2C;
    int m_30;
    char pad34[8];
    int m_3C;
    bool m_40;
    char pad41[3];
    short m_44;
};
void Class_006F36E0::sub_006F36E0()
{
    switch (m_44) {
    case 5:
        if (m_20->v21()) { m_2C -= m_3C; m_44 = 6; }
        return;
    case 3:
        if (!m_20->v21()) return;
        sub_005E1BB0((int)m_24);
        sub_006F56E0(&m_28, (int)m_24);
        m_40 = true;
        sub_006F3690();
        return;
    case 1:
        if (!m_20->v21()) return;
        if (m_20->v24() == 1) {
            m_20->v31(1);
            if (m_40) { sub_006F3690(); return; }
            m_24 = new Buffer();
            m_44 = 3;
            v15(3);
            m_20->v6(m_30);
            v15(2);
            m_20->v4(m_24, 0x1a4, 1);
            return;
        }
        m_44 = 2;
        return;
    }
}

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_15 (0x006F38C0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F38C0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F38C0.cpp --va 0x006F38C0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@HalRsdFileStream@audio@@|vfunc_15@HalRsdFileStream@audio@' --size 45

// origin-what:
// origin-tool: the portal's starter code (no AI)

// audio::HalRsdFileStream::vfunc_15 (PC 0x006F38C0, 45 bytes)

extern "C" int DAT_0085D360;

namespace audio {

class HalRsdFileStream {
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
    virtual int vfunc_15(int a1);
    char m_pad04[0x3D];
    unsigned char m_Field41; // +0x41
    char m_pad42[0x6];
    int m_Field48; // +0x48
};

int HalRsdFileStream::vfunc_15(int arg0) {
    int result = DAT_0085D360;

    if (result && m_Field41) {
        result = ((int(__cdecl *)(int, int, int, int, int))result)((int)(&m_Field48), arg0, 0, 0, 0);
        m_Field41 = (unsigned char)result;
    }
    return result;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::HalRsdFileStream::vfunc_12 (0x006F3990, 77 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F3990
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F3990.cpp --va 0x006F3990 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_12@HalRsdFileStream@audio@@|vfunc_12@HalRsdFileStream@audio@' --size 77

// origin-what: 
// origin-tool: the portal's starter code (no AI)

// audio::HalRsdFileStream::vfunc_12 (PC 0x006F3990, 77 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
    void sub_006EBBD0();
};

struct Field20
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_007F6D44[];
extern "C" char DAT_007F6D4C[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class HalRsdFileStream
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
    virtual void vfunc_15(int);
    Field10 m_Field04; // +0x04
    char m_pad05[0xB];
    Field10 m_Field10; // +0x10
    char m_pad11[0xF];
    Field20* m_Field20; // +0x20
    int m_Field24; // +0x24
};

void HalRsdFileStream::vfunc_12()
{
    int value;

    if (m_Field20) {
        vfunc_15(4);
        m_Field20->vfunc_01();
    }
    value = m_Field24;
    if (m_Field24) {
        sub_006EE890((int)DAT_007F6D44, value);
    }
    m_Field10.sub_006EBBD0();
    m_Field04.sub_006EBBD0();
    sub_006EE890((int)DAT_007F6D4C, (int)this);
}

}

