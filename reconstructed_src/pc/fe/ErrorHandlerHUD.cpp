// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ErrorHandlerHUD.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_00 (0x005C3840, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ErrorHandlerHUD::vfunc_00 (0x005C3840, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008290E4[];

class ErrorHandlerHUD
{
public:
    virtual void* vfunc_00();
};

void* ErrorHandlerHUD::vfunc_00()
{
    return DAT_008290E4;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_35 (0x005C3850, 180 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Registers or removes two event listeners when the base handler leaves work to do.
// ============================================================================
// bin: pc
// va: 0x005C3850
// what: Registers or removes two event listeners when the base handler leaves work to do.
// how: read
// tool: gpt-6.1-sol
struct Listener{int value;};
struct Event{void sub_00430920(int,Listener*,int);void sub_004309D0(int,Listener*);};
extern "C" Event* __cdecl sub_00430570();
struct Base{char pad[0x64];bool sub_005A3AF0(int,int,int);};
struct Obj:Base,Listener{bool sub_005C3850(int,int,int);};
bool Obj::sub_005C3850(int a,int b,int c){
 if(sub_005A3AF0(a,b,0))return true;
 Event* event=sub_00430570();
 if((unsigned char)a){
  event->sub_00430920(225,this,0);
  event->sub_00430920(226,this,0);
 }else{
  event->sub_004309D0(226,this);
  event->sub_004309D0(225,this);
 }
 return false;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_04 (0x005C3910, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ErrorHandlerHUD::vfunc_04 (0x001941E0), which was matched first;
// its addresses and names were swapped for this function's.
// ErrorHandlerHUD::vfunc_04 (0x005C3910, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082A2A8;
extern "C" void __stdcall sub_005A38A0(int);

class ErrorHandlerHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    char m_pad04[0x64];
    int m_Field68; // +0x68
};

void ErrorHandlerHUD::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    m_Field68 = DAT_0082A2A8;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_01 (0x005C3A80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ErrorHandlerHUD::vfunc_01 (0x005C3A80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C3820(void);
extern "C" void __cdecl sub_0043CE70(int);

class ErrorHandlerHUD
{
public:
    virtual void vfunc_00();
    virtual ErrorHandlerHUD* vfunc_01(int a1);
};

ErrorHandlerHUD* ErrorHandlerHUD::vfunc_01(int a1)
{
    sub_005C3820();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_54 (0x005C3DF0, 571 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C3DF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C3DF0.cpp --va 0x005C3DF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_54@ErrorHandlerHUD@@|vfunc_54@ErrorHandlerHUD@' --size 571

// sub_005C3DF0 (PC 0x005C3DF0, 571 bytes)

extern "C" int DAT_0080AC04;
extern "C" int DAT_0080ECF4;
extern "C" int DAT_00822C18;
extern "C" unsigned char DAT_00822C1C;
extern "C" int DAT_008234F4;
extern "C" int DAT_00823508;
extern "C" int DAT_008251A8;
extern "C" int DAT_00827508;
extern "C" int DAT_00827514;
extern "C" int __cdecl sub_00430570(void);
extern "C" int __cdecl sub_004F1D60(void);

struct Unk_005C3DF0_1 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int sub_004F1CA0();
    int sub_004F1C80(int);
};

struct Unk_005C3DF0_2 {
    char pad_00[0x162];   /* off 0x0 */
    unsigned char unk162; /* off 0x162 */
    unsigned char unk163; /* off 0x163 */
    char pad_164[0x4];    /* off 0x164 */
    int unk168;           /* off 0x168 */
    int sub_005A9840(int);
};

struct Unk_005C3DF0_3 {
    char pad_00[0x58];   /* off 0x0 */
    unsigned char unk58; /* off 0x58 */
    int sub_005A52B0(int);
    int sub_005A53C0();
};

struct Unk_005C3DF0_4 {
    char pad_00[0x60];   /* off 0x0 */
    unsigned char unk60; /* off 0x60 */
    int sub_005CC150(int);
};

struct Unk_005C3DF0_5 {
    char pad_00[0x44]; /* off 0x0 */
    int unk44;         /* off 0x44 */
    int unk48;         /* off 0x48 */
    char pad_4C[0x4];  /* off 0x4c */
    int unk50;         /* off 0x50 */
};

struct Unk_005C3DF0_6 {
    char pad_00[0x270]; /* off 0x0 */
    int unk270;         /* off 0x270 */
};

struct Unk_005C3DF0_7 {
    char pad_00[0x90];   /* off 0x0 */
    unsigned char unk90; /* off 0x90 */
};

struct Unk_005C3DF0_8 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
    int sub_004F7680();
    void sub_004F75F0(int);
};

struct Unk_005C3DF0_9 {
    int sub_0055F0B0();
};

struct Unk_005C3DF0_10 {
    int sub_00430580(int, int);
};

struct Unk_005C3DF0_11 {
    int sub_005CC150(int);
};

class Class_005C3DF0 {
  public:
    char pad_00[0x70];   /* off 0x0 */
    unsigned char unk70; /* off 0x70 */
    char pad_71[0xb];    /* off 0x71 */
    bool unk7C;          /* off 0x7c */
    int sub_005C3DF0(int a1);
    int sub_005C3A00(int, int);
    int sub_005C3AA0();
    int sub_005C3930();
};

int Class_005C3DF0::sub_005C3DF0(int a1) {
    int ptr_q, ptr_r, ptr_this, ptr_t3, ptr_t2, ptr_a, result, ptr_p, ptr_b, ptr_m, ptr_s, ptr_t2v, ptr_t3v;

    result = DAT_00822C18;
    ptr_b = DAT_00827514;
    ptr_s = DAT_00827508;
    ptr_m = DAT_0080AC04;
    ptr_this = (int)this;
    ptr_a = result;
    result = sub_00430570();
    ptr_p = DAT_0080ECF4;
    ptr_t2v = DAT_00823508;
    ptr_t3v = DAT_008251A8;
    ptr_q = result;
    ptr_r = 0;
    ptr_t2 = ptr_t2v;
    ptr_t3 = ptr_t3v;
    if (ptr_s) {
        ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(78);
        result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(75);
        ptr_r = result;
    }
    /* the gate checks: break leaves the block and skips to the tail */
    for (;;) {
        result = ptr_this;
        if (!((Class_005C3DF0 *)result)->unk7C)
            break;
        if (((Unk_005C3DF0_5 *)ptr_m)->unk50 != 1)
            break;
        result = ((Unk_005C3DF0_5 *)ptr_m)->unk44;
        if (result != 64) {
            if (result != 128)
                break;
        }
        if (((Unk_005C3DF0_6 *)ptr_p)->unk270) {
            if (result == 64 && ((Unk_005C3DF0_5 *)ptr_m)->unk48 == result)
                break;
        }
        if (((Unk_005C3DF0_7 *)DAT_008234F4)->unk90)
            break;
        if (((Unk_005C3DF0_3 *)ptr_s)->unk58 & 192) {
            result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A53C0();
            if (!(((Unk_005C3DF0_4 *)result)->unk60 & 16) && ptr_b && !((Unk_005C3DF0_2 *)ptr_b)->unk163 &&
                !((Unk_005C3DF0_2 *)ptr_b)->unk162)
                break;
        }
        if (((Unk_005C3DF0_3 *)ptr_s)->unk58 & 128)
            break;
        if (ptr_b) {
            result = ((Unk_005C3DF0_2 *)ptr_b)->sub_005A9840(0);
            if ((unsigned char)result)
                break;
            if (((Unk_005C3DF0_2 *)ptr_b)->unk168 != -1)
                break;
        }
        result = ((Unk_005C3DF0_10 *)ptr_q)->sub_00430580(154, 0);
        if (result)
            break;
        result = sub_004F1D60();
        if (!((unsigned char)result))
            break;
        ptr_m = ptr_a;
        result = ((Unk_005C3DF0_1 *)ptr_m)->sub_004F1CA0();
        if ((unsigned char)result)
            break;
        if (DAT_00822C1C != ((unsigned char)result))
            break;
        if (((Unk_005C3DF0_1 *)ptr_m)->unk08)
            break;
        result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(78);
        ptr_b = 8;
        if (((Unk_005C3DF0_4 *)result)->unk60 & 8)
            break;
        result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(72);
        if (!(((Unk_005C3DF0_4 *)result)->unk60 & 8)) {
            if (ptr_r) {
                result = ((Unk_005C3DF0_11 *)ptr_r)->sub_005CC150(2);
                if ((unsigned char)result)
                    break;
            }
        }
        result = ((Unk_005C3DF0_1 *)ptr_m)->sub_004F1C80(2);
        if ((unsigned char)result) {
            result = ((Unk_005C3DF0_10 *)ptr_q)->sub_00430580(155, 0);
            if (result == 1)
                break;
        }
        ptr_s = ptr_t2;
        if (ptr_s) {
            if (((Unk_005C3DF0_8 *)ptr_s)->unk10) {
                result = ((Unk_005C3DF0_8 *)ptr_s)->sub_004F7680();
                if (!((unsigned char)result))
                    break;
            }
        }
        if (ptr_t3) {
            result = ((Unk_005C3DF0_9 *)ptr_t3)->sub_0055F0B0();
            if ((unsigned char)result) {
                result = ((Unk_005C3DF0_1 *)ptr_m)->sub_004F1C80(1);
                if (!((unsigned char)result))
                    break;
            }
        }
        if (ptr_s) {
            ((Unk_005C3DF0_8 *)ptr_s)->sub_004F75F0(1);
        }
        ((Class_005C3DF0 *)ptr_this)->unk7C = false;
        result = ((Class_005C3DF0 *)ptr_this)->sub_005C3A00(226, 1);
        break;
    }
    if (((Class_005C3DF0 *)ptr_this)->unk70) {
        result = ((Class_005C3DF0 *)ptr_this)->sub_005C3AA0();
        if (!((unsigned char)result)) {
            result = ((Class_005C3DF0 *)ptr_this)->sub_005C3930();
        }
    }
    return result;
}

