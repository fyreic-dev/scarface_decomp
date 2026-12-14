// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_FEObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<FEObject>::vfunc_01 (0x0043A020, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0043A020
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0043A020.cpp --va 0x0043A020 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VFEObject@@@@|vfunc_01@?$ConcreteClassRep@VFEObject@@@|vfunc_01@?$ConcreteClassRep@UFEObject@@@' --size 42

// Same machine code as ConcreteClassRep<VehicleAITask>::vfunc_01 (0x0014A150), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<FEObject>::vfunc_01 (0x0043A020, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0043A050(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class FEObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<FEObject>::vfunc_01() {
    int value;

    value = sub_0043CE20(40, m_Field28);
    if (value) {
        return ((Object *)value)->sub_0043A050(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<FEObject>::vfunc_02 (0x0043AB50, 89 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// ConcreteClassRep<FEObject>::vfunc_02 (0x0043AB50, 89 bytes)
// Names and types are guesses taken from the disassembly. Calls and globals use their real addresses.
//
// What the code shows:
//   1. sub_00492600 is called with two globals read from memory.
//   2. The address of DAT_0080F3E0 is stored into DAT_0080C2F8.
//   3. A 16-byte block is requested from sub_0043CE20; if that succeeds,
//      sub_0043AAC0 is run on it with the address of sub_00438D90.
//   4. The result (or 0) goes to sub_00491A30 with two data addresses
//      (DAT_0072FC64 is passed twice) and two constants 2.
// The purpose of the callees and globals cannot be read from this function,
// so they keep their address-based stand-in names.

// Stand-in type for the 16-byte block (kept as "Object", as in vfunc_01).
struct Object
{
    // Runs on the freshly obtained block with a code address; its return value
    // is used as the finished object, i.e. it behaves like a constructor.
    // Purpose unknown, so the address name stays.
    int sub_0043AAC0(int);
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_007BE114[];
extern "C" int DAT_0080C2F4;
extern "C" int DAT_0080C2F8;
extern "C" char DAT_0080F3E0[];
extern "C" int DAT_0080F400;
extern "C" char sub_00438D90[];   // only its address is taken (pushed at +2C)
// First parameter named "size": here it is 16 and the result is then initialised
// as an object; in vfunc_01 it is 40 for an object whose fields reach +36.
// The meaning of the second parameter is not visible (4 here, m_Field28 in vfunc_01).
extern "C" int __cdecl sub_0043CE20(int size, int);
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00491A30(int, int, int, int, int, int);

class FEObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x24];
    char m_Field28; // +0x28 (not used here; name kept from vfunc_01)
};

template <> void ConcreteClassRep<FEObject>::vfunc_02()
{
    // "block": the raw 16-byte result of sub_0043CE20, null-checked before use.
    Object* block;
    int creator;

    sub_00492600(DAT_0080F400, DAT_0080C2F4);
    DAT_0080C2F8 = (int)DAT_0080F3E0;

    // Allocate-then-initialise: skipped when the allocation returns null.
    block = (Object*)sub_0043CE20(16, 4);
    creator = block ? block->sub_0043AAC0((int)sub_00438D90) : 0;

    sub_00491A30((int)DAT_007BE114, (int)DAT_0072FC64, creator, (int)DAT_0072FC64, 2, 2);
}

