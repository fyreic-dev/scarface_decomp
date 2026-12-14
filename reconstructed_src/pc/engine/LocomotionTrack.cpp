// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LocomotionTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LocomotionTrack::vfunc_08 (0x0041E930, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041E930
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041E930.cpp --va 0x0041E930 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@LocomotionTrack@@|vfunc_08@LocomotionTrack@' --size 25

// unit: byte twin of xb 0x000E9950 (LocomotionTrack::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as LocomotionTrack::vfunc_08 (Proto 0x000D72C0), which was matched first;
// its addresses and names were swapped for this function's.
// LocomotionTrack::vfunc_08 (Proto 0x000E9950, 25 bytes)

extern "C" int DAT_007BB414[];

class LocomotionTrack {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
};

int LocomotionTrack::vfunc_08(int arg0) {
    int result = 0;

    if (arg0 >= 0 && (unsigned int)arg0 < 4) {
        result = DAT_007BB414[arg0];
    }
    return result;
}

// ============================================================================
// [VERIFIED] LocomotionTrack::vfunc_20 (0x0041E950, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LocomotionTrack::vfunc_20 (Proto 0x000D72E0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0041E950
// what: Gets the given character's linked controller and passes it this track and the character, returning the controller.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_0040b070 { int sub_0040B070(); };
struct C_00419660 { void sub_00419660(unsigned int, unsigned int); };

extern "C" int __fastcall sub_0041E950(char* value, int unused, int obj)
{
    int ptr;
    int ptr2;
    int result = 0;
    if (obj != 0) {
        ptr = *(int*)((char*)obj + 0x10);
        if (ptr != 0) {
            ptr2 = (int)((C_0040b070*)ptr)->sub_0040B070();
            if (ptr2 != 0) {
                ((C_00419660*)ptr2)->sub_00419660((unsigned int)(int)value, (unsigned int)obj);
            }
            result = ptr2;
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] LocomotionTrack::vfunc_03 (0x0041EA60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LocomotionTrack::vfunc_03 (0x0041EA60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041E920(void);
extern "C" void __cdecl sub_006E9810(int);

class LocomotionTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual LocomotionTrack* vfunc_03(int a1);
};

LocomotionTrack* LocomotionTrack::vfunc_03(int a1)
{
    sub_0041E920();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

