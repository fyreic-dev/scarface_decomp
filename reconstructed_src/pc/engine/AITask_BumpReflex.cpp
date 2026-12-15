// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_BumpReflex.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_BumpReflex::vfunc_49 (0x0052FCA0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_BumpReflex::vfunc_49 (0x00123460), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpReflex::vfunc_49 (0x0052FCA0, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00401460(int, int);
};

class AITask_BumpReflex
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
};

void AITask_BumpReflex::vfunc_49()
{
    ((Object*)(int)this + 192)->sub_00401460(8000, 12000);
}

// ============================================================================
// [VERIFIED] AITask_BumpReflex::vfunc_47 (0x0052FE10, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpReflex::vfunc_47 (0x0052FE10, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052FCC0(void);

class AITask_BumpReflex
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
};

void AITask_BumpReflex::vfunc_47()
{
    sub_0052FCC0();
}

// ============================================================================
// [VERIFIED] AITask_BumpReflex::vfunc_48 (0x0052FE20, 317 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Builds a named stimulus action combined with a condition wait, delay, and follow-up stimulus, then submits the composed action.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0052FE20.cpp --va 0x0052FE20 --bin pc --match sub_0052FE20@Self
// bin: pc
// what: Builds a named stimulus action combined with a condition wait, delay, and follow-up stimulus, then submits the composed action.
// va: 0x0052FE20
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00743064[],DAT_00743054[];
struct Class_006EBBD0{char data[12];~Class_006EBBD0();};
typedef Class_006EBBD0 Str;
struct Root{Str first;int c;Str second;char pad[12];int flag;};
extern "C" Root sub_0049BB10(const char*) throw(...);
struct Ctx{char p[16];int f10;};
struct Part{int sub_0050C210();int sub_0050C1F0(int);};
struct H{int v;H(){}H(const H&h):v(h.v){}~H(){}};
struct Owner{
 int sub_0052B210(Root*,const char*,int,int);int sub_00529EB0();int sub_00529590(int,int);
 int sub_0052A840(H);int sub_00529BE0(int);int sub_00529C70(int,int);int sub_00529600(int,int,int);int sub_005296A0(int,int,int);int sub_00529F10(int,float,int);
};
extern "C" H sub_0052E8D0(Ctx*,int,float);
extern "C" float sub_005709E0();
struct Self{
 char pad[0x5c];Part part; Ctx* sub_0050D6B0();int sub_0052FE20(Owner*);int compute(Owner*,int);
};
__forceinline int Self::compute(Owner*owner,int r){
 int a=owner->sub_0052A840(sub_0052E8D0(sub_0050D6B0(),part.sub_0050C210(),0.15f));
 int b=owner->sub_00529BE0(200);
 int c=sub_0050D6B0()->f10;
 int d=owner->sub_00529C70(c,part.sub_0050C1F0(23));
 int e=owner->sub_00529600(a,b,d);
 return owner->sub_005296A0(r,e,2);
}
int Self::sub_0052FE20(Owner*owner){
 Part*p=&part;
 Root name=sub_0049BB10(DAT_00743064);
 name.flag=1;
 int n=owner->sub_0052B210(&name,DAT_00743054,100,1);
 int r=owner->sub_00529590(n,owner->sub_00529EB0());
 return owner->sub_00529F10(p->sub_0050C210(),sub_005709E0(),compute(owner,r));
}

// ============================================================================
// [VERIFIED] AITask_BumpReflex::vfunc_00 (0x0052FFF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpReflex::vfunc_00 (0x0052FFF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823EFC[];

class AITask_BumpReflex
{
public:
    virtual void* vfunc_00();
};

void* AITask_BumpReflex::vfunc_00()
{
    return DAT_00823EFC;
}

// ============================================================================
// [VERIFIED] AITask_BumpReflex::vfunc_01 (0x00530000, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpReflex::vfunc_01 (0x00530000, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00530020(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_BumpReflex
{
public:
    virtual void vfunc_00();
    virtual AITask_BumpReflex* vfunc_01(int a1);
};

AITask_BumpReflex* AITask_BumpReflex::vfunc_01(int a1)
{
    sub_00530020();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

