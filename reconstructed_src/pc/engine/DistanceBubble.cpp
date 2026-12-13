// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DistanceBubble.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DistanceBubble::vfunc_00 (0x005C24B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// DistanceBubble::vfunc_00 (0x005C24B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008287F0[];

class DistanceBubble
{
public:
    virtual void* vfunc_00();
};

void* DistanceBubble::vfunc_00()
{
    return DAT_008287F0;
}

// ============================================================================
// [VERIFIED] DistanceBubble::vfunc_29 (0x005C24C0, 52 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DistanceBubble::vfunc_29 (0x001C25F0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C24C0
// what: 
// tool: the portal's starter code (no AI)

// DistanceBubble::vfunc_29 (0x005C24C0, 52 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007BD914[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005A3870(void);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class DistanceBubble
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
    char m_pad04[0x60];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
};

void DistanceBubble::vfunc_29()
{
    int t2;

    sub_005A3870();
    t2 = m_Field68;
    if (m_Field68) {
        m_Field64 = sub_007027CC(sub_00438F20(t2), 0, (int)DAT_007B8C70, (int)DAT_007BD914, 0);
    }
}

// ============================================================================
// [VERIFIED] DistanceBubble::vfunc_04 (0x005C2500, 52 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base update, then passes this object's flag bit to a linked object.
// ============================================================================
// bin: pc
// va: 0x005C2500
// what: Runs the base update, then passes this object's flag bit to a linked object.
// tool: claude-haiku
struct Obj_005C2500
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
    virtual void v17(bool a);
};

class Class_005C2500
{
public:
    void sub_005C2500(bool a1);
    void sub_005A38A0(bool a1);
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
    virtual void v29();
    char m_pad04[0x5C];
    unsigned char m_Field60;
    char m_pad61[0x3];
    Obj_005C2500* m_Field64;
};

void Class_005C2500::sub_005C2500(bool a1)
{
    sub_005A38A0(a1);
    v29();
    if (m_Field64 != 0) {
        bool bit = ((m_Field60 >> 4) & 1) != 0;
        m_Field64->v17(bit);
    }
}

// ============================================================================
// [VERIFIED] DistanceBubble::vfunc_31 (0x005C2540, 65 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C2540
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// DistanceBubble::vfunc_31 (PC 0x005C2540, 65 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_005C2420();
};

extern "C" int __cdecl sub_0043CE20(int, int);

class DistanceBubble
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
    void sub_005A40D0();
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
    char m_pad50[0x1C];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    int m_Field78; // +0x78
};

void DistanceBubble::vfunc_31()
{
    int r_eax;

    r_eax = sub_0043CE20(24, 7);
    if (r_eax) {
        r_eax = ((Object*)r_eax)->sub_005C2420();
    } else {
        r_eax = 0;
    }
    *(int*)(r_eax + 8) = m_Field6C;
    *(int*)(r_eax + 12) = m_Field70;
    *(int*)(r_eax + 16) = m_Field74;
    *(int*)(r_eax + 20) = m_Field78;
    m_Field4C = r_eax;
    sub_005A40D0();
}

// ============================================================================
// [VERIFIED] DistanceBubble::vfunc_32 (0x005C2590, 90 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Updates the base control and conditionally applies settings to its child.
// ============================================================================
// bin: pc
// va: 0x005C2590
// what: Updates the base control and conditionally applies settings to its child.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match 'sub_005C2590'
struct Sub_005C2590
{
    void sub_00438020();
    void sub_00437FF0(float a, float b, float c);
    void sub_00437FB0(int a, int b, int c);
};

struct Self_005C2590
{
    char pad00[0x60];
    unsigned char m_60;
    char pad61[3];
    Sub_005C2590* m_64;
    char pad68[4];
    float m_6c;
    float m_70;
    float m_74;
    float m_78;
    void sub_005A3910(int a);
};

extern "C" void __fastcall sub_005C2590(Self_005C2590* self, int unused, int arg)
{
    self->sub_005A3910(arg);
    if (self->m_60 & 0x10)
    {
        Sub_005C2590* s = self->m_64;
        if (s != 0)
        {
            self->m_64->sub_00438020();
            self->m_64->sub_00437FF0(self->m_78, 1.0f, self->m_78);
            self->m_64->sub_00437FB0((int)self->m_6c, (int)self->m_70, (int)self->m_74);
        }
    }
}

// ============================================================================
// [VERIFIED] DistanceBubble::vfunc_35 (0x005C2630, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 35: asks sub_001933E0 with (the first argument, 1, 0) and returns whether the answer is non-zero.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C2630.cpp --va 0x005C2630 --bin pc --match 'vfunc_35@DistanceBubble'
// bin: pc
// va: 0x005C2630
// what: Slot 35: asks sub_001933E0 with (the first argument, 1, 0) and returns whether the answer is non-zero.
// how: twin
// unit: byte twin of xb 0x001C26C0 (xb_001C26C0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class DistanceBubble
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
    virtual unsigned char vfunc_35(int a1, int a2, int a3);
    unsigned char sub_005A3AF0(int a1, int a2, int a3);
};

unsigned char DistanceBubble::vfunc_35(int a1, int, int)
{
    return sub_005A3AF0(a1, 1, 0) != 0;
}

// ============================================================================
// [VERIFIED] DistanceBubble::vfunc_30 (0x005C26E0, 148 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Loads the stats for one of four entry kinds into this object and reports whether that kind is enabled.
// ============================================================================
// bin: pc
// va: 0x005C26E0
// what: Loads the stats for one of four entry kinds into this object and reports whether that kind is enabled.
// how: read
// tool: claude-haiku
extern "C" float __cdecl sub_0063F170(int);
extern "C" bool __cdecl sub_0063F180(int);

struct V3_005C26E0 {
    int x;
    int y;
    int z;
};

extern "C" V3_005C26E0* __cdecl sub_0063F140(V3_005C26E0*, int);

class Class_005C26E0
{
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37(bool, int) = 0;
    void sub_005A3A80(int* a1);
    void sub_005C26E0(int* a1);
    char pad[0x68];
    int m_6c;
    int m_70;
    int m_74;
    float m_78;
};

void Class_005C26E0::sub_005C26E0(int* a1)
{
    V3_005C26E0 local;
    int m;
    int kind;
    V3_005C26E0* p;
    bool b;

    this->sub_005A3A80(a1);
    kind = *a1;
    switch (kind) {
    case 0x25: m = 0; break;
    case 0x26: m = 1; break;
    case 0x27: m = 2; break;
    case 0x28: m = 3; break;
    default: return;
    }
    p = sub_0063F140(&local, m);
    m_6c = p->x;
    m_70 = p->y;
    m_74 = p->z;
    m_78 = sub_0063F170(m);
    b = sub_0063F180(m);
    this->v37(b, 0);
}

