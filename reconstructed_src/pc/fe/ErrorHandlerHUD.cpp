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
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C3DF0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005C3DF0 (PC 0x005C3DF0, 571 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00430580(int, int);
    int sub_004F1C80(int);
    int sub_004F1CA0();
    void sub_004F75F0(int);
    int sub_004F7680();
    int sub_0055F0B0();
    int sub_005A52B0(int);
    int sub_005A53C0();
    int sub_005A9840(int);
    int sub_005C3930();
    int sub_005C3A00(int, int);
    int sub_005C3AA0();
    int sub_005CC150(int);
};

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

class Class_005C3DF0
{
public:
    int sub_005C3DF0(int a1);
};

int Class_005C3DF0::sub_005C3DF0(int a1)
{
    int local_10, local_14, local_18, local_4, local_8, local_C, r_eax, r_ebp, r_ebx, r_edi, r_esi, t2, t3;

    r_eax = DAT_00822C18;
    r_ebx = DAT_00827514;
    r_esi = DAT_00827508;
    r_edi = DAT_0080AC04;
    local_18 = (int)this;
    local_C = r_eax;
    r_eax = sub_00430570();
    r_ebp = DAT_0080ECF4;
    t2 = DAT_00823508;
    t3 = DAT_008251A8;
    local_10 = r_eax;
    local_14 = 0;
    local_8 = t2;
    local_4 = t3;
    if (r_esi) {
        ((Object*)r_esi)->sub_005A52B0(78);
        r_eax = ((Object*)r_esi)->sub_005A52B0(75);
        local_14 = r_eax;
    }
    r_eax = local_18;
    if (!*(unsigned char*)(r_eax + 124)) goto L_216;
    if (*(int*)(r_edi + 80) != 1) goto L_216;
    r_eax = *(int*)(r_edi + 68);
    if (r_eax != 64) {
        if (r_eax != 128) goto L_216;
    }
    if (*(int*)(r_ebp + 624)) {
        if (r_eax != 64) goto L_AD;
        if (*(int*)(r_edi + 72) == r_eax) goto L_216;
    }
L_AD:
    if (*(unsigned char*)(DAT_008234F4 + 144)) goto L_216;
    if (*(unsigned char*)(r_esi + 88) & 192) {
        r_eax = ((Object*)r_esi)->sub_005A53C0();
        if (*(unsigned char*)(r_eax + 96) & 16) goto L_ED;
        if (!r_ebx) goto L_ED;
        if (*(unsigned char*)(r_ebx + 355)) goto L_ED;
        if (!*(unsigned char*)(r_ebx + 354)) goto L_216;
    }
L_ED:
    if (*(unsigned char*)(r_esi + 88) & 128) goto L_216;
    if (r_ebx) {
        r_eax = ((Object*)r_ebx)->sub_005A9840(0);
        if ((unsigned char)r_eax) goto L_216;
        if (*(int*)(r_ebx + 360) != -1) goto L_216;
    }
    r_eax = ((Object*)local_10)->sub_00430580(154, 0);
    if (r_eax) goto L_216;
    r_eax = sub_004F1D60();
    if (!((unsigned char)r_eax)) goto L_216;
    r_edi = local_C;
    r_eax = ((Object*)r_edi)->sub_004F1CA0();
    if ((unsigned char)r_eax) goto L_216;
    if (DAT_00822C1C != ((unsigned char)r_eax)) goto L_216;
    if (*(int*)(r_edi + 8)) goto L_216;
    r_eax = ((Object*)r_esi)->sub_005A52B0(78);
    r_ebx = 8;
    if (*(unsigned char*)(r_eax + 96) & 8) goto L_216;
    r_eax = ((Object*)r_esi)->sub_005A52B0(72);
    if (!(*(unsigned char*)(r_eax + 96) & 8)) {
        if (!local_14) goto L_19C;
        r_eax = ((Object*)local_14)->sub_005CC150(2);
        if ((unsigned char)r_eax) goto L_216;
    }
L_19C:
    r_eax = ((Object*)r_edi)->sub_004F1C80(2);
    if ((unsigned char)r_eax) {
        r_eax = ((Object*)local_10)->sub_00430580(155, 0);
        if (r_eax == 1) goto L_216;
    }
    r_esi = local_8;
    if (r_esi) {
        if (!*(int*)(r_esi + 16)) goto L_1D7;
        r_eax = ((Object*)r_esi)->sub_004F7680();
        if (!((unsigned char)r_eax)) goto L_216;
    }
L_1D7:
    if (local_4) {
        r_eax = ((Object*)local_4)->sub_0055F0B0();
        if (!((unsigned char)r_eax)) goto L_1F5;
        r_eax = ((Object*)r_edi)->sub_004F1C80(1);
        if (!((unsigned char)r_eax)) goto L_216;
    }
L_1F5:
    if (r_esi) {
        ((Object*)r_esi)->sub_004F75F0(1);
    }
    *(bool*)(local_18 + 124) = false;
    r_eax = ((Object*)local_18)->sub_005C3A00(226, 1);
L_216:
    if (*(unsigned char*)(local_18 + 112)) {
        r_eax = ((Object*)local_18)->sub_005C3AA0();
        if ((unsigned char)r_eax) goto L_235;
        r_eax = ((Object*)local_18)->sub_005C3930();
    }
L_235:
    return r_eax;
}

