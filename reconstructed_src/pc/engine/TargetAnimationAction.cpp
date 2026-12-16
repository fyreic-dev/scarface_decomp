// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TargetAnimationAction.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TargetAnimationAction::vfunc_04 (0x0041ABF0, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably checks a linked object's state through two levels of virtual calls and returns the result.
// ============================================================================
// bin: pc
// va: 0x0041ABF0
// what: Probably checks a linked object's state through two levels of virtual calls and returns the result.
// tool: claude-haiku
extern "C" bool __fastcall sub_0041F610(void* self);

class Class_0041ABF0 {
public:
    bool sub_0041ABF0();
    char pad0[8];
    void* p8;
    char pad1[8];
    void* p14;
};

bool Class_0041ABF0::sub_0041ABF0()
{
    if (sub_0041F610(p8)) {
        if (p14 != 0) {
            void* r = ((void* (__fastcall*)(void*))((*(void***)p14)[0x30 / 4]))(p14);
            if (r != 0)
                return ((bool (__fastcall*)(void*))((*(void***)r)[0x60 / 4]))(r);
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] TargetAnimationAction::vfunc_08 (0x0041AC20, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041AC20.cpp --va 0x0041AC20 --bin pc --match 'vfunc_08@TargetAnimationAction@@|vfunc_08@TargetAnimationAction@'
// bin: pc
// va: 0x0041AC20
// unit: byte twin of xb 0x000E6710 (TargetAnimationAction::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as TargetAnimationAction::vfunc_07 (Proto 0x000D42D0), which was matched first;
// its addresses and names were swapped for this function's.
// TargetAnimationAction::vfunc_08 (Proto 0x000E6710, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    bool sub_0041F610();
};

struct Field0C
{
    void sub_0040AA80();
};

struct Field14
{
    void sub_0066BEE0(int, int);
};

class TargetAnimationAction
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
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    Field0C* m_Field0C; // +0x0C
    char m_pad10[0x4];
    Field14* m_Field14; // +0x14
};

void TargetAnimationAction::vfunc_08()
{
    m_Field14->sub_0066BEE0(0, 0);
    if (m_Field08->sub_0041F610()) {
        m_Field0C->sub_0040AA80();
        return;
    }
}

// ============================================================================
// [VERIFIED] TargetAnimationAction::vfunc_06 (0x0041AC50, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041AC50.cpp --va 0x0041AC50 --bin pc --match 'vfunc_06@TargetAnimationAction@@|vfunc_06@TargetAnimationAction@'
// bin: pc
// va: 0x0041AC50
// unit: byte twin of xb 0x000E6740 (TargetAnimationAction::vfunc_06): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// TargetAnimationAction::vfunc_06 (0x000E6740, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field18
{
    void sub_0041B430();
};

class TargetAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    char m_pad04[0x14];
    Field18* m_Field18; // +0x18
};

void TargetAnimationAction::vfunc_06()
{
    m_Field18->sub_0041B430();
}

// ============================================================================
// [VERIFIED] TargetAnimationAction::vfunc_03 (0x0041B100, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TargetAnimationAction::vfunc_03 (0x0041B100, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041ACF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class TargetAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual TargetAnimationAction* vfunc_03(int a1);
};

TargetAnimationAction* TargetAnimationAction::vfunc_03(int a1)
{
    sub_0041ACF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TargetAnimationAction::vfunc_07 (0x0041B1A0, 277 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Retains and initializes a linked object, sets its flags, and registers and retains a new helper, returning false if required links are absent.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041B1A0.cpp --va 0x0041B1A0 --bin pc --match sub_0041B1A0@Self
// bin: pc
// what: Retains and initializes a linked object, sets its flags, and registers and retains a new helper, returning false if required links are absent.
// va: 0x0041B1A0
// tool: floor-recovery
// how: read

extern "C" void* sub_0041B2C0(unsigned);
extern "C" int DAT_007FD2D8;

void operator delete(void*);
struct V{
 virtual void v0(); virtual void v1();
 virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
 virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12();
 void sub_0066BEE0(int,int);
 void sub_00668780(int);
};
struct Ref { V* p; Ref& operator=(V* r){if(r)r->v0();if(p)p->v1();p=r;return *this;} V* operator->()const{return p;} };
struct B;
struct Class_0041B300 : V { static __forceinline void* operator new(unsigned n) throw() { return sub_0041B2C0(n); } static void operator delete(void*); };
struct Class_0041B350 : public Class_0041B300 { char pad[0xa8-4]; Class_0041B350(B*); };
struct A{ A* f0; int f4; V* f8; int fc; V*f10;};
struct B{ char pad[12];A*fc;};
struct E{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();
 virtual void v4();virtual void v5();virtual void v6();virtual void v7();
 virtual void v8();virtual void v9();virtual void v10();virtual void v11();
 virtual void v12();virtual void v13();virtual void v14();virtual void v15();
 virtual void v16();virtual void v17();virtual void v18();virtual void v19();
 virtual void v20();virtual void v21();virtual void v22();virtual void v23();
 virtual void v24();virtual void v25();virtual void v26();virtual int v27(V*);
 bool sub_0041F630(); bool sub_0041F610();
};
struct Self{int f0,f4;E*f8;B*fc;int f10;Ref f14;Ref f18;
 bool sub_0041B1A0(int);void sub_0041B120(int);
};
bool Self::sub_0041B1A0(int){
 B*b=fc;
 if(!b->fc)goto fail;
 V*c=b->fc->f10;
 if(!c)goto fail;
 f14=c;
 f14->v12();
 if(f8->sub_0041F630()&&!f8->sub_0041F610())f14->sub_0066BEE0(1,0);
 else f14->sub_0066BEE0(0,0);
 A*a=b->fc->f0;
 if(!a){fail:return false;}
 V*aa=a->f8;
 aa->sub_00668780(DAT_007FD2D8);
 Class_0041B350*d=new Class_0041B350(b);
 sub_0041B120(f8->v27(d));
 f18=d;
 return true;
}

