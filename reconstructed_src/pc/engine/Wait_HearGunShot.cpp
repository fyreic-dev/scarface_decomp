// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Wait_HearGunShot.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_HearGunShot::vfunc_00 (0x005472F0, 183 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005472F0
// what: Sets the wait up: on heap 10 it makes the stimulus filter (0x10 bytes) and a listener of kind
// what: 2 for it, keeps both, and starts the listener with the second argument.
// how: the verified source of its Xbox twin (0x00138540); on the PC the heap switch and the two `new`s give the function an exception frame
// tool: Claude Fable 5.2

// AICommandWaits::Wait_HearGunShot::vfunc_00 (PC 0x005472F0, 183 bytes)
class Class_0043C730
{
public:
    Class_0043C730(int a1) { sub_0043C710(a1); }
    void sub_0043C710(int);
    ~Class_0043C730();
    int m_Field00;
};

class Class_00529360
{
public:
    Class_00529360();
    char m_pad00[0x10];
};

class Class_00529130
{
public:
    Class_00529130(int kind, Class_00529360* filter);
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
    char m_pad04[0xC];
};

namespace AICommandWaits {

class Wait_HearGunShot
{
public:
    void vfunc_00(int a1, int a2);
    char m_pad00[0xC];
    Class_00529360* m_Field0C;   // +0x0C
    Class_00529130* m_Field10; // +0x10
};

void Wait_HearGunShot::vfunc_00(int a1, int a2)
{
    Class_0043C730 heap(10);
    m_Field0C = new Class_00529360();
    m_Field10 = new Class_00529130(2, m_Field0C);
    m_Field10->vfunc_01(a2);
}

}

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_HearGunShot::vfunc_01 (0x005473B0, 23 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005473B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005473B0.cpp --va 0x005473B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Wait_HearGunShot@AICommandWaits@@|vfunc_01@Wait_HearGunShot@AICommandWaits@' --size 23

// unit: same source as xb 0x001385B0 (AICommandWaits::Wait_HearGunShot::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// AICommandWaits::Wait_HearGunShot::vfunc_01 (0x005473B0, 24 bytes)

namespace AICommandWaits {

struct Unk_005473B0 {
    char pad_00[0xC]; /* off 0x0 */
    bool unkC;        /* off 0xC */
};

class Wait_HearGunShot {
  public:
    virtual void vfunc_00();
    virtual bool vfunc_01(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

bool Wait_HearGunShot::vfunc_01(int a1, int a2) {
    Unk_005473B0 *ptr;

    ptr = (Unk_005473B0 *)m_Field0C;
    if (ptr->unkC) {
        ptr->unkC = false;
        return true;
    }
    return false;
}

} // namespace AICommandWaits

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_HearGunShot::vfunc_03 (0x00547A50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandWaits::Wait_HearGunShot::vfunc_03 (0x00547A50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00547270(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace AICommandWaits {

class Wait_HearGunShot
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Wait_HearGunShot* vfunc_03(int a1);
};

Wait_HearGunShot* Wait_HearGunShot::vfunc_03(int a1)
{
    sub_00547270();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

