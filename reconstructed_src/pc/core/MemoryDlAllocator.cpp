// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/MemoryDlAllocator.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 10 of 11 functions matched (90.91%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_00 (0x006E0930, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E0930
// what: 
// tool: the portal's starter code (no AI)

// core::MemoryDlAllocator::vfunc_00 (PC 0x006E0930, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class MemoryDlAllocator
{
public:
    virtual void vfunc_00();
    char m_pad04[0x38];
    int m_Field3C; // +0x3C
};

void MemoryDlAllocator::vfunc_00()
{
    m_Field3C += 1;
}

}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_11 (0x006E0940, 159 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a buffer and its data while preserving the data pointer, optionally initializes processing state and flags, and resets three counters.
// ============================================================================
// bin: pc
// va: 0x006E0940
// what: Clears a buffer and its data while preserving the data pointer, optionally initializes processing state and flags, and resets three counters.
// tool: floor-recovery
// how: read

extern "C" void* __cdecl memset(void*, int, unsigned int);
extern "C" void __cdecl sub_006E0680(void*);
extern "C" {static int DAT_0085cd3c;}
extern "C" {static int DAT_0085cd40;}
extern "C" {static int DAT_0085cd44;}
extern "C" {static int DAT_0085cd48;}
extern "C" {static int DAT_0085cd4c;}
extern "C" {static int DAT_0085cd50;}
extern "C" {static int DAT_0085cd54;}

struct Buf {
  int w0;
  int data;
  char rest[0x450 - 8];
};

struct Self {
  char p0[0xc];
  int f0c;
  int f10;
  int f14;
  int f18;
  int f1c;
  int f20;
  Buf* p24;
  int f28;
  int f2c;
  int f30;
  int f34;
  char p38[0x44 - 0x38];
  unsigned char b44;
  void sub_006E0940();
};

void Self::sub_006E0940() {
  f1c = f0c;
  int d = p24->data;
  memset(p24, 0, 0x450);
  p24->data = d;
  memset((void*)p24->data, 0, f20 * 4);
  if (b44 != 0) {
    int v10=f10,v14=f14;
    Buf* b=p24;
    DAT_0085cd40=v10;
    int v34=f34;
    DAT_0085cd48=v14;
    int v20=f20;
    DAT_0085cd4c=(int)&f1c;
    int v18=f18;
    DAT_0085cd3c=(int)b;
    DAT_0085cd44=v18;
    DAT_0085cd50=v34;
    DAT_0085cd54=v20;
    sub_006E0680(b);
    b->w0 = (b->w0 & 2) | 9;
  }
  f28 = 0;
  f2c = 0;
  f30 = 0;
}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_06 (0x006E09E0, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryDlAllocator::vfunc_06 (Proto 0x0024C610), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006E09E0
// what: Returns true when the given address lies inside the memory allocator's range or is null.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" bool __fastcall sub_006E09E0(char* value, int unused, int value2)
{
    if (!((unsigned int)value2 < (unsigned int)*(int*)((char*)(int)value + 0x10) || (unsigned int)value2 >= (unsigned int)*(int*)((char*)(int)value + 0x14)) || value2 == 0) {
        return (bool)true;
    }
    return (bool)false;
}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_10 (0x006E0A00, 86 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Fills in up to four output values from this object's counters and always returns true.
// ============================================================================
// bin: pc
// va: 0x006E0A00
// what: Fills in up to four output values from this object's counters and always returns true.
// tool: claude-haiku
extern "C" int DAT_0085cd50;

struct Obj {
  char pad[0x18];
  int f18;
  int f1c_unused;
  int f20_unused;
  int f24_unused;
  int f28;
  int f2c;
  int f30;
  bool sub_006E0A00(int* a1, int* a2, int* a3, int* a4);
};

bool Obj::sub_006E0A00(int* a1, int* a2, int* a3, int* a4) {
  int g = DAT_0085cd50;
  if (a1) {
    int e = f18 - f2c;
    *a1 = e;
    if ((unsigned int)f28 > 0) {
      *a1 = e - g + 8;
    }
  }
  if (a2) {
    *a2 = 0;
  }
  if (a3) {
    *a3 = f28;
  }
  if (a4) {
    *a4 = f30 + g - 8;
  }
  return true;
}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_03 (0x006E0A60, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::MemoryDlAllocator::vfunc_03 (0x006E0A60, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006E0A90(void);

namespace core {

class MemoryDlAllocator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual MemoryDlAllocator* vfunc_03(int a1);
};

MemoryDlAllocator* MemoryDlAllocator::vfunc_03(int a1)
{
    sub_006E0A90();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_00 (0x006E0AC0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::MemoryDlAllocator::vfunc_00 (0x006E0AC0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006E0A60. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006E0A60(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006E0A60(); };

class MemoryDlAllocator : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    MemoryDlAllocator();
    virtual void sub_006E0A60();          // the real function; the thunk jumps here
};

MemoryDlAllocator::MemoryDlAllocator() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_04 (0x006E0C80, 133 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E0C80
// what: Hands out a block of memory from this heap, counting it and the bytes in use (and the most ever
// what: in use); when tracking is on, 0x006E0D10 is told about the new block.
// tool: Claude Opus 5.5
// Written from SPEC-023 (docs/cleanroom) and the game's own code.

// The heap state the allocate and free functions work on (set by "make current").
static void* DAT_0085CD3C;              // the state block
static unsigned int DAT_0085CD40;       // start of the heap's memory
static unsigned int DAT_0085CD44;       // its size
static unsigned int DAT_0085CD48;       // its end
static unsigned int* DAT_0085CD4C;      // where its break word is
static unsigned int DAT_0085CD50;
static unsigned int DAT_0085CD54;

extern "C" void* __cdecl sub_006E1430(unsigned int alignment, unsigned int size);   // aligned allocate
extern "C" void* __cdecl sub_006E0D40(unsigned int size);                           // allocate
extern "C" void* __cdecl sub_006E0D10(void* block);

namespace core {
class MemoryDlAllocator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04(unsigned int size);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_07(unsigned int size, unsigned int alignment);
    void MakeCurrent()
    {
        DAT_0085CD3C = m_State;
        DAT_0085CD40 = m_Start;
        DAT_0085CD48 = m_End;
        DAT_0085CD4C = &m_Break;
        DAT_0085CD44 = m_Size;
        DAT_0085CD50 = m_Field34;
        DAT_0085CD54 = m_Field20;
    }
    static unsigned int ChunkSize(void* block) { return ((unsigned int*)block)[-1] & ~3u; }
    char m_Pad04[0xC];
    unsigned int m_Start;       // +0x10
    unsigned int m_End;         // +0x14
    unsigned int m_Size;        // +0x18
    unsigned int m_Break;       // +0x1C
    unsigned int m_Field20;     // +0x20
    void* m_State;              // +0x24
    unsigned int m_Count;       // +0x28: live allocations
    unsigned int m_InUse;       // +0x2C: bytes in use
    unsigned int m_MostInUse;   // +0x30
    unsigned int m_Field34;     // +0x34
    char m_Pad38[0xD];
    bool m_NoTrack;             // +0x45
};
}

void* core::MemoryDlAllocator::vfunc_04(unsigned int size)
{
    MakeCurrent();
    void* block = sub_006E0D40(size);
    if (block != 0) {
        m_InUse += ChunkSize(block);
        m_MostInUse = (m_InUse > m_MostInUse) ? m_InUse : m_MostInUse;
        m_Count++;
        if (!m_NoTrack) {
            sub_006E0D10(block);
        }
    }
    return block;
}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_07 (0x006E13B0, 117 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E13B0
// what: Hands out a block of memory aligned as asked from this heap, counting it and the bytes in use
// what: (and the most ever in use).
// tool: Claude Opus 5.5
// Written from SPEC-023 (docs/cleanroom) and the game's own code.

// The heap state the allocate and free functions work on (set by "make current").
static void* DAT_0085CD3C;              // the state block
static unsigned int DAT_0085CD40;       // start of the heap's memory
static unsigned int DAT_0085CD44;       // its size
static unsigned int DAT_0085CD48;       // its end
static unsigned int* DAT_0085CD4C;      // where its break word is
static unsigned int DAT_0085CD50;
static unsigned int DAT_0085CD54;

extern "C" void* __cdecl sub_006E1430(unsigned int alignment, unsigned int size);   // aligned allocate
extern "C" void* __cdecl sub_006E0D40(unsigned int size);                           // allocate
extern "C" void* __cdecl sub_006E0D10(void* block);

namespace core {
class MemoryDlAllocator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04(unsigned int size);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_07(unsigned int size, unsigned int alignment);
    void MakeCurrent()
    {
        DAT_0085CD3C = m_State;
        DAT_0085CD40 = m_Start;
        DAT_0085CD48 = m_End;
        DAT_0085CD4C = &m_Break;
        DAT_0085CD44 = m_Size;
        DAT_0085CD50 = m_Field34;
        DAT_0085CD54 = m_Field20;
    }
    static unsigned int ChunkSize(void* block) { return ((unsigned int*)block)[-1] & ~3u; }
    char m_Pad04[0xC];
    unsigned int m_Start;       // +0x10
    unsigned int m_End;         // +0x14
    unsigned int m_Size;        // +0x18
    unsigned int m_Break;       // +0x1C
    unsigned int m_Field20;     // +0x20
    void* m_State;              // +0x24
    unsigned int m_Count;       // +0x28: live allocations
    unsigned int m_InUse;       // +0x2C: bytes in use
    unsigned int m_MostInUse;   // +0x30
    unsigned int m_Field34;     // +0x34
    char m_Pad38[0xD];
    bool m_NoTrack;             // +0x45
};
}

void* core::MemoryDlAllocator::vfunc_07(unsigned int size, unsigned int alignment)
{
    MakeCurrent();
    void* block = sub_006E1430(alignment, size);
    if (block != 0) {
        m_InUse += ChunkSize(block);
        m_MostInUse = (m_InUse > m_MostInUse) ? m_InUse : m_MostInUse;
        m_Count++;
    }
    return block;
}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_02 (0x006E1CF0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// core::MemoryDlAllocator::vfunc_02 (PC 0x006E1CF0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class MemoryDlAllocator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    char m_pad04[0x38];
    int m_Field3C; // +0x3C
};

int MemoryDlAllocator::vfunc_02()
{
    return m_Field3C;
}

}

// ============================================================================
// [VERIFIED] core::MemoryDlAllocator::vfunc_01 (0x006E1DB0, 79 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Probably advances a timed step: when a counter reaches 1, calls a method and frees a memory block if a flag is set.
// ============================================================================
// bin: pc
// va: 0x006E1DB0
// what: Probably advances a timed step: when a counter reaches 1, calls a method and frees a memory block if a flag is set.
// tool: claude-haiku
extern "C" int __cdecl sub_006DEBB0(int a, int b);
extern "C" void __cdecl sub_006DC430(int a, int b);

struct X {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3(int a);
  char pad0[0x10 - 4];
  int f10;
  char pad1[0x38 - 0x14];
  unsigned char f38;
  unsigned char f39;
  char pad2[0x3c - 0x3a];
  int f3c;
  int f40;
  void sub_006E1DB0();
};

void X::sub_006E1DB0() {
  if (f3c == 1) {
    unsigned char b = f38;
    int s = f10;
    int d = f40;
    if (f39 == 0) {
      v3(1);
    } else {
      v3(0);
    }
    if (b == 1) {
      int r = sub_006DEBB0(0x48, 4);
      sub_006DC430(d, s - r);
    }
  } else {
    f3c = f3c - 1;
  }
}

