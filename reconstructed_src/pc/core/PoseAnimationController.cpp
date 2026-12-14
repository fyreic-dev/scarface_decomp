// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/PoseAnimationController.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_08 (0x0066D220, 39 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base update with a value, then calls a virtual notify when a flag or the argument is set.
// ============================================================================
// bin: pc
// va: 0x0066D220
// what: Runs the base update with a value, then calls a virtual notify when a flag or the argument is set.
// tool: claude-haiku
class Class_0066D220
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    void sub_00669F70(int a, int b);
    void sub_0066D220(int a1, bool a2);
    char m_pad04[0x8];
    unsigned char m_0C;
};

void Class_0066D220::sub_0066D220(int a1, bool a2)
{
    sub_00669F70(a1, 0);
    if (m_0C == 1 || a2 == 1) {
        vf09();
    }
}

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_14 (0x0066D250, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::InstanceRenderable::vfunc_10 (0x00054F90), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PoseAnimationController::vfunc_14 (0x0066D250, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0066A860(void);

namespace pure3d {

class PoseAnimationController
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
};

void PoseAnimationController::vfunc_14()
{
    sub_0066A860();
}

}

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_09 (0x0066D260, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PoseAnimationController::vfunc_09 (Proto 0x0012D8D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PoseAnimationController::vfunc_09 (Proto 0x0066D260, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class PoseAnimationController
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
};

void PoseAnimationController::vfunc_09()
{
    vfunc_29();
}

}

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_26 (0x0066DB30, 42 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards three arguments to a base method, then runs a follow-up step when a field is set.
// ============================================================================
// bin: pc
// va: 0x0066DB30
// what: Forwards three arguments to a base method, then runs a follow-up step when a field is set.
// tool: claude-haiku
class Class_0066DB30
{
public:
    void sub_0066DB30(int a1, int a2, int a3);
    void sub_0066A7F0(int a1, int a2, int a3);
    void sub_0066D380();
    char m_pad00[0x34];
    int m_Field34; // +0x34
};

void Class_0066DB30::sub_0066DB30(int a1, int a2, int a3)
{
    sub_0066A7F0(a1, a2, a3);
    if (m_Field34) {
        sub_0066D380();
    }
}

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_29 (0x0066DBF0, 33 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0066DBF0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066DBF0.cpp --va 0x0066DBF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@PoseAnimationController@pure3d@@|vfunc_29@PoseAnimationController@pure3d@' --size 33

// Same machine code as pure3d::PoseAnimationController::vfunc_29 (Proto 0x00242FE0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Reads the controller's frame at its current time and applies it to the pose.
// origin-how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct Unk_0066DBF0 {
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
    virtual double vfunc_15(unsigned int);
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
    virtual void vfunc_26();
    virtual int vfunc_27(float);

    char pad_04[0x34];  /* off 0x04 */
    unsigned int unk38; /* off 0x38 */

    int sub_0066D270(unsigned int);
};

extern "C" void __fastcall sub_0066DBF0(char *self, int edx_unused) {
    Unk_0066DBF0 *obj = (Unk_0066DBF0 *)self;
    unsigned int val = obj->unk38;
    double value = obj->vfunc_15(val);
    int result = obj->vfunc_27((float)value);
    obj->sub_0066D270((unsigned int)result);
}

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_03 (0x0066DD60, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Releases the held reference and buffer, then tears down the object and frees it when asked.
// ============================================================================
// bin: pc
// va: 0x0066DD60
// what: Releases the held reference and buffer, then tears down the object and frees it when asked.
// how: read
// tool: gemini-4 (high effort)
// verify: python portal/verify.py reports/to_submit/pc_0066DD60.cpp --va 0x0066DD60 --bin pc --match 'vfunc_01@StatePropSpawnObject@'
extern "C" char DAT_00769114[];   // this class's vtable
extern "C" void __cdecl OperatorDelete(void* p);
extern "C" void __cdecl sub_006E9810(void* p);

class Object
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();     // +0x04: drops a reference
};

// Drops the reference p holds and clears it.
template <class T> inline void Release(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

class StatePropSpawnObject
{
public:
    virtual void vfunc_00();
    virtual StatePropSpawnObject* vfunc_01(unsigned int flags);
    void sub_0066A7C0();         // the base class teardown
    char m_pad04[0x30];
    Object* m_Field34;           // +0x34
    void* m_Field38;             // +0x38
};

StatePropSpawnObject* StatePropSpawnObject::vfunc_01(unsigned int flags)
{
    *(int*)this = (int)DAT_00769114;
    Release(m_Field34);
    if (m_Field38) {
        OperatorDelete(m_Field38);
        m_Field38 = 0;
    }
    sub_0066A7C0();
    if (flags & 1) {
        sub_006E9810(this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_05 (0x0066DDB0, 69 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0066DDB0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066DDB0.cpp --va 0x0066DDB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@PoseAnimationController@pure3d@@|vfunc_05@PoseAnimationController@pure3d@' --size 69

// Same machine code as pure3d::PoseAnimationController::vfunc_05 (Proto 0x002431B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PoseAnimationController::vfunc_05 (Proto 0x0066DDB0, 69 bytes)

extern "C" char DAT_00769114[];
extern "C" int __cdecl sub_006E97D0(int);

struct Unk_0066DDB0 {
    char *vtable;      /* off 0x00 */
    char pad_04[0x30]; /* off 0x04 */
    int unk34;         /* off 0x34 */
    int unk38;         /* off 0x38 */

    void sub_0066A730(int);
    void sub_0066DB60(int);
};

namespace pure3d {

class PoseAnimationController {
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

int PoseAnimationController::vfunc_05() {
    Unk_0066DDB0 *result = (Unk_0066DDB0 *)sub_006E97D0(60);

    if (result) {
        result->sub_0066A730((int)this);
        result->vtable = DAT_00769114;
        result->unk34 = 0;
        result->unk38 = 0;
        result->sub_0066DB60(m_Field34);
        return (int)result;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::PoseAnimationController::vfunc_07 (0x0066DE00, 91 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0066DE00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066DE00.cpp --va 0x0066DE00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@PoseAnimationController@pure3d@@|vfunc_07@PoseAnimationController@pure3d@' --size 91

// Same machine code as pure3d::PoseAnimationController::vfunc_07 (Proto 0x00243200), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PoseAnimationController::vfunc_07 (Proto 0x0066DE00, 91 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual int vfunc_13();
};

extern "C" char DAT_007B9190[];
extern "C" char DAT_007C0164[];
extern "C" char DAT_007F2064[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class PoseAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    void sub_0066DB60(int);
};

void PoseAnimationController::vfunc_07(int a1) {
    int value;

    value = sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007C0164, 0);
    if (value) {
        sub_0066DB60(((Object *)value)->vfunc_13());
        return;
    }
    sub_0066DB60(sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007F2064, 0));
}

} // namespace pure3d

