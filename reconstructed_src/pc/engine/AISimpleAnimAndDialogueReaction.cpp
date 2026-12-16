// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AISimpleAnimAndDialogueReaction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AISimpleAnimAndDialogueReaction::vfunc_49 (0x00535F10, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00535F10.cpp --va 0x00535F10 --bin pc --match 'vfunc_49@AISimpleAnimAndDialogueReaction@@|vfunc_49@AISimpleAnimAndDialogueReaction@'
// bin: pc
// va: 0x00535F10
// unit: byte twin of xb 0x00128A30 (AISimpleAnimAndDialogueReaction::vfunc_49): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AISimpleAnimAndDialogueReaction::vfunc_46 (Proto 0x0010CE00), which was matched first;
// its addresses and names were swapped for this function's.
// AISimpleAnimAndDialogueReaction::vfunc_49 (Proto 0x00128A30, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AISimpleAnimAndDialogueReaction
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
    char m_pad04[0xA8];
    int m_FieldAC; // +0xAC
};

void AISimpleAnimAndDialogueReaction::vfunc_49()
{
    m_FieldAC = 1;
}

// ============================================================================
// [VERIFIED] AISimpleAnimAndDialogueReaction::vfunc_48 (0x00536290, 513 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Combines a field-based value, optional sound wait and virtual action with a configured stimulus action, then returns the wrapped result.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00536290.cpp --va 0x00536290 --bin pc --match sub_00536290@Obj
// bin: pc
// what: Combines a field-based value, optional sound wait and virtual action with a configured stimulus action, then returns the wrapped result.
// va: 0x00536290
// tool: floor-recovery
// how: read

struct Class_006EBBD0 {
 char data[12]; Class_006EBBD0(){} 
 void sub_006EB7A0(const char*,int);
 void sub_006EBBD0();
 Class_006EBBD0(const char*p,int n){sub_006EB7A0(p,n);}
 ~Class_006EBBD0(){sub_006EBBD0();}
 Class_006EBBD0& sub_006EB9D0(const Class_006EBBD0&);
};
struct Pack;
extern "C" void sub_0049BBA0(Pack*,const char*);
struct Pack { Class_006EBBD0 name; int f; Class_006EBBD0 arg; int a,b,c,enabled; Pack(const char* s){sub_0049BBA0(this,s);} };
struct Context { int value; int pad[3]; int zero; void sub_004015D0(); Context(int v):value(v),zero(0){sub_004015D0();} };
struct RefObj { virtual void add(); virtual void release(); };
struct Ref { RefObj* p; Ref(RefObj*x):p(0){assign(x);} Ref(const Ref&r):p(0){assign(r.p);} ~Ref(){if(p)p->release();} void assign(RefObj*x){if(x)x->add();if(p)p->release();p=x;} };
Ref sub_0052E790(void*);
struct Dest {
 int sub_0052ACD0(const Context&,float);
 int sub_0052A840(Ref);
 int sub_00529590(int,int);
 int sub_0052B210(Pack*,const char*,int,int);
 int sub_00529F10(const Context&,float,int);
};
struct Field { int sub_0050C1F0(); };
struct Obj {
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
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
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39();
virtual void v40();
virtual void v41();
virtual void v42();
virtual void v43();
virtual void v44();
virtual void v45();
virtual void v46();
virtual void v47();
virtual void v48();
virtual void v49();
virtual void v50();
virtual void v51();
virtual int vd0(Dest*);
virtual void v53();
virtual const char* vd8();
virtual int vdc();
virtual int ve0();
virtual int ve4();
virtual void v58();
virtual bool vec();
virtual unsigned char vf0();
char pad[88]; Field field;
 int sub_00536290(Dest*);
};
extern "C" void* DAT_00825A78;
extern "C" char DAT_007444B4[],DAT_00824B9C[],DAT_00743054[];
extern "C" float DAT_0072F3C8, DAT_00763FFC;
float sub_004920E0(const char*,int);
extern "C" double cos(double);
extern "C" float sub_005709E0();
int Obj::sub_00536290(Dest* d) {
 int id=field.sub_0050C1F0();
 static float DAT_00824BD8=DAT_00763FFC-(float)cos(sub_004920E0(DAT_007444B4,0)*DAT_0072F3C8);
 int r=d->sub_0052ACD0(Context(id),DAT_00824BD8);
 if(vec())r=d->sub_00529590(r,d->sub_0052A840(sub_0052E790(DAT_00825A78)));
 int t=vd0(d);
 if(t)r=d->sub_00529590(r,t);
 Pack p(DAT_00824B9C);
 p.enabled=1;
 const char* text=vd8();
 p.arg.sub_006EB9D0(Class_006EBBD0(text,1));
 p.a=vdc();p.b=ve0();p.c=ve4();
 r=d->sub_00529590(r,d->sub_0052B210(&p,DAT_00743054,0x7c6,vf0()?1:0));
 return d->sub_00529F10(Context(id),sub_005709E0(),r);
}

// ============================================================================
// [VERIFIED] AISimpleAnimAndDialogueReaction::vfunc_01 (0x00536B90, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AISimpleAnimAndDialogueReaction::vfunc_01 (0x00536B90, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00536990(void);
extern "C" void __cdecl sub_0043CE70(int);

class AISimpleAnimAndDialogueReaction
{
public:
    virtual void vfunc_00();
    virtual AISimpleAnimAndDialogueReaction* vfunc_01(int a1);
};

AISimpleAnimAndDialogueReaction* AISimpleAnimAndDialogueReaction::vfunc_01(int a1)
{
    sub_00536990();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

