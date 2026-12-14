// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/HalRadicalAdpcmDecodeStream.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 9 of 10 functions matched (90.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_02 (0x0050C290, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::HalRadicalAdpcmDecodeStream::vfunc_02 (Proto 0x002AD3B0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::HalRadicalAdpcmDecodeStream::vfunc_02 (Proto 0x0050C290, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class HalRadicalAdpcmDecodeStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void* vfunc_02();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

void* HalRadicalAdpcmDecodeStream::vfunc_02()
{
    return &m_Field08;
}

}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_08 (0x006F5470, 65 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F5470
// what: Starts the next read of an ADPCM stream: nothing (false) in state 3; otherwise asks 0x006F1440 for a
// what: read into the buffer at +8, sized by 0x006F1490 from the source's answer and +0x18, hands the
// what: caller its result, moves to state 2 and returns true.
// tool: Claude Fable 5.2

// audio::HalRadicalAdpcmDecodeStream::vfunc_08 (PC 0x006F5470, 65 bytes)
extern "C" int __cdecl sub_006F1490(int a1, int a2);
extern "C" int __cdecl sub_006F1440(void* buffer, int a2);

namespace audio {

struct Class_006F5470_Source
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
};

class HalRadicalAdpcmDecodeStream
{
public:
    bool vfunc_08(int* result);
    int m_Field00;
    Class_006F5470_Source* m_Source;   // +0x04
    char m_Buffer[0x10];               // +0x08
    int m_Field18;                     // +0x18
    int m_State;                       // +0x1C
};

bool HalRadicalAdpcmDecodeStream::vfunc_08(int* result)
{
    if (m_State == 3) {
        return false;
    }
    *result = sub_006F1440(m_Buffer, sub_006F1490(m_Source->vfunc_02(), m_Field18));
    m_State = 2;
    return true;
}

}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_00 (0x006F54C0, 32 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F54C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F54C0.cpp --va 0x006F54C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@HalRadicalAdpcmDecodeStream@audio@@|vfunc_00@HalRadicalAdpcmDecodeStream@audio@' --size 32

// Same machine code as audio::HalRadicalAdpcmDecodeStream::vfunc_00 (Proto 0x002AD350), which was matched first;
// its addresses and names were swapped for this function's.
// audio::HalRadicalAdpcmDecodeStream::vfunc_00 (Proto 0x006F54C0, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field04
{
    virtual void vfunc_00();
};

struct Object
{
    virtual void vfunc_00();
    virtual int vfunc_01();
};

namespace audio {

class HalRadicalAdpcmDecodeStream
{
public:
    virtual void vfunc_00();
    Field04* m_Field04; // +0x04
    char m_pad08[0x14];
    int m_Field1C; // +0x1C
};

void HalRadicalAdpcmDecodeStream::vfunc_00()
{
    Field04* value;

    value = m_Field04;
    m_Field1C = 1;
    if (!((Object*)value)->vfunc_01()) {
        m_Field04->vfunc_00();
        return;
    }
}

}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_01 (0x006F54E0, 56 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::HalRadicalAdpcmDecodeStream::vfunc_01 (Proto 0x002AD370), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006F54E0
// what: Reports the ADPCM decode stream's status as 0, 1, 2 or 3 from its internal state.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __fastcall sub_006F54E0(char* value, int unused)
{
    switch ((unsigned int)*(int*)((char*)(int)value + 0x1c)) {
      case 0:
        return 0;
      case 1:
        return 1;
      case 2:
      case 3:
      case 4:
        return 2;
    }
    return 3;
}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_03 (0x006F5520, 56 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a ratio computed from two lookups, multiplying one by the other and dividing by the third.
// ============================================================================
// bin: pc
// va: 0x006F5520
// what: Returns a ratio computed from two lookups, multiplying one by the other and dividing by the third.
// tool: claude-haiku
struct Inner {
    virtual void v0();
    virtual void v1();
    virtual int v2();
};
extern "C" int __cdecl sub_006F13C0(int x);
extern "C" int __cdecl sub_006F13A0(void* p);

struct Outer {
    int pad;
    Inner* in;
    unsigned int sub_006F5520();
};

unsigned int Outer::sub_006F5520() {
    int edi = sub_006F13C0(in->v2());
    int ebx = sub_006F13A0((char*)this + 8);
    int ecx = sub_006F13C0((int)((char*)this + 8));
    return (unsigned int)(ebx * edi) / (unsigned int)ecx;
}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_04 (0x006F5560, 53 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F5560
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F5560.cpp --va 0x006F5560 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@HalRadicalAdpcmDecodeStream@audio@@|vfunc_04@HalRadicalAdpcmDecodeStream@audio@' --size 53

// origin-tool: Claude Opus 5.5

// sub_006F5560 (PC 0x006F5560, 53 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
};

extern "C" int __cdecl sub_006F13E0(int, int);
extern "C" int __cdecl sub_006F1410(int, int);

class Class_006F5560 {
  public:
    int sub_006F5560();
    char m_pad00[0x4]; /* off 0x0 */
    void *m_Field04;   /* off 0x4 */
    int m_Field08;     /* off 0x8 */
};

int Class_006F5560::sub_006F5560() {
    int result;

    result = ((Object *)m_Field04)->vfunc_04();
    if (result == -1) {
        result |= result;
        return result;
    }
    result = sub_006F1410(((Object *)m_Field04)->vfunc_02(), result);
    result <<= 5;
    result = sub_006F13E0((int)&m_Field08, result);
    return result;
}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_07 (0x006F55A0, 82 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Computes a block's starting position and size and forwards them to the linked object.
// ============================================================================
// bin: pc
// va: 0x006F55A0
// what: Computes a block's starting position and size and forwards them to the linked object.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_006F55A0.cpp --va 0x006F55A0 --bin pc --match sub_006F55A0@Self
extern "C" unsigned __cdecl sub_006F1490(void*,int);
struct Obj {
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();
 virtual void v4();virtual void v5();virtual void v6();virtual void v7(int,int,unsigned);
};
struct Format {
 unsigned word;
 __forceinline unsigned size(int n) {unsigned r=sub_006F1490(this,n);return((word>>4)&31)*(r>>5)*20;}
};
struct Self {
 int pad;Obj*obj;Format fmt;int value,start;unsigned bytes;
 void sub_006F55A0(int,int,int);
};
void Self::sub_006F55A0(int a,int b,int c) {
 unsigned n=fmt.size(c);
 value=a;
 bytes=n;
 start=a-n+c;
 obj->v7(start,b,n);
}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_06 (0x006F5600, 89 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Derives a block length from packed settings and starts a transfer from the computed position.
// ============================================================================
// bin: pc
// va: 0x006F5600
// what: Derives a block length from packed settings and starts a transfer from the computed position.
// how: read
// tool: gpt-6.1-sol
extern "C" unsigned int __cdecl sub_006F1490(void* p, int n);

struct Obj2 {
  virtual void v0();
  virtual void v1();
  virtual void v3();
  virtual void v5();
  virtual void v2();
  virtual void v4();
  virtual void v6(int a, int b,unsigned c);
};

struct Self {
  char pad[4];
  Obj2* f4;
  unsigned int f8;
  int fc;
  int f10;
  int f14;
  int f18;
  int f1c;
  void sub_006F5600(int p1, int p2, int p3);
};

void Self::sub_006F5600(int p1, int p2, int p3) {
  unsigned int r = sub_006F1490(&f8, p3);
  unsigned int k = ((f8 >> 4) & 0x1f) * (r >> 5) * 20;
  fc = p1;
  int m = p1 - k;
  f14 = k;
  f10 = m + p3;
  f1c = 3;
  f4->v6(m + p3, p2,k);
}

// ============================================================================
// [VERIFIED] audio::HalRadicalAdpcmDecodeStream::vfunc_17 (0x006F5660, 44 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: audio::HalRadicalAdpcmDecodeStream's deleting destructor: destroys the object, frees its memory when asked (flag bit 0), and returns it.
// ============================================================================
// bin: pc
// va: 0x006F5660
// what: audio::HalRadicalAdpcmDecodeStream's deleting destructor: destroys the object, frees its memory when asked (flag bit 0), and returns it.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F5660.cpp --va 0x006F5660 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_17@HalRadicalAdpcmDecodeStream@audio@@|vfunc_17@HalRadicalAdpcmDecodeStream@audio@' --size 44

// Same machine code as audio::HalRadicalAdpcmDecodeStream::vfunc_13 (Proto 0x002AD500), which was matched first;
// its addresses and names were swapped for this function's.
// audio::HalRadicalAdpcmDecodeStream::vfunc_17 (Proto 0x006F5660, 44 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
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
};

extern "C" char DAT_00772D64[];
extern "C" char DAT_007F6DBC[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class HalRadicalAdpcmDecodeStream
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
    virtual HalRadicalAdpcmDecodeStream* vfunc_17(int a1);
    int m_Field04; // +0x04
};

HalRadicalAdpcmDecodeStream* HalRadicalAdpcmDecodeStream::vfunc_17(int a1)
{
    int value;

    value = m_Field04;
    *(int*)this = (int)DAT_00772D64;
    ((Object*)value)->vfunc_12();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F6DBC, (int)this);
    }
    return this;
}

}

