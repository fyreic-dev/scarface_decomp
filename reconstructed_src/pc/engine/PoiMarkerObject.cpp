// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PoiMarkerObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PoiMarkerObject::vfunc_09 (0x005E7420, 263 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Deletes itself if a required handle expires, otherwise updates linked visibility and applies an offset position and translation matrix.
// ============================================================================
// bin: pc
// va: 0x005E7420
// what: Deletes itself if a required handle expires, otherwise updates linked visibility and applies an offset position and translation matrix.
// tool: gpt-6.1-sol
// how: read

extern "C" void __fastcall sub_00444DE0(void*);
struct Vec { float x,y,z; };
namespace math { struct Matrix { float f[16]; void sub_006608C0(); void sub_00660C90(const Vec&); }; }

struct Unk_005E7420 {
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
virtual void v17(int);
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29(const Vec&);
virtual void v30();
virtual void v31();
virtual void v32(const math::Matrix&);
    char pad_04[0xa8];   /* off 0x4 */
    int unkac;           /* off 0xac */
    int unkb0;           /* off 0xb0 */
    int unkb4;           /* off 0xb4 */
    float unkb8;         /* off 0xb8 */
    float unkbc;         /* off 0xbc */
    float unkc0;         /* off 0xc0 */
};

extern "C" Unk_005E7420* sub_00443A00(int);
extern "C" char* DAT_0080ECF4;

struct Unk_0080ECF4 {
    char pad_00[0x270]; /* off 0x0 */
    int unk270;         /* off 0x270 */
};

struct Helper { void sub_005E7100(Vec*); };

extern "C" void __fastcall sub_005E7420(Unk_005E7420* self, void*, int unused) {
 if (self->unkb0 && !sub_00443A00(self->unkb4)) { sub_00444DE0(self); return; }
 if (sub_00443A00(self->unkac)) {
  if (((Unk_0080ECF4*)DAT_0080ECF4)->unk270) sub_00443A00(self->unkac)->v17(0);
  else sub_00443A00(self->unkac)->v17(1);
 }
 Vec v; math::Matrix m;
 ((Helper*)self)->sub_005E7100(&v);
 m.sub_006608C0();
 v.x += self->unkb8; v.y += self->unkbc; v.z += self->unkc0;
 m.sub_00660C90(v);
 if (sub_00443A00(self->unkac)) sub_00443A00(self->unkac)->v32(m);
 self->v29(v);
}

// ============================================================================
// [VERIFIED] PoiMarkerObject::vfunc_00 (0x005E7900, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PoiMarkerObject::vfunc_00 (0x005E7900, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082ACF4[];

class PoiMarkerObject
{
public:
    virtual void* vfunc_00();
};

void* PoiMarkerObject::vfunc_00()
{
    return DAT_0082ACF4;
}

// ============================================================================
// [VERIFIED] PoiMarkerObject::vfunc_01 (0x005E7B60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PoiMarkerObject::vfunc_01 (0x005E7B60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E7860(void);
extern "C" void __cdecl sub_0043CE70(int);

class PoiMarkerObject
{
public:
    virtual void vfunc_00();
    virtual PoiMarkerObject* vfunc_01(int a1);
};

PoiMarkerObject* PoiMarkerObject::vfunc_01(int a1)
{
    sub_005E7860();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

