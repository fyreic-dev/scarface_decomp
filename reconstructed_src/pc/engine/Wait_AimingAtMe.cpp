// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Wait_AimingAtMe.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_AimingAtMe::vfunc_00 (0x00546EE0, 183 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00546EE0
// what: Sets the wait up: on heap 10 it makes the stimulus filter (0x5C bytes) and a listener of kind
// what: 8 for it, keeps both, and starts the listener with the second argument.
// how: the verified source of its Xbox twin (0x00138190); on the PC the heap switch and the two `new`s give the function an exception frame
// tool: Claude Fable 5.2

// AICommandWaits::Wait_AimingAtMe::vfunc_00 (PC 0x00546EE0, 183 bytes)
class Class_0043C730
{
public:
    Class_0043C730(int a1) { sub_0043C710(a1); }
    void sub_0043C710(int);
    ~Class_0043C730();
    int m_Field00;
};

class Class_00529250
{
public:
    Class_00529250();
    char m_pad00[0x5C];
};

class Class_00529130
{
public:
    Class_00529130(int kind, Class_00529250* filter);
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
    char m_pad04[0xC];
};

namespace AICommandWaits {

class Wait_AimingAtMe
{
public:
    void vfunc_00(int a1, int a2);
    char m_pad00[0xC];
    Class_00529250* m_Field0C;   // +0x0C
    Class_00529130* m_Field10; // +0x10
};

void Wait_AimingAtMe::vfunc_00(int a1, int a2)
{
    Class_0043C730 heap(10);
    m_Field0C = new Class_00529250();
    m_Field10 = new Class_00529130(8, m_Field0C);
    m_Field10->vfunc_01(a2);
}

}

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_AimingAtMe::vfunc_01 (0x00546FA0, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true and marks the target active when the check passes and the stored value matches or is unset.
// ============================================================================
// bin: pc
// va: 0x00546FA0
// what: Returns true and marks the target active when the check passes and the stored value matches or is unset.
// how: read
// tool: claude-haiku
extern "C" bool __fastcall sub_0050C1E0(int *arg0);
extern "C" int __fastcall sub_0050C1F0(int *arg0);

struct Unk_00546FA0_2 {
    char pad_00[0x8];  /* off 0x0 */
    int unk08;         /* off 0x8 */
    char pad_0C[0x4C]; /* off 0xC */
    int unk58;         /* off 0x58 */
};

class Class_00546FA0 {
  public:
    bool sub_00546FA0(int arg0, int arg1);

    char pad_00[0xC];      /* off 0x0 */
    Unk_00546FA0_2 *unk0C; /* off 0xC */
    char pad_10[0x4];      /* off 0x10 */
    int unk14;             /* off 0x14 */
};

bool Class_00546FA0::sub_00546FA0(int arg0, int arg1) {
    Unk_00546FA0_2 *ptr = unk0C;
    if (!sub_0050C1E0(&ptr->unk08)) {
        if (unk14 == -1 || sub_0050C1F0(&unk0C->unk08) == unk14) {
            unk0C->unk58 = 1;
            return true;
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_AimingAtMe::vfunc_02 (0x00547700, 123 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00547700
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00547700.cpp --va 0x00547700 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@Wait_AimingAtMe@AICommandWaits@@|vfunc_02@Wait_AimingAtMe@AICommandWaits@' --size 123

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// AICommandWaits::Wait_AimingAtMe::vfunc_02 (PC 0x00547700, 123 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Object {
    virtual void vfunc_00(int);
};

class Class_0043C820 {
  public:
    Class_0043C820(int a1) {
        sub_0043C800(a1);
    }
    void sub_0043C800(int);
    ~Class_0043C820();
    char m_pad00[0x4];
};

namespace AICommandWaits {

class Wait_AimingAtMe {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

void Wait_AimingAtMe::vfunc_02(int a1, int a2) {
    int ptr, ptr2;

    Class_0043C820 scope(10);
    ptr = m_Field10;
    if (m_Field10) {
        ((Object *)ptr)->vfunc_00(1);
    }
    ptr2 = m_Field0C;
    m_Field10 = 0;
    if (m_Field0C) {
        ((Object *)(ptr2 + 4))->vfunc_00(1);
    }
    m_Field0C = 0;
}

} // namespace AICommandWaits

