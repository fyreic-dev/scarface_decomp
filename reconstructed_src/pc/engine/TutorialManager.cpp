// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TutorialManager.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TutorialManager::vfunc_02 (0x004F73D0, 540 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a timed record sequence after readiness checks, dispatches callbacks by record key, and resets on completion or a status check.
// ============================================================================
// bin: pc
// va: 0x004F73D0
// what: Advances a timed record sequence after readiness checks, dispatches callbacks by record key, and resets on completion or a status check.
// tool: gpt-6.3-astra
// how: read

struct Arg { int pad0[3]; float f; };
struct Rec { int a; int key; int c; };
struct Entry { int key; void (__cdecl* fn)(Rec*); };
struct W { char pad[0x58]; unsigned char flags; bool sub_005A5230(); bool sub_005A5190(); };
struct Q { bool sub_004F1C80(int); };
struct P { char pad0[0x44]; int a44; int a48; char pad4c[0x129]; unsigned char b175; unsigned char b176; unsigned char b177; };
struct Self { int pad0[2]; int v8; Rec* cur; int state; char pad14[16]; int v24; float f28; unsigned char flag;
  void sub_004F73D0(Arg* a1, int a2, int a3);
  void sub_004F7320();
  bool sub_00485040();
};

extern "C" void sub_005E1BB0(...);
extern "C" void* __stdcall sub_00484EA0(int);
extern "C" void __cdecl sub_0042CAF0(int);
extern "C" bool __cdecl sub_005AC0D0(void);
extern "C" float DAT_0072f994;
extern "C" P* DAT_0080ac04;
extern "C" W* DAT_00827508;
extern "C" char DAT_00822bfc;
extern "C" void* DAT_00822c18;
extern "C" Rec* DAT_00823500;
extern "C" int DAT_00823504;
extern "C" Entry DAT_00823620[7];
extern "C" int DAT_007c8694;

void Self::sub_004F73D0(Arg* a1, int a2, int a3) {
  sub_005E1BB0(2);
  if (flag != 0) return;
  if (((Self*)sub_00484EA0(0))->sub_00485040()) return;
  if (f28 > DAT_0072f994) {
    f28 = f28 - a1->f;
    if (f28 <= DAT_0072f994) {
      sub_0042CAF0(v24);
      DAT_007c8694 = v24;
    }
  }
  if (state != 0) {
    if (DAT_00827508->sub_005A5230()) sub_004F7320();
  }
  switch (state) {
  case 1:
    if (DAT_0080ac04->a44 == 0x40 && DAT_0080ac04->a48 == 0x40 && !DAT_0080ac04->b177 && !DAT_0080ac04->b175
        && (DAT_00827508->flags & 1) && !sub_005AC0D0() && !DAT_00827508->sub_005A5190()
        && !DAT_00822bfc && ((Q*)DAT_00822c18)->sub_004F1C80(0)) {
      sub_0042CAF0(0);
      state = 2;
      sub_005E1BB0();
      return;
    }
    break;
  case 2: {
    Rec* end = DAT_00823500 + DAT_00823504;
    if (cur >= end) {
      state = 7;
      sub_005E1BB0();
      return;
    }
    v8 = cur->a;
    state = 3;
    sub_005E1BB0();
    return;
  }
  case 3: {
    float v = *(float*)&v8 - a1->f;
    *(float*)&v8 = v;
    if (!(v <= DAT_0072f994)) break;
    state = 4;
    sub_005E1BB0();
    return;
  }
  /* @region R01A7 */
  case 4: {
    Rec* c = cur;
    state = 2;
    for (int i = 0; i < 7; i++) {
      if (c->key == DAT_00823620[i].key) {
        DAT_00823620[i].fn(c);
        break;
      }
    }
    cur = cur + 1;
    sub_005E1BB0();
    return;
  }
  /* @endregion */
  case 7:
    sub_004F7320();
    break;
  case 5:
  case 6:
  default:
    break;
  }
  sub_005E1BB0();
}

// ============================================================================
// [VERIFIED] TutorialManager::vfunc_00 (0x004F7800, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TutorialManager::vfunc_00 (0x004F7800, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F7220(void);
extern "C" void __cdecl sub_0043CE70(int);

class TutorialManager
{
public:
    virtual TutorialManager* vfunc_00(int a1);
};

TutorialManager* TutorialManager::vfunc_00(int a1)
{
    sub_004F7220();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TutorialManager::vfunc_00 (0x004F7910, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles a specific event once in state six and marks it processed.
// ============================================================================
// bin: pc
// va: 0x004F7910
// what: Handles a specific event once in state six and marks it processed.
// how: read
// tool: claude-haiku
extern "C" void __cdecl sub_0042CAF0(int v);

class Class_004F7910 {
  public:
    void sub_004F7910(int arg0, int *arg1);
    char m_pad00[0x0c];      /* off 0x0 */
    volatile int m_Field0C;  /* off 0xC */
    char m_pad10[0x18];      /* off 0x10 */
    unsigned char m_Field28; /* off 0x28 */
};

void Class_004F7910::sub_004F7910(int arg0, int *arg1) {
    if (arg0 != 0xe2)
        return;
    if (arg1[2] != 1)
        return;
    int value = m_Field0C;
    if (value != 0) {
        if (value != 6)
            return;
    }
    if (m_Field28 == 1)
        return;
    if (m_Field0C == 0)
        return;
    m_Field28 = 1;
    sub_0042CAF0(-1);
}

