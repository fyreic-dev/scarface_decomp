// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/CharacterPoseAnimationController.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_29 (0x0066D0E0, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CharacterPoseAnimationController::vfunc_29 (0x00286270), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPoseAnimationController::vfunc_29 (0x0066D0E0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0066B490(void);

namespace pure3d {

class CharacterPoseAnimationController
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
    char m_pad04[0xD0];
    unsigned char m_FieldD4; // +0xD4
};

void CharacterPoseAnimationController::vfunc_29()
{
    m_FieldD4 |= 1;
    sub_0066B490();
}

}

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_26 (0x0066D490, 100 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates this object, sets a dirty bit, refreshes it, and writes a float value into a stored per-entry slot.
// ============================================================================
// bin: pc
// va: 0x0066D490
// what: Updates this object, sets a dirty bit, refreshes it, and writes a float value into a stored per-entry slot.
// tool: claude-haiku
struct Self {
    char p00[0x1c];
    unsigned int m1c;
    char p20[0xb4 - 0x20];
    char* mb4[6];
    int mcc;
    unsigned char md4_pad[0xd4 - 0xd0];
    unsigned char md4;
    void sub_0066ADF0(int a, float b, int c);
    void sub_0066D020();
};

extern "C" void __fastcall sub_0066D490(Self* self, int unused, int a1, float a2, int a3)
{
    self->sub_0066ADF0(a1, a2, a3);
    self->md4 |= 1;
    self->sub_0066D020();
    if (self->mcc != 0xffff) {
        for (unsigned int i = 0; i < self->m1c; i++) {
            *(float*)(self->mb4[i] + self->mcc * 12 + 8) = a2;
        }
    }
}

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_08 (0x0066D500, 46 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs a helper and a refresh, then a conditional notify when a flag or the argument is set.
// ============================================================================
// bin: pc
// va: 0x0066D500
// what: Runs a helper and a refresh, then a conditional notify when a flag or the argument is set.
// tool: claude-haiku
extern "C" void __stdcall sub_0066A160(int, int);

class Class_0066D500
{
public:
    void sub_0066D500(int a1, bool a2);
    void sub_0066D020();
    void sub_0066A4E0();
    char m_pad00[0xC];
    bool m_Field0C; // +0x0C
};

void Class_0066D500::sub_0066D500(int a1, bool a2)
{
    sub_0066A160(a1, 0);
    sub_0066D020();
    if (m_Field0C == true || a2 == true) {
        sub_0066A4E0();
    }
}

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_14 (0x0066D530, 24 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CharacterPoseAnimationController::vfunc_14 (Proto 0x00242950), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPoseAnimationController::vfunc_14 (Proto 0x0066D530, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0066B000(int);

namespace pure3d {

class CharacterPoseAnimationController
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
    virtual void vfunc_14(int a1);
    void sub_0066D020();
};

void CharacterPoseAnimationController::vfunc_14(int a1)
{
    sub_0066B000(a1);
    sub_0066D020();
}

}

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_30 (0x0066D720, 81 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a flag and refreshes the current parameters when the level reaches a threshold.
// ============================================================================
// bin: pc
// va: 0x0066D720
// what: Clears a flag and refreshes the current parameters when the level reaches a threshold.
// how: read
// tool: claude-haiku
struct Field20 {
    int sub_004D6DE0();
    float sub_0066A130();
};

extern "C" float DAT_0073C33C;

union Unk_0066D720 {
    float field_00;       /* off 0x0 */
    volatile float unk00; /* off 0x0 */
};

class Class_0066D720 {
  public:
    void sub_0066D720();
    void sub_0066D0F0();
    void sub_0066CDE0(int, float, float, int);
    char m_pad00[0x20];      /* off 0x0 */
    Field20 m_Field20;       // +0x20
    char m_pad21[0x8B];      /* off 0x21 */
    Unk_0066D720 m_FieldAC;  // +0xAC
    char m_padB0[0x4];       /* off 0xB0 */
    int m_FieldB4;           // +0xB4
    char m_padB8[0x1C];      /* off 0xB8 */
    unsigned char m_FieldD4; // +0xD4
};

void Class_0066D720::sub_0066D720() {
    float ac = m_FieldAC.unk00;
    m_FieldD4 &= 0xFB;
    if (!(ac < DAT_0073C33C)) {
        sub_0066D0F0();
        sub_0066CDE0(m_Field20.sub_004D6DE0(), m_Field20.sub_0066A130(), m_FieldAC.field_00, m_FieldB4);
    }
}

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_03 (0x0066DC20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPoseAnimationController::vfunc_03 (0x0066DC20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0066D420(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class CharacterPoseAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual CharacterPoseAnimationController* vfunc_03(int a1);
};

CharacterPoseAnimationController* CharacterPoseAnimationController::vfunc_03(int a1)
{
    sub_0066D420();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_05 (0x0066DCC0, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0066DCC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066DCC0.cpp --va 0x0066DCC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@CharacterPoseAnimationController@pure3d@@|vfunc_05@CharacterPoseAnimationController@pure3d@' --size 34

// unit: byte twin of xb 0x00286E70 (pure3d::CharacterPoseAnimationController::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::CharacterPoseAnimationController::vfunc_05 (Proto 0x002430C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPoseAnimationController::vfunc_05 (Proto 0x00286E70, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0066DC40(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class CharacterPoseAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int CharacterPoseAnimationController::vfunc_05() {
    int value;

    value = sub_006E97D0(216);
    if (value) {
        return ((Object *)value)->sub_0066DC40((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::CharacterPoseAnimationController::vfunc_07 (0x0066DCF0, 99 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0066DCF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066DCF0.cpp --va 0x0066DCF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@CharacterPoseAnimationController@pure3d@@|vfunc_07@CharacterPoseAnimationController@pure3d@' --size 99

// Same machine code as pure3d::CharacterPoseAnimationController::vfunc_07 (Proto 0x002430F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPoseAnimationController::vfunc_07 (Proto 0x0066DCF0, 99 bytes)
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
    int sub_006684F0();
};

extern "C" char DAT_007B9190[];
extern "C" char DAT_007C0164[];
extern "C" char DAT_007F2080[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class CharacterPoseAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    void sub_0066D550(int);
};

void CharacterPoseAnimationController::vfunc_07(int a1) {
    int value;

    value = sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007C0164, 0);
    if (value) {
        sub_0066D550(((Object *)*(int *)(((Object *)value)->vfunc_13() + 8))->sub_006684F0());
        return;
    }
    sub_0066D550(sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007F2080, 0));
}

} // namespace pure3d

