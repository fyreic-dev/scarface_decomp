// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_Engage.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_Engage::vfunc_06 (0x0053BF80, 80 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0053BF80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0053BF80.cpp --va 0x0053BF80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@Cmd_Engage@AICommands@@|vfunc_06@Cmd_Engage@AICommands@' --size 80

// Same machine code as AICommands::Cmd_Engage::vfunc_06 (0x0012E480), which was matched first;
// its addresses and names were swapped for this function's.
// AICommands::Cmd_Engage::vfunc_06 (0x0053BF80, 80 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007C89A0[];
extern "C" char DAT_007C91BC[];
extern "C" char DAT_007C923C[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace AICommands {

class Cmd_Engage {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int a1, int a2, int a3);
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

struct Unk_0053BF80 {
    char pad_00[0x54]; /* off 0x0 */
    bool field_54;     /* off 0x54 */
    char pad_55[0x7F]; /* off 0x55 */
    bool field_D4;     /* off 0xD4 */
};

void Cmd_Engage::vfunc_06(int a1, int a2, int a3) {
    Unk_0053BF80 *ptr;

    if (m_Field08 != -1) {
        ptr = (Unk_0053BF80 *)sub_007027CC(a3, 0, (int)DAT_007C89A0, (int)DAT_007C91BC, 0);
        if (ptr) {
            ptr->field_D4 = false;
        }
        ptr = (Unk_0053BF80 *)sub_007027CC(a3, 0, (int)DAT_007C89A0, (int)DAT_007C923C, 0);
        if (ptr) {
            ptr->field_54 = false;
        }
    }
}

} // namespace AICommands

// ============================================================================
// [VERIFIED] AICommands::Cmd_Engage::vfunc_08 (0x0053BFD0, 80 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0053BFD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0053BFD0.cpp --va 0x0053BFD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@Cmd_Engage@AICommands@@|vfunc_08@Cmd_Engage@AICommands@' --size 80

// Same machine code as AICommands::Cmd_Engage::vfunc_08 (0x0012E4D0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommands::Cmd_Engage::vfunc_08 (0x0053BFD0, 80 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007C89A0[];
extern "C" char DAT_007C91BC[];
extern "C" char DAT_007C923C[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace AICommands {

class Cmd_Engage {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int a1, int a2, int a3);
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

struct Unk_0053BFD0 {
    char pad_00[0x54]; /* off 0x0 */
    bool field_54;     /* off 0x54 */
    char pad_55[0x7F]; /* off 0x55 */
    bool field_D4;     /* off 0xD4 */
};

void Cmd_Engage::vfunc_08(int a1, int a2, int a3) {
    Unk_0053BFD0 *ptr;

    if (m_Field08 != -1) {
        ptr = (Unk_0053BFD0 *)sub_007027CC(a3, 0, (int)DAT_007C89A0, (int)DAT_007C91BC, 0);
        if (ptr) {
            ptr->field_D4 = true;
        }
        ptr = (Unk_0053BFD0 *)sub_007027CC(a3, 0, (int)DAT_007C89A0, (int)DAT_007C923C, 0);
        if (ptr) {
            ptr->field_54 = true;
        }
    }
}

} // namespace AICommands

// ============================================================================
// [VERIFIED] AICommands::Cmd_Engage::vfunc_04 (0x0053C840, 110 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably returns whether the named entry is absent or its virtual status check passes.
// ============================================================================
// bin: pc
// va: 0x0053C840
// what: Probably returns whether the named entry is absent or its virtual status check passes.
// tool: claude-haiku
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8C8C[];
extern "C" int __cdecl sub_00443A00(int a);
extern "C" void* __cdecl sub_007027CC(int a, int b, char* c, char* d, int e);

class X_0053C840 {
public:
    int sub_004FB7D0();
};

class Arg_0053C840 {
public:
    X_0053C840* sub_00574010();
};

class Y_0053C840 {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual bool vf36();
};

class Obj_0053C840 {
public:
    char pad00[8];
    int m_8;
    bool sub_0053C840(int a1, Arg_0053C840* a2);
};

bool Obj_0053C840::sub_0053C840(int a1, Arg_0053C840* a2) {
    int id;
    int r;
    if (m_8 == -1) {
        X_0053C840* x = a2->sub_00574010();
        int t = x->sub_004FB7D0();
        if (t) {
            r = t;
            goto L878;
        }
        id = *(int*)((char*)x + 0x31C);
    } else {
        id = m_8;
    }
    r = sub_00443A00(id);
    if (r == 0) {
        return true;
    }
L878:
    Y_0053C840* p = (Y_0053C840*)sub_007027CC(r, 0, DAT_007B8C70, DAT_007B8C8C, 0);
    if (p != 0) {
        return !p->vf36();
    }
    return false;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_Engage::vfunc_01 (0x0053C8B0, 174 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: AI command engage: readies the character for combat and sets its on-foot, vehicle or third task to attacking the stored target.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0053C8B0.cpp --va 0x0053C8B0 --bin pc --match 'vfunc_01@Cmd_Engage@AICommands@@|vfunc_01@Cmd_Engage@AICommands@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0053C8B0
// what: AI command engage: readies the character for combat and sets its on-foot, vehicle or third task to attacking the stored target.
// how: twin
// unit: same source as xb 0x0012ED50 (AICommands::Cmd_Engage::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

struct C_000f96b0 { void sub_005021C0(); };
struct C_0012e520 { void sub_0053C020(unsigned int, unsigned int); };
struct C_00132f50 { int sub_00541560(unsigned int); };
extern "C" void __cdecl sub_005424E0(...);
extern "C" void __cdecl sub_005426B0(...);
extern "C" int __cdecl sub_005426F0(...);
extern "C" void __cdecl sub_00542820(...);
extern "C" int __cdecl sub_005428C0(...);
extern "C" int __cdecl sub_00542A50(...);
struct C_001655c0 { int sub_00574010(); };
struct C_00166d30 { int sub_00575620(); };
struct C_00168c00 { void sub_00577040(unsigned int, unsigned int); };

extern "C" void __fastcall sub_0053C8B0(char* self, int edx_unused, int a4, int a8)
{
    int t1002;
    int t1005;
    int t1006;
    int t1010;
    int t1011;
    unsigned char t1014;
    int t1015;
    int t1019;
    int t1023;
    int t1024;
    int t1027;
    int t1028;
    int t1029;
    int t1035;
    int t1041;
    int t1051;
    t1002 = (int)((int)(a8));
    t1005 = (int)((int)(self));
    if ((int)*(int*)((char*)(t1002) + 172) < (int)4) {
        t1006 = (int)(t1002);
        ((C_00168c00*)(t1006))->sub_00577040((unsigned int)((int)4), (unsigned int)((int)0));
    }
    t1010 = (int)(t1002);
    t1011 = (int)((C_001655c0*)(t1010))->sub_00574010();
    t1014 = (unsigned char)(*(unsigned char*)((char*)(t1011) + 1377));
    if (t1014 != (unsigned char)0) {
        t1015 = (int)(t1011);
        ((C_000f96b0*)(t1015))->sub_005021C0();
    }
    t1019 = (int)(t1005);
    ((C_0012e520*)(t1019))->sub_0053C020((unsigned int)(t1002), (unsigned int)((int)0));
    t1023 = (int)(t1002);
    t1024 = (int)((C_00166d30*)(t1023))->sub_00575620();
    t1027 = (int)(t1024);
    if (t1027 == (int)1 || (t1028 = (int)((int)(a4)), t1029 = (int)((C_00132f50*)(t1028))->sub_00541560((unsigned int)((int)3)), t1029 != (int)0)) {
        sub_005424E0((unsigned int)(t1002), (unsigned int)((int)5));
        t1035 = (int)(*(int*)((char*)(t1005) + 8));
        t1029 = (int)sub_005428C0((unsigned int)(t1002), (unsigned int)(t1035));
    }
    if (t1027 == (int)2) {
        sub_005426B0((unsigned int)(t1002), (unsigned int)(t1027));
        t1041 = (int)(*(int*)((char*)(t1005) + 8));
        sub_005426F0((unsigned int)(t1002), (unsigned int)(t1041));
        return;
    }
    if (t1027 == (int)3) {
        sub_00542820((unsigned int)(t1002), (unsigned int)(t1027));
        t1051 = (int)(*(int*)((char*)(t1005) + 8));
        t1029 = (int)sub_00542A50((unsigned int)(t1002), (unsigned int)(t1051));
    }
    return;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_Engage::vfunc_07 (0x0053C960, 17 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_Engage::vfunc_07 (Proto 0x00112F50), which was matched first;
// its addresses and names were swapped for this function's.
// AICommands::Cmd_Engage::vfunc_07 (Proto 0x0053C960, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0053C020(int, int);

namespace AICommands {

class Cmd_Engage
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual bool vfunc_07(int a1, int a2, int a3);
};

bool Cmd_Engage::vfunc_07(int a1, int a2, int a3)
{
    sub_0053C020(a2, 1);
    return true;
}

}

