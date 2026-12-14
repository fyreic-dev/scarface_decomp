// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ExoticsPresentationState.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_12 (0x004F20C0, 51 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs two console commands and sets a counter to 10.
// ============================================================================
// bin: pc
// va: 0x004F20C0
// what: Runs two console commands and sets a counter to 10.
// tool: claude-haiku
extern "C" char DAT_0073D894[];
extern "C" char DAT_0073D878[];

struct Con {
    static void evaluate(char* s, int a, int b, int c, int d);
};

class Ob {
public:
    char m_pad00[8];
    int m_08;
    void sub_004F20C0();
};

void Ob::sub_004F20C0()
{
    Con::evaluate(DAT_0073D894, 0, 0, 0, -1);
    Con::evaluate(DAT_0073D878, 0, 0, 0, -1);
    m_08 = 10;
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_04 (0x004F2C10, 128 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Once two counters match, creates two memory heaps and runs a console command.
// ============================================================================
// bin: pc
// va: 0x004F2C10
// what: Once two counters match, creates two memory heaps and runs a console command.
// tool: claude-haiku
extern "C" int DAT_00822C18;
extern "C" int DAT_007C7D80;
extern "C" int DAT_007BE338;
extern "C" int DAT_007BE344;
extern "C" int DAT_007BE334;
extern "C" int DAT_007BE340;
extern "C" int DAT_007BE330;
extern "C" char DAT_0072F904[];
extern "C" char DAT_0073DCB4[];
extern "C" char DAT_0073DC98[];
extern "C" void __cdecl sub_005E1BB0(int);

class MemoryManager
{
public:
    static int __cdecl CreateGameHeap(int, int, int, int);
};

class Con
{
public:
    static int __cdecl evaluate(int, int, int, int, int);
};

class Class_004F2C10
{
public:
    void sub_004F2C10();
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

void Class_004F2C10::sub_004F2C10()
{
    int* p = (int*)DAT_00822C18;
    if (p[5] == p[6]) {
        sub_005E1BB0(DAT_007C7D80);
        MemoryManager::CreateGameHeap((int)DAT_0072F904, DAT_007BE338, DAT_007C7D80, 0x10);
        int sum = DAT_007BE330 + DAT_007BE340 + DAT_007BE334 + DAT_007BE344;
        MemoryManager::CreateGameHeap((int)DAT_0073DCB4, sum, DAT_007C7D80, 0x10);
        Con::evaluate((int)DAT_0073DC98, 0, 0, 0, -1);
        m_Field08 = 2;
    }
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_05 (0x004F2C90, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2C90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2C90.cpp --va 0x004F2C90 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ExoticsPresentationState@@|vfunc_05@ExoticsPresentationState@' --size 46

// unit: same source as xb 0x0022E2E0 (ExoticsPresentationState::vfunc_05): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Same machine code as HUDPresentationState::vfunc_05 (PC 0x004F27F0), which was matched first;
// its addresses and names were swapped for this function's.

extern "C" char DAT_0073DCCC[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class ExoticsPresentationState {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

struct Unk_004F2C90_2 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    int unk18;         /* off 0x18 */
};

int ExoticsPresentationState::vfunc_05() {
    int result;
    Unk_004F2C90_2 *ptr;

    ptr = (Unk_004F2C90_2 *)DAT_00822C18;
    result = (int)ptr;
    if (ptr->unk14 == ptr->unk18) {
        result = sub_004922D0((int)DAT_0073DCCC, 0, 0, 0, -1);
        m_Field08 = 3;
    }
    return result;
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_06 (0x004F2CC0, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2CC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2CC0.cpp --va 0x004F2CC0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@ExoticsPresentationState@@|vfunc_06@ExoticsPresentationState@' --size 46

// unit: same source as xb 0x0022E7D0 (ExoticsPresentationState::vfunc_06): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as ExoticsPresentationState::vfunc_06 (Proto 0x001ED920), which was matched first;
// its addresses and names were swapped for this function's.

extern "C" char DAT_0073DCEC[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class ExoticsPresentationState {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

struct Unk_004F2CC0_2 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    int unk18;         /* off 0x18 */
};

int ExoticsPresentationState::vfunc_06() {
    int result;
    Unk_004F2CC0_2 *ptr;

    ptr = (Unk_004F2CC0_2 *)DAT_00822C18;
    result = (int)ptr;
    if (ptr->unk14 == ptr->unk18) {
        result = sub_004922D0((int)DAT_0073DCEC, 0, 0, 0, -1);
        m_Field08 = 4;
    }
    return result;
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_07 (0x004F2CF0, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2CF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2CF0.cpp --va 0x004F2CF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@ExoticsPresentationState@@|vfunc_07@ExoticsPresentationState@' --size 46

// unit: same source as xb 0x0022E800 (ExoticsPresentationState::vfunc_07): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ExoticsPresentationState::vfunc_07 (0x0022E800, 48 bytes)

extern "C" char DAT_0073DD08[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class ExoticsPresentationState {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

struct Unk_004F2CF0_2 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    int unk18;         /* off 0x18 */
};

int ExoticsPresentationState::vfunc_07() {
    int result;
    Unk_004F2CF0_2 *ptr;

    ptr = (Unk_004F2CF0_2 *)DAT_00822C18;
    result = (int)ptr;
    if (ptr->unk14 == ptr->unk18) {
        result = sub_004922D0((int)DAT_0073DD08, 0, 0, 0, -1);
        m_Field08 = 5;
    }
    return result;
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_08 (0x004F2D20, 172 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Evaluates a console command, invokes the handler selected by the stored mode when present, and sets state to 6.
// ============================================================================
// bin: pc
// va: 0x004F2D20
// what: Evaluates a console command, invokes the handler selected by the stored mode when present, and sets state to 6.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_0073DD28[];
extern "C" int DAT_00822C3C;
extern "C" int DAT_00822C34;
extern "C" int DAT_00822C2C;
extern "C" char DAT_00822C38[];
extern "C" char DAT_00822C30[];
extern "C" char DAT_00822C28[];

namespace Con {
    int __cdecl evaluate(char*, int, int, int, int);
}

class VObj {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void v35(int, int, int) = 0;
};

class Class_00822C38 {
public:
    VObj *sub_004BF5D0(int a1);
};

class Class_004F2D20 {
public:
    void sub_004F2D20();
    int m_Field00;
    int m_Field04;
    int m_Field08;
    int m_Field0C;
};

void Class_004F2D20::sub_004F2D20()
{
    Con::evaluate(DAT_0073DD28, 0, 0, 0, -1);
    if (m_Field0C == 1 && ((Class_00822C38 *)DAT_00822C38)->sub_004BF5D0(DAT_00822C3C)) {
        ((Class_00822C38 *)DAT_00822C38)->sub_004BF5D0(DAT_00822C3C)->v35(1,0,0);
    } else if (m_Field0C == 2 && ((Class_00822C38 *)DAT_00822C30)->sub_004BF5D0(DAT_00822C34)) {
        ((Class_00822C38 *)DAT_00822C30)->sub_004BF5D0(DAT_00822C34)->v35(1,0,0);
    } else if (m_Field0C == 0 && ((Class_00822C38 *)DAT_00822C28)->sub_004BF5D0(DAT_00822C2C)) {
        ((Class_00822C38 *)DAT_00822C28)->sub_004BF5D0(DAT_00822C2C)->v35(1,0,0);
    }
    m_Field08=6;
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_10 (0x004F2DD0, 156 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Triggers an action from one of three registries based on the current mode, then resets timers.
// ============================================================================
// bin: pc
// va: 0x004F2DD0
// what: Triggers an action from one of three registries based on the current mode, then resets timers.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2DD0.cpp --va 0x004F2DD0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@ExoticsPresentationState@@|vfunc_10@ExoticsPresentationState@' --size 156

struct Unk_004F2DD0 {
    void *sub_004BF5D0(int arg0);
};

extern "C" Unk_004F2DD0 DAT_00822C38;
extern "C" Unk_004F2DD0 DAT_00822C30;
extern "C" Unk_004F2DD0 DAT_00822C28;
extern "C" int DAT_00822C3C;
extern "C" int DAT_00822C34;
extern "C" int DAT_00822C2C;

struct Unk_004F2DD0_2 {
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
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36(int arg0, int arg1);
};

class Class_004F2DD0 {
  public:
    void sub_004F2DD0();
    char pad_00[0x4]; /* off 0x0 */
    int field_04;     /* off 0x4 */
    int field_08;     /* off 0x8 */
    int field_0C;     /* off 0xC */
};

void Class_004F2DD0::sub_004F2DD0() {
    if (field_0C == 1 && DAT_00822C38.sub_004BF5D0(DAT_00822C3C)) {
        ((Unk_004F2DD0_2 *)DAT_00822C38.sub_004BF5D0(DAT_00822C3C))->vfunc_36(1, 1);
    } else if (field_0C == 2 && DAT_00822C30.sub_004BF5D0(DAT_00822C34)) {
        ((Unk_004F2DD0_2 *)DAT_00822C30.sub_004BF5D0(DAT_00822C34))->vfunc_36(1, 1);
    } else if (field_0C == 0 && DAT_00822C28.sub_004BF5D0(DAT_00822C2C)) {
        ((Unk_004F2DD0_2 *)DAT_00822C28.sub_004BF5D0(DAT_00822C2C))->vfunc_36(1, 1);
    }
    field_08 = 8;
    field_04 = 4;
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_11 (0x004F2E70, 169 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2E70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2E70.cpp --va 0x004F2E70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@ExoticsPresentationState@@|vfunc_11@ExoticsPresentationState@' --size 169

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004F2E70 (PC 0x004F2E70, 169 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_004F2E70 {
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
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32(int);
    int sub_004BF5D0(int);
};

extern "C" Unk_004F2E70 DAT_00822C28;
extern "C" int DAT_00822C2C;
extern "C" Unk_004F2E70 DAT_00822C30;
extern "C" int DAT_00822C34;
extern "C" Unk_004F2E70 DAT_00822C38;
extern "C" int DAT_00822C3C;

class Class_004F2E70 {
  public:
    void sub_004F2E70(int arg0);
    char m_pad00[0xC]; /* off 0x0 */
    int m_Field0C;     // +0x0C
};

void Class_004F2E70::sub_004F2E70(int arg0) {
    if (m_Field0C == 1) {
        if (DAT_00822C38.sub_004BF5D0(DAT_00822C3C)) {
            ((Unk_004F2E70 *)DAT_00822C38.sub_004BF5D0(DAT_00822C3C))->vfunc_32(arg0);
            return;
        }
    }
    if (m_Field0C == 2) {
        if (DAT_00822C30.sub_004BF5D0(DAT_00822C34)) {
            ((Unk_004F2E70 *)DAT_00822C30.sub_004BF5D0(DAT_00822C34))->vfunc_32(arg0);
            return;
        }
    }
    if (m_Field0C == 0) {
        if (DAT_00822C28.sub_004BF5D0(DAT_00822C2C)) {
            ((Unk_004F2E70 *)DAT_00822C28.sub_004BF5D0(DAT_00822C2C))->vfunc_32(arg0);
            return;
        }
    }
}

// ============================================================================
// [VERIFIED] ExoticsPresentationState::vfunc_13 (0x004F2F20, 154 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks whether two counters match and, if so, releases resources and resets its counters.
// ============================================================================
// bin: pc
// va: 0x004F2F20
// what: Checks whether two counters match and, if so, releases resources and resets its counters.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2F20.cpp --va 0x004F2F20 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@ExoticsPresentationState@@|vfunc_13@ExoticsPresentationState@' --size 154

struct Unk_004F2F20 {
    char m_pad00[0x50]; // +0x00
    int m_Field50;      // +0x50
};

struct Unk_004F2F20_2 {
    char m_pad00[0x9C]; // +0x00
    int m_Field9C;      // +0x9C
};

struct Unk_004F2F20_3 {
    char m_pad00[0x24]; // +0x00
    int m_Field24;      // +0x24
    int m_Field28;      // +0x28
    char m_pad2C[0x8];  // +0x2C
    int m_Field34;      // +0x34
    int m_Field38;      // +0x38
};

struct Unk_004F2F20_4 {
    void sub_005A51C0();
};

extern "C" Unk_004F2F20 *DAT_0080ac04;
extern "C" Unk_004F2F20_2 *DAT_00827514;
extern "C" Unk_004F2F20_3 *DAT_00822c18;
extern "C" Unk_004F2F20_4 *DAT_00827508;
extern "C" int DAT_007c7d80;
extern "C" char DAT_0072f904[];
extern "C" char DAT_0073dcb4[];

extern "C" int sub_0043CC30(const char *arg0);
extern "C" void sub_0043CEC0(int arg0);
extern "C" void sub_005E1BB0(int arg0);

struct sub_004F2F20_Obj {
    char pad[4];
    int m_4;
    int m_8;
    void sub_004F2F20();
};

void sub_004F2F20_Obj::sub_004F2F20() {
    Unk_004F2F20 *ptr = DAT_0080ac04;
    bool value;
    if (ptr->m_Field50 == 1 && !(DAT_00827514 != 0 && DAT_00827514->m_Field9C == 1)) {
        value = (DAT_00822c18->m_Field24 == DAT_00822c18->m_Field28);
    } else {
        value = (DAT_00822c18->m_Field24 == DAT_00822c18->m_Field28) &&
                (DAT_00822c18->m_Field34 == DAT_00822c18->m_Field38);
    }
    if (!value) {
        return;
    }
    if (DAT_00827508 != 0) {
        DAT_00827508->sub_005A51C0();
    }
    int value0 = sub_0043CC30(DAT_0072f904);
    sub_0043CEC0(value0);
    int value1 = sub_0043CC30(DAT_0073dcb4);
    sub_0043CEC0(value1);
    sub_005E1BB0(DAT_007c7d80);
    m_8 = 0;
    m_4 = 0;
}

