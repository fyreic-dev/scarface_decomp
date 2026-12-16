// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDFrontMeter.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_00 (0x005C6EE0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDFrontMeter::vfunc_00 (0x005C6EE0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082929C[];

class HUDFrontMeter
{
public:
    virtual void* vfunc_00();
};

void* HUDFrontMeter::vfunc_00()
{
    return DAT_0082929C;
}

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_59 (0x005C6EF0, 157 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C6EF0
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// sub_005C6EF0 (PC 0x005C6EF0, 157 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Object
{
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
    virtual void vfunc_10(int);
    virtual void vfunc_11(int, int, int);
    virtual void vfunc_12(int, int);
    void sub_00703300(int);
};

class Class_005A24A0
{
public:
    Class_005A24A0();
    char m_pad00[0x2C];
};

class Class_005C6EF0
{
public:
    void sub_005C6EF0();
    char m_pad00[0x68];
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    char m_pad70[0x18];
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
    int m_Field90; // +0x90
    int m_Field94; // +0x94
};

void Class_005C6EF0::sub_005C6EF0()
{
    int r_esi;

    r_esi = (int)(new Class_005A24A0());
    ((Object*)r_esi)->vfunc_12(m_Field6C, 0);
    ((Object*)r_esi)->sub_00703300(0);
    ((Object*)r_esi)->vfunc_10(m_Field88);
    ((Object*)r_esi)->vfunc_11(m_Field8C, m_Field90, m_Field94);
    m_Field68 = r_esi;
}

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_35 (0x005C6F90, 198 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Attempts a state change and, on failure, registers or removes two fixed notifications and conditionally updates a virtual flag.
// ============================================================================
// bin: pc
// va: 0x005C6F90
// what: Attempts a state change and, on failure, registers or removes two fixed notifications and conditionally updates a virtual flag.
// tool: gpt-6.1-sol
// how: read

extern "C" void* __cdecl sub_00430570();

class Obj_005C6F90
{
public:
    void sub_00430920(int, void*, int);
    int sub_00430580(int, int);
    void sub_004309D0(int, void*);
};

class Class_005C6F90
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
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36(int, int);
    bool sub_005A3AF0(int, int, int);
    bool sub_005C6F90(int a1, int a2, int a3);
    char m_pad04[0x60];
    int m_Field64; // +0x64
};

bool Class_005C6F90::sub_005C6F90(int a1, int a2, int a3)
{
    if (sub_005A3AF0(a1, 0, 0)) {
        return true;
    }
    if ((unsigned char)a1) {
        Obj_005C6F90* o = (Obj_005C6F90*)sub_00430570();
        o->sub_00430920(0x89, this ? (void*)&m_Field64 : 0, 0);
        o->sub_00430920(0xe0, this ? (void*)&m_Field64 : 0, 0);
        if (o->sub_00430580(0x89, 0) > 0) {
            vfunc_36(1, 1);
            return false;
        }
    } else {
        ((Obj_005C6F90*)sub_00430570())->sub_004309D0(0x89, this ? (void*)&m_Field64 : 0);
        ((Obj_005C6F90*)sub_00430570())->sub_004309D0(0xe0, this ? (void*)&m_Field64 : 0);
    }
    return false;
}

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_44 (0x005C7060, 53 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDFrontMeter::vfunc_44 (0x001998F0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C7060
// what: Front meter HUD: returns true without showing when a stored game value (entry 137) is zero, otherwise tries to show it.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00430570 { int sub_00430570(unsigned int, unsigned int); };
struct C_00430580 { int sub_00430580(); };
struct C_005c6330 { int sub_005C6330(unsigned int); };

extern "C" bool __fastcall sub_005C7060(char* value, int unused, int value2)
{
    bool result;
    int ptr = (int)((C_00430570*)(int)value)->sub_00430570((unsigned int)137, (unsigned int)0);
    int ptr2 = ptr;
    int value3 = (int)((C_00430580*)ptr2)->sub_00430580();
    if (value3 == 0) {
        result = true;
        return result;
    }
    int value4 = (int)((C_005c6330*)(int)value)->sub_005C6330((unsigned int)value2);
    bool result2 = (unsigned char)value4 != 0;
    return result2;
}

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_45 (0x005C70A0, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDFrontMeter::vfunc_45 (0x00199930), which was matched first;
// its addresses and names were swapped for this function's.
// HUDFrontMeter::vfunc_45 (0x005C70A0, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0075427C[];
extern "C" void __cdecl sub_004A4500(int);
extern "C" bool __stdcall sub_005C63C0(int);

class HUDFrontMeter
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
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool vfunc_45(int a1);
};

bool HUDFrontMeter::vfunc_45(int a1)
{
    if (sub_005C63C0(a1)) {
        return true;
    }
    sub_004A4500((int)DAT_0075427C);
    return false;
}

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_00 (0x005C70D0, 98 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles two specific command codes by playing a sound or setting a state, and passes other codes to the base handler.
// ============================================================================
// bin: pc
// va: 0x005C70D0
// what: Handles two specific command codes by playing a sound or setting a state, and passes other codes to the base handler.
// how: read
// tool: gemini-4 (high effort)
struct Obj_005C70D0
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void v36(bool a, int b);
};

struct Arg_005C70D0
{
    char m_pad00[0x8];
    int m_Field08;
};

extern "C" char DAT_0075427C[];
extern "C" char DAT_00754288[];
extern "C" void __cdecl sub_004A4500(const char*);

class Class_005C70D0
{
public:
    void sub_005C70D0(int a1, Arg_005C70D0* a2);
    void sub_005C6480(int a1, Arg_005C70D0* a2);
};

void Class_005C70D0::sub_005C70D0(int a1, Arg_005C70D0* a2)
{
    if (a1 == 0x89) {
        Obj_005C70D0* o = (Obj_005C70D0*)((char*)this - 0x64);
        o->v36(a2->m_Field08 > 0, 1);
        return;
    }
    if (a1 == 0xe0) {
        if (a2->m_Field08 > 0) {
            sub_004A4500(DAT_00754288);
        } else {
            sub_004A4500(DAT_0075427C);
        }
        return;
    }
    sub_005C6480(a1, a2);
}

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_60 (0x005C7140, 249 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the input or zero to one of two methods, marks state changed, updates an optional object, and invokes threshold-dependent actions.
// ============================================================================
// bin: pc
// va: 0x005C7140
// what: Passes the input or zero to one of two methods, marks state changed, updates an optional object, and invokes threshold-dependent actions.
// tool: gemini-4 (high effort)
// how: read

extern "C" float DAT_0072F994;
extern "C" float DAT_007495EC;
extern "C" char DAT_00754298[];
extern "C" char DAT_00754288[];
extern "C" char DAT_0075427C[];
extern "C" void __cdecl sub_004A4500(const char*);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(const char*);
namespace Con { const char* __cdecl evaluate(const char*, int, int, int, int); }

struct VT {
    virtual void v0();
    virtual void v1(int);
    virtual void v2(int);
    virtual float v3();
    virtual void v4();
    virtual float v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32(int);
};

class Class_005C7140 {
public:
    void sub_005C7140(float f, bool b);
    char m_pad00[0x60];
    unsigned char m_60;
    char m_pad61[0x7];
    VT* m_68;
    char m_pad6C[0x4];
    VT* m_70;
};

void Class_005C7140::sub_005C7140(float f, bool b)
{
    VT* O = m_70;
    if (f >= DAT_0072F994) {
        if (O) O->v32(0xff);
        int bits = *(int*)&f;
        if (b) m_68->v2(bits); else m_68->v1(bits);
        m_60 |= 1;
        if (m_68->v3() > DAT_0072F994) {
            float s = m_68->v3() / m_68->v5();
            if (s <= DAT_007495EC) {
                const char* nm = Con::evaluate(DAT_00754298, 0, 0, 0, -1);
                if (IsNonEmptyNonExcludedName(nm))
                    sub_004A4500(DAT_00754288);
            }
        }
    } else {
        if (O) O->v32(0x78);
        if (b) m_68->v2(0); else m_68->v1(0);
        m_60 |= 1;
        sub_004A4500(DAT_0075427C);
    }
}

// ============================================================================
// [VERIFIED] HUDFrontMeter::vfunc_01 (0x005C82B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDFrontMeter::vfunc_01 (0x005C82B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C6EC0(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDFrontMeter
{
public:
    virtual void vfunc_00();
    virtual HUDFrontMeter* vfunc_01(int a1);
};

HUDFrontMeter* HUDFrontMeter::vfunc_01(int a1)
{
    sub_005C6EC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

