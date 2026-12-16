// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDHeatMeter.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 10 of 11 functions matched (90.91%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_00 (0x005C6BF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDHeatMeter::vfunc_00 (0x005C6BF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829244[];

class HUDHeatMeter
{
public:
    virtual void* vfunc_00();
};

void* HUDHeatMeter::vfunc_00()
{
    return DAT_00829244;
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_29 (0x005C6C00, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDHeatMeter::vfunc_29 (0x005C6C00, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C6260(void);

class HUDHeatMeter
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

void HUDHeatMeter::vfunc_29()
{
    sub_005C6260();
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_59 (0x005C6C10, 339 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates and configures an object, resolves a related object, and allocates a helper using its alpha and fixed range settings.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6C10.cpp --va 0x005C6C10 --bin pc --match sub_005C6C10@Owner
// bin: pc
// what: Creates and configures an object, resolves a related object, and allocates a helper using its alpha and fixed range settings.
// va: 0x005C6C10
// tool: floor-recovery
// how: read

struct Class_005A2390;
struct Cfg40 { Class_005A2390* obj;int a;float half;int low,high,alpha;float x,y,z,w; };
struct Class_005A2390;
struct Raw { Class_005A2390* Class_005A2390(); };
struct Class_005A2390 {
 Class_005A2390();
 char pad[32];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void f9(int a);
    virtual void f10(int a);
    virtual void f11(int a, int b, int c);
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual void f39(void* b);
};
struct Class_005DAF90 { char bytes[64];Class_005DAF90(Cfg40); };
extern "C" void* __cdecl OperatorNew(unsigned int n);
extern "C" void __cdecl OperatorDelete(void* p);
extern "C" char DAT_007BD914;
extern char DAT_007B8C70;
int __cdecl sub_00438F20(int a);
Class_005A2390* __cdecl sub_007027CC(void* a, int b, char* c, char* d, int e);
struct Owner {
    char pad[0x68];
    Class_005A2390* o68;
    int i6c;
    char pad2[0x18];
    int i88;
    int i8c;
    int i90;
    int i94;
    Class_005A2390* p98;
    void* p9c;
    void sub_005C6C10();
};

inline void* operator new(unsigned n){return OperatorNew(n);}
inline void operator delete(void* p){OperatorDelete(p);}
void Owner::sub_005C6C10() {
 Class_005A2390* p=new Class_005A2390;
 p->f9(i6c);p->f10(i88);p->f11(i8c,i90,i94);
 o68=p;
 p98=sub_007027CC((void*)sub_00438F20(i6c),0,&DAT_007B8C70,&DAT_007BD914,0);
 Cfg40 cfg;cfg.a=0;
 unsigned char alpha;
 p98->f39(&alpha);
 cfg.obj=p98;cfg.half=.5f;cfg.low=alpha-50;cfg.high=255;cfg.alpha=alpha;
 cfg.x=0;cfg.y=0;cfg.z=0;cfg.w=1;
 p9c=new Class_005DAF90(cfg);
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_62 (0x005C6D90, 62 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C6D90
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// HUDHeatMeter::vfunc_62 (PC 0x005C6D90, 62 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int);
    virtual float vfunc_03();
};

class HUDHeatMeter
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    char m_pad04[0x64];
    int m_Field68; // +0x68
    char m_pad6C[0x30];
    int m_Field9C; // +0x9C
    bool m_FieldA0; // +0xA0
    char m_padA1[0x3];
    float m_FieldA4; // +0xA4
};

void HUDHeatMeter::vfunc_62()
{
    int r_ecx;
    float t1;

    r_ecx = (int)this;
    r_ecx = m_Field68;
    t1 = ((Object*)r_ecx)->vfunc_03();
    r_ecx = m_Field9C;
    if (t1 >= m_FieldA4) {
        m_FieldA0 = true;
        ((Object*)r_ecx)->vfunc_02(0);
        return;
    }
    m_FieldA0 = false;
    ((Object*)r_ecx)->vfunc_02(1);
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_35 (0x005C6DD0, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks 0x1933E0 of the same object with its first two arguments and 0 and returns its true/false answer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6DD0.cpp --va 0x005C6DD0 --bin pc --match 'vfunc_35@HUDHeatMeter@'
// bin: pc
// va: 0x005C6DD0
// what: Asks 0x1933E0 of the same object with its first two arguments and 0 and returns its true/false answer.
// how: twin
// unit: byte twin of xb 0x001996C0 (xb_001996C0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class HUDHeatMeter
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
    virtual bool vfunc_35(int a1, int a2, int a3);
    bool sub_005A3AF0(int a1, int a2, int a3);
};

bool HUDHeatMeter::vfunc_35(int a1, int a2, int a3)
{
    if (sub_005A3AF0(a1, a2, 0)) {
        return true;
    }
    return false;
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_36 (0x005C6DF0, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTrackable::vfunc_37 (0x001A2BA0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C6DF0
// what: Calls sub_005A42F0(a1, 0) on this trackable HUD element and returns whether the result is non-zero.
// tool: Gemini 4 Neon

class HUDHeatMeter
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
    virtual unsigned char vfunc_36(int a1, int);
    unsigned char sub_005A42F0(int a1, int a2);
};

unsigned char HUDHeatMeter::vfunc_36(int a1, int)
{
    return sub_005A42F0(a1, 0) != 0;
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_44 (0x005C6E10, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDHeatMeter::vfunc_44 (0x00199700), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C6E10
// what: Returns true if an earlier check succeeds; otherwise saves a value read from a linked object and calls one of its own methods.
// tool: c2scope il2c_lift + tidy64 (programs, no AI), run by Claude Opus 5.5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual double Unk_05();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual int Unk_3E();
};

struct C_005c6330 { int sub_005C6330(unsigned int); };

extern "C" bool __fastcall sub_005C6E10(char* value, int unused, int unused2)
{
    if ((unsigned char)(int)((C_005c6330*)(int)value)->sub_005C6330((unsigned int)0) != 0) {
        return (bool)true;
    }
    *(float*)((char*)(int)value + 0xa4) = (float)((VObject*)*(int*)((char*)(int)value + 0x68))->Unk_05();
    ((VObject2*)(int)value)->Unk_3E();
    return (bool)false;
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_37 (0x005C6E50, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6E50.cpp --va 0x005C6E50 --bin pc --match 'vfunc_37@HUDHeatMeter@@|vfunc_37@HUDHeatMeter@'
// bin: pc
// va: 0x005C6E50
// unit: same source as xb 0x00199740 (HUDHeatMeter::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// HUDHeatMeter::vfunc_37 (0x00199740, 47 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class HUDHeatMeter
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
    virtual bool vfunc_37(int a1, int a2);
    bool sub_005C6420(int, int);
    char m_pad04[0xAC];
    float m_FieldB0; // +0xB0
};

bool HUDHeatMeter::vfunc_37(int a1, int a2)
{
    if (sub_005C6420(a1, a2)) {
        return true;
    }
    m_FieldB0 = 0.0f;
    return false;
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_60 (0x005C6E80, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6E80.cpp --va 0x005C6E80 --bin pc --match 'vfunc_60@HUDHeatMeter@@|vfunc_60@HUDHeatMeter@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C6E80
// unit: same source as xb 0x00199770 (HUDHeatMeter::vfunc_60): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// HUDHeatMeter::vfunc_60 (0x00199770, 61 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

class HUDHeatMeter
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
    virtual void vfunc_37(int, int);
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60(int a1, bool a2);
    virtual void vfunc_61();
    virtual void vfunc_62();
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x7];
    Field68* m_Field68; // +0x68
};

void HUDHeatMeter::vfunc_60(int a1, bool a2)
{
    m_Field68->vfunc_01(a1);
    m_Field60 = (unsigned char)(m_Field60 | 1);
    if (!a2) {
        vfunc_37(1, 0);
    }
    vfunc_62();
}

// ============================================================================
// [VERIFIED] HUDHeatMeter::vfunc_01 (0x005C8260, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDHeatMeter::vfunc_01 (0x005C8260, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C6BB0(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDHeatMeter
{
public:
    virtual void vfunc_00();
    virtual HUDHeatMeter* vfunc_01(int a1);
};

HUDHeatMeter* HUDHeatMeter::vfunc_01(int a1)
{
    sub_005C6BB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

