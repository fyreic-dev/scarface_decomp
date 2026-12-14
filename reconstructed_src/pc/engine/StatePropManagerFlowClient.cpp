// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropManagerFlowClient.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropManagerFlowClient::vfunc_00 (0x004B27E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropManagerFlowClient::vfunc_00 (0x004B27E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004B2210(void);
extern "C" void __cdecl sub_0043CE70(int);

class StatePropManagerFlowClient
{
public:
    virtual StatePropManagerFlowClient* vfunc_00(int a1);
};

StatePropManagerFlowClient* StatePropManagerFlowClient::vfunc_00(int a1)
{
    sub_004B2210();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] StatePropManagerFlowClient::vfunc_02 (0x004B3E30, 312 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004B3E30
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004B3E30.cpp --va 0x004B3E30 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@StatePropManagerFlowClient@@|vfunc_02@StatePropManagerFlowClient@' --size 312

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// StatePropManagerFlowClient::vfunc_02 (PC 0x004B3E30, 312 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Unk_004B3E30 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int);
    virtual void vfunc_09(int);
    char pad_04[0x1A];   /* off 0x4 */
    unsigned char unk1E; /* off 0x1E */
};

struct Unk_004B3E30_3 {
    char pad_00[0x30];    /* off 0x0 */
    Unk_004B3E30 **unk30; /* off 0x30 */
    char pad_34[4];       /* off 0x34 */
    short unk38;          /* off 0x38 */
};

struct Unk_004B3E30_2 {
    void sub_004B3A90(int);
    char pad_00[0x2D7C];     /* off 0x0 */
    Unk_004B3E30_3 *unk2D7C; /* off 0x2D7C */
    Unk_004B3E30_3 *unk2D80; /* off 0x2D80 */
    unsigned char unk2D84;   /* off 0x2D84 */
};

int __cdecl sub_0042A180(void);
int __cdecl sub_005601F0(void);
void __cdecl sub_005E1BB0(...);
void __cdecl sub_0060C690(void);
void __cdecl sub_0060C9F0(int);

class Class_004B4250 {
  public:
    Class_004B4250(int a1) {
        sub_005E1BB0(a1);
    }
    ~Class_004B4250() {
        sub_005E1BB0();
    }
    char m_pad00[0x4]; /* off 0x0 */
};

class StatePropManagerFlowClient {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1, int a2, int a3);
};

void StatePropManagerFlowClient::vfunc_02(int arg0, int flags, int arg2) {
    int value, value_1, value_2, index;
    Unk_004B3E30_2 *ptr;
    Unk_004B3E30_3 *ptr_1;
    Unk_004B3E30 *ptr_2;
    Unk_004B3E30 *ptr_3;

    Class_004B4250 value_3(7);
    if (flags & 80) {
        value = arg2;
        value_1 = 1;
        if (arg2 == 1) {
            sub_0060C690();
            ptr = (Unk_004B3E30_2 *)sub_0042A180();
            ptr_1 = ptr->unk2D7C;
            index = ptr_1->unk38;
            if (index) {
                value_2 = arg0;
                do {
                    index -= value_1;
                    ptr = (Unk_004B3E30_2 *)sub_0042A180();
                    ptr_1 = ptr->unk2D7C;
                    ptr_2 = ptr_1->unk30[(short)index];
                    if (!(ptr_2->unk1E & (unsigned char)value_1)) {
                        ptr_2->vfunc_08(value_2);
                    }
                } while (index);
            }
        } else if (value == 2) {
            value_2 = arg0;
            ((Unk_004B3E30_2 *)sub_0042A180())->sub_004B3A90(arg0);
            sub_0060C9F0(sub_005601F0());
            ptr = (Unk_004B3E30_2 *)sub_0042A180();
            ptr_1 = ptr->unk2D80;
            index = ptr_1->unk38;
            if (index) {
                do {
                    index -= value_1;
                    ptr = (Unk_004B3E30_2 *)sub_0042A180();
                    ptr_1 = ptr->unk2D80;
                    ptr_3 = ptr_1->unk30[(short)index];
                    if (!(ptr_3->unk1E & (unsigned char)value_1)) {
                        ptr_3->vfunc_09(value_2);
                    }
                } while (index);
            }
        }
    } else {
        ptr = (Unk_004B3E30_2 *)sub_0042A180();
        if (ptr->unk2D84) {
            sub_0060C9F0(sub_005601F0());
            ptr = (Unk_004B3E30_2 *)sub_0042A180();
            ptr->unk2D84 = false;
        }
    }
}

