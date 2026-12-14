// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/StreamPlayerAllocator.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SoundAllocator::StreamPlayerAllocator::vfunc_02 (0x004A6860, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::BaseObject::vfunc_00 (0x00026BB0), which was matched first;
// its addresses and names were swapped for this function's.
// SoundAllocator::StreamPlayerAllocator::vfunc_02 (0x004A6860, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073B1D4[];
extern "C" void __cdecl sub_0043CE70(int);

namespace SoundAllocator {

class StreamPlayerAllocator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual StreamPlayerAllocator* vfunc_02(int a1);
};

StreamPlayerAllocator* StreamPlayerAllocator::vfunc_02(int a1)
{
    *(int*)this = (int)DAT_0073B1D4;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] SoundAllocator::StreamPlayerAllocator::vfunc_01 (0x004A6AF0, 164 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears the matching key from the table chosen by the object's type code, then decrements a counter and runs a release.
// ============================================================================
// bin: pc
// va: 0x004A6AF0
// what: Clears the matching key from the table chosen by the object's type code, then decrements a counter and runs a release.
// how: read
// tool: claude-haiku
extern "C" char* DAT_0081cda0;
extern "C" void __cdecl sub_006F21F0(int);

struct Ent {
  int x;
  int key;
};

struct Obj78 {
  char p0[0x24];
  int f24;
};

struct Obj {
  char p0[0x78];
  Obj78* f78;
};

struct Self {
  char p0[0x100];
  void sub_004A6AF0(Obj* a, int want);
};

void Self::sub_004A6AF0(Obj* a, int want) {
  int u = 0;
  Obj78* t = a->f78;
  if (t) {
    int v = t->f24;
    if (v) u = v;
  }
  Ent* base;
  unsigned int n;
  switch (u) {
    case 0x100: base = (Ent*)((char*)this + 4); n = 3; break;
    case 0x101: base = (Ent*)((char*)this + 0x1c); n = 5; break;
    case 0x102: base = (Ent*)((char*)this + 0x44); n = 1; break;
    case 0x103: base = (Ent*)((char*)this + 0x4c); n = 1; break;
    default: base = 0; n = 0; break;
  }
  for (unsigned int i = 0; i < n; i++) {
    if (base[i].key == want) {
      base[i].key = 0;
      break;
    }
  }
  *(int*)(DAT_0081cda0 + 0x58) += -1;
  sub_006F21F0(want);
}

// ============================================================================
// [VERIFIED] audio::StreamPlayerAllocator::vfunc_00 (0x006F09B0, 44 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F09B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F09B0.cpp --va 0x006F09B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@StreamPlayerAllocator@audio@@|vfunc_00@StreamPlayerAllocator@audio@' --size 44

// origin-what:
// origin-tool: the portal's starter code (no AI)

// audio::StreamPlayerAllocator::vfunc_00 (PC 0x006F09B0, 44 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_006F2080(int, int, int, int, int, int, int);

namespace audio {

class StreamPlayerAllocator {
  public:
    virtual int vfunc_00(int a1, int a2, int a3, int a4, int a5, int a6);
};

int StreamPlayerAllocator::vfunc_00(int a1, int a2, int a3, int a4, int a5, int a6) {
    int value;

    value = sub_006F2080(a4, 1, a3, a5, 0, 0, 1);
    *(int *)a6 = 0x20000;
    return value;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::StreamPlayerAllocator::vfunc_01 (0x006F09E0, 14 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::StreamPlayerAllocator::vfunc_01 (Proto 0x002963B0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::StreamPlayerAllocator::vfunc_01 (Proto 0x006F09E0, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006F21F0(int);

namespace audio {

class StreamPlayerAllocator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, int a2);
};

void StreamPlayerAllocator::vfunc_01(int a1, int a2)
{
    sub_006F21F0(a2);
}

}

