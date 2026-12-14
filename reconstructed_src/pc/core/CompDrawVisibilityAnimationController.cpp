// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/CompDrawVisibilityAnimationController.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::CompDrawVisibilityAnimationController::vfunc_28 (0x006A18B0, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the record has entries and its tag matches a fixed code.
// ============================================================================
// bin: pc
// va: 0x006A18B0
// what: Returns true when the record has entries and its tag matches a fixed code.
// tool: x86-msvc71-r001 (fine-tuned local model)
struct Unk_006A18B0 {
    char pad_00[0x18]; /* off 0x0 */
    int unk18;         /* off 0x18 */
    char pad_1C[0x08]; /* off 0x1C */
    int unk24;         /* off 0x24 */
};

bool __stdcall sub_006A18B0(Unk_006A18B0 *arg0) {
    if (arg0 != 0 && arg0->unk24 > 0) {
        return arg0->unk18 == 0x53495650;
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::CompDrawVisibilityAnimationController::vfunc_09 (0x006A18E0, 101 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries each eligible controller's bit and writes it to bit 0 of the mapped record's flag byte.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A18E0.cpp --va 0x006A18E0 --bin pc --match sub_006A18E0@Class_006A18E0
// bin: pc
// what: Queries each eligible controller's bit and writes it to bit 0 of the mapped record's flag byte.
// va: 0x006A18E0
// tool: gpt-6.1-sol
// how: read

class Class_0066FE00
{
public:
    void sub_0066FE00(void* a, char* flag);
};

struct Ptr{Class_0066FE00* volatile p;operator bool()const{return p!=0;}Class_0066FE00*operator->()const{return p;}void call(char*b,void* const&a){p->sub_0066FE00(a,b);}};
struct Class_006A18E0_Part30
{
    char m_pad00[0x24];
    int m_Field24;
};

class Class_006A18E0
{
public:
    void sub_006A18E0();
    char m_pad00[0x28];
    void* m_Field28;   // +0x28
    char m_pad2C[4];
    void* m_Field30;   // +0x30
    void* m_Field34;   // +0x34
    Ptr* m_Field38;  // +0x38
    char m_pad3C[8];
    unsigned short* m_Field44; // +0x44
};

void Class_006A18E0::sub_006A18E0()
{
    char flag;
    int n = ((Class_006A18E0_Part30*)m_Field30)->m_Field24;
    for (int i = 0; i < n; i++) {
        if (m_Field44[i] == 0xff) {
            continue;
        }
        if (!m_Field38[i]) {
            continue;
        }
        m_Field38[i].call(&flag,m_Field28);
        int idx = m_Field44[i];
        char* o34 = (char*)m_Field34;
        char* o44 = *(char**)(o34 + 0x44);
        char* base = *(char**)(o44 + 0x24);
        unsigned char* e = (unsigned char*)(base + idx * 8);
        unsigned char c = (unsigned char)((e[6] ^ flag) & 1);
        e[6] ^= c;
    }
}

// ============================================================================
// [VERIFIED] pure3d::CompDrawVisibilityAnimationController::vfunc_03 (0x006A1A10, 77 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resets the object by freeing its two buffers, running the base cleanup, and freeing the object itself when flagged.
// ============================================================================
// bin: pc
// va: 0x006A1A10
// what: Resets the object by freeing its two buffers, running the base cleanup, and freeing the object itself when flagged.
// how: read
// tool: gemini-4 (high effort)
extern "C" char DAT_0076B904[];
extern "C" void __cdecl OperatorDelete(void*);
extern "C" void __cdecl sub_006E9810(void*);
extern "C" void _ReadWriteBarrier(void);

class Class_006A1A10
{
public:
    Class_006A1A10* sub_006A1A10(int a1);
    void sub_0066A7C0();
    int m_Field00; // +0x00
    char m_pad04[0x30];
    int m_Field34; // +0x34
    void* m_Field38; // +0x38
    char m_pad3C[0x8];
    void* m_Field44; // +0x44
};

Class_006A1A10* Class_006A1A10::sub_006A1A10(int a1)
{
    m_Field00 = (int)DAT_0076B904;
    m_Field34 = 0;
    _ReadWriteBarrier();
    if (m_Field44) {
        OperatorDelete(m_Field44);
    }
    if (m_Field38) {
        OperatorDelete(m_Field38);
    }
    sub_0066A7C0();
    if (a1 & 1) {
        sub_006E9810(this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] pure3d::CompDrawVisibilityAnimationController::vfunc_26 (0x006A1B90, 36 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CompDrawVisibilityAnimationController::vfunc_26 (Proto 0x0025B5F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CompDrawVisibilityAnimationController::vfunc_26 (Proto 0x006A1B90, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class CompDrawVisibilityAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26(int a1, int a2, int a3);
    void sub_0066A7F0(int, int, int);
    void sub_006A1A60();
};

void CompDrawVisibilityAnimationController::vfunc_26(int a1, int a2, int a3)
{
    sub_0066A7F0(a1, a2, a3);
    sub_006A1A60();
}

}

// ============================================================================
// [VERIFIED] pure3d::CompDrawVisibilityAnimationController::vfunc_05 (0x006A1BD0, 77 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A1BD0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A1BD0.cpp --va 0x006A1BD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@CompDrawVisibilityAnimationController@pure3d@@|vfunc_05@CompDrawVisibilityAnimationController@pure3d@' --size 77

// unit: byte twin of xb 0x002A7230 (pure3d::CompDrawVisibilityAnimationController::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::CompDrawVisibilityAnimationController::vfunc_05 (Proto 0x0025B630), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CompDrawVisibilityAnimationController::vfunc_05 (Proto 0x002A7230, 77 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_006A1BD0 {
    char *vtable;      /* off 0x00 */
    char pad_04[0x30]; /* off 0x04 */
    int unk34;         /* off 0x34 */
    int unk38;         /* off 0x38 */
    int unk3C;         /* off 0x3C */
    char pad_40[0x04]; /* off 0x40 */
    int unk44;         /* off 0x44 */
    int unk48;         /* off 0x48 */
    void sub_0066A730(int);
    void sub_006A1A60();
};

extern "C" char DAT_0076B904[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class CompDrawVisibilityAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x30];
    int m_Field34; // +0x34
};

int CompDrawVisibilityAnimationController::vfunc_05() {
    Unk_006A1BD0 *ptr;

    ptr = (Unk_006A1BD0 *)sub_006E97D0(80);
    if (ptr) {
        ptr->sub_0066A730((int)this);
        ptr->unk34 = 0;
        ptr->vtable = DAT_0076B904;
        ptr->unk38 = 0;
        ptr->unk3C = 0;
        ptr->unk44 = 0;
        ptr->unk48 = 0;
        ptr->unk34 = m_Field34;
        ptr->sub_006A1A60();
        return (int)ptr;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::CompDrawVisibilityAnimationController::vfunc_07 (0x006A1C20, 44 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CompDrawVisibilityAnimationController::vfunc_07 (Proto 0x0025B680), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CompDrawVisibilityAnimationController::vfunc_07 (Proto 0x006A1C20, 44 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B9190[];
extern "C" char DAT_007C0164[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class CompDrawVisibilityAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    void sub_006A1A60();
    char m_pad04[0x30];
    int m_Field34; // +0x34
};

void CompDrawVisibilityAnimationController::vfunc_07(int a1)
{
    m_Field34 = sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007C0164, 0);
    sub_006A1A60();
}

}

