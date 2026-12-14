// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SkyObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SkyObject::vfunc_00 (0x005EE320, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// SkyObject::vfunc_00 (0x005EE320, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B3E0[];

class SkyObject
{
public:
    virtual void* vfunc_00();
};

void* SkyObject::vfunc_00()
{
    return DAT_0082B3E0;
}

// ============================================================================
// [VERIFIED] SkyObject::vfunc_04 (0x005EE340, 169 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves named configuration, releases an owned handle when flagged, and creates a missing resource from the configured name and key.
// ============================================================================
// bin: pc
// va: 0x005EE340
// what: Resolves named configuration, releases an owned handle when flagged, and creates a missing resource from the configured name and key.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007DA9BC[];
extern "C" int __cdecl sub_0042BF10(int a);

extern "C" int __cdecl sub_00444540(int a, int b);
extern "C" void __cdecl sub_00462340(int a);
extern "C" int __cdecl sub_004667C0(int a, int b, int c);
extern "C" int __cdecl sub_007027CC(int a, int b, int c, int d, int e);

class Class_005EE340 {
public:
  void sub_004430D0(bool);
  void sub_005EE340(bool a1);
  char m_pad00[0xA5];
  unsigned char m_FieldA5;
  char m_padA6[2];
  int m_FieldA8;
  char m_padAC[4];
  int m_FieldB0;
};

void Class_005EE340::sub_005EE340(bool a1) {
  sub_004430D0(a1);
  int r = 0;
  if (m_FieldB0) {
    r = sub_007027CC(sub_00444540(m_FieldB0, 0), 0, (int)DAT_007B8C70, (int)DAT_007DA9BC, 0);
  }
  char* ebx = 0;
  int ebp = 0;
  if (r) {
    ebx = (char*)*(int*)(r + 0x28);
    ebp = sub_0042BF10(*(int*)(r + 0x24));
  }
  if (m_FieldA8) {
    if (m_FieldA5 & 1) {
      sub_00462340((int)&m_FieldA8);
      m_FieldA8 = 0;
    }
  }
  if (ebx) {
    if (*ebx && ebp && m_FieldA8 == 0) {
      int t = sub_004667C0((int)ebx, ebp, 0);
      m_FieldA5 |= 2;
      m_FieldA8 = t;
    }
  }
}

// ============================================================================
// [VERIFIED] SkyObject::vfunc_01 (0x005EE3F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SkyObject::vfunc_01 (0x005EE3F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005EE330(void);
extern "C" void __cdecl sub_0043CE70(int);

class SkyObject
{
public:
    virtual void vfunc_00();
    virtual SkyObject* vfunc_01(int a1);
};

SkyObject* SkyObject::vfunc_01(int a1)
{
    sub_005EE330();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

