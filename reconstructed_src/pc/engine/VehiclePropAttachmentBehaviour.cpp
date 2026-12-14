// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehiclePropAttachmentBehaviour.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehiclePropAttachmentBehaviour::vfunc_00 (0x004DAA30, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehiclePropAttachmentBehaviour::vfunc_00 (0x004DAA30, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004DA1C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehiclePropAttachmentBehaviour
{
public:
    virtual VehiclePropAttachmentBehaviour* vfunc_00(int a1);
};

VehiclePropAttachmentBehaviour* VehiclePropAttachmentBehaviour::vfunc_00(int a1)
{
    sub_004DA1C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehiclePropAttachmentBehaviour::vfunc_02 (0x004DB660, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameMemorySegmentCollection::vfunc_01 (0x00026D90), which was matched first;
// its addresses and names were swapped for this function's.
// VehiclePropAttachmentBehaviour::vfunc_02 (0x004DB660, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004DB5D0();
};

class VehiclePropAttachmentBehaviour
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

void VehiclePropAttachmentBehaviour::vfunc_02()
{
    ((Object*)(int)this + 4)->sub_004DB5D0();
}

// ============================================================================
// [VERIFIED] VehiclePropAttachmentBehaviour::vfunc_03 (0x004DB670, 153 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes a handle and copies the larger of two source scalars into a clamped destination field when both linked objects are available.
// ============================================================================
// bin: pc
// va: 0x004DB670
// what: Refreshes a handle and copies the larger of two source scalars into a clamped destination field when both linked objects are available.
// tool: gpt-6.1-sol
// how: read

struct Data {float sub_004DA940();void sub_00473D40(float);};
struct Ref {int pad;Data*p;};
struct Node {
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
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29();
virtual void v30();
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual Ref* v39();
};
extern "C" Node* __cdecl sub_00443A00(int);
struct Handle {int value;void sub_004DB5D0();};
struct Class_004DB670 {
 int pad;Handle h;char pad8[8];int other;
 void sub_004DB670(int);
};
void Class_004DB670::sub_004DB670(int unused) {
 h.sub_004DB5D0();
 if(sub_00443A00(h.value)) {
  Node*n=sub_00443A00(other);
  if(n) {
   Ref*a=n->v39();
   Node*b=sub_00443A00(h.value);
   if(a&&a->p&&b&&b->v39()&&b->v39()->p) {
    Data*src=a->p;
    Ref*dst=b->v39();
    dst->p->sub_00473D40(src->sub_004DA940());
   }
  }
 }
}

