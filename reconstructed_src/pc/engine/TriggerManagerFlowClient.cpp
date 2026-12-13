// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TriggerManagerFlowClient.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TriggerManager::TriggerManagerFlowClient::vfunc_02 (0x004BE2A0, 363 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Visits entries in four containers while allowing the current iterator to change.
// ============================================================================
// bin: pc
// va: 0x004BE2A0
// what: Visits entries in four containers while allowing the current iterator to change.
// how: read
// tool: claude-haiku
extern "C" {
struct Obj { int pad[4]; void* f10; };
struct Ctr { Obj** begin; Obj** end; };
struct Vec3 { float x, y, z; };

extern Ctr* DAT_0081d874[4];
extern Ctr* DAT_007c6cf0;
extern Obj** DAT_007c6cf4;
extern Obj** DAT_007c6cf8;
extern unsigned char DAT_007c6cfc;
extern unsigned char DAT_007c6cec;
extern void* DAT_00827508;
extern float DAT_0073ca60;

void sub_005E1BB0(...);
bool __fastcall sub_005A5190(void*);
void __fastcall sub_004BE570(void*);
void __fastcall sub_004BE5C0(void*);
void __fastcall sub_004BE600(void*);
Vec3* sub_004B4D00();
void sub_004BDC90(Vec3*);

void __stdcall sub_004BE2A0(int, int, int) {
  sub_005E1BB0(9);
  if (sub_005A5190(DAT_00827508)) return;
  DAT_007c6cec = 1;
  for (int i = 0; i < 4; ++i) {
    Ctr* c = DAT_0081d874[i];
    DAT_007c6cf0 = c;
    if (c) {
      DAT_007c6cf8 = c->end;
      DAT_007c6cf4 = c->begin;
      if (DAT_007c6cf4 != DAT_007c6cf8) {
        do {
          DAT_007c6cfc = 1;
          sub_004BE570((*DAT_007c6cf4)->f10);
          if (DAT_007c6cfc) DAT_007c6cf4++;
        } while (DAT_007c6cf4 != DAT_007c6cf8);
      }
    }
  }
  for (int i = 0; i < 4; ++i) {
    Ctr* c = DAT_0081d874[i];
    DAT_007c6cf0 = c;
    if (c) {
      DAT_007c6cf8 = c->end;
      DAT_007c6cf4 = c->begin;
      if (DAT_007c6cf4 != DAT_007c6cf8) {
        do {
          DAT_007c6cfc = 1;
          sub_004BE5C0((*DAT_007c6cf4)->f10);
          if (DAT_007c6cfc) DAT_007c6cf4++;
        } while (DAT_007c6cf4 != DAT_007c6cf8);
      }
      DAT_007c6cf8 = c->end;
      DAT_007c6cf4 = c->begin;
      if (DAT_007c6cf4 != DAT_007c6cf8) {
        do {
          sub_004BE600((*DAT_007c6cf4)->f10);
          DAT_007c6cf4++;
        } while (DAT_007c6cf4 != DAT_007c6cf8);
      }
    }
  }
  DAT_007c6cec = 0;
  Vec3 v = *sub_004B4D00();
  if (!(v.y < DAT_0073ca60)) sub_004BDC90(&v);
  sub_005E1BB0();
}
}

// ============================================================================
// [VERIFIED] TriggerManager::TriggerManagerFlowClient::vfunc_00 (0x004BE510, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// TriggerManager::TriggerManagerFlowClient::vfunc_00 (0x004BE510, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004BE440(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace TriggerManager {

class TriggerManagerFlowClient
{
public:
    virtual TriggerManagerFlowClient* vfunc_00(int a1);
};

TriggerManagerFlowClient* TriggerManagerFlowClient::vfunc_00(int a1)
{
    sub_004BE440();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

