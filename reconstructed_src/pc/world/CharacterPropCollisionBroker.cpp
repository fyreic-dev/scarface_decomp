// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/CharacterPropCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterPropCollisionBroker::vfunc_01 (0x004278E0, 508 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves supported inputs to actors, conditionally notifies them, and triggers type-specific state updates or component-based direction changes.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004278E0.cpp --va 0x004278E0 --bin pc --match sub_004278E0
// bin: pc
// what: Resolves supported inputs to actors, conditionally notifies them, and triggers type-specific state updates or component-based direction changes.
// va: 0x004278E0
// tool: floor-recovery
// how: read

struct P { bool sub_004019A0(); bool sub_00572BB0(int); };
struct Input { char pad[35]; unsigned char kind; bool sub_00420210(); };
struct Info { char p0[12]; int id; char pc[352]; unsigned char flags; };
struct Part { int sub_004ACDE0(int,float); };
struct Actor {
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();
virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();
virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();
virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();
virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();
virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual void v57();virtual void v58();virtual void v59();
virtual void v60();virtual void v61();
virtual void vf8(int,int);
 char p4[188]; int type; int pc4; Part* part; char pcc[93]; unsigned char flags;
 void sub_0060A880(float,int); void sub_0060A4F0();
 int getType() const { return type; }
};
struct Global { char pad[16]; int obj; int getObj() const { return obj; } };
extern "C" Global* DAT_00825A78;
extern "C" char DAT_00732D4C[],DAT_00732D40[],DAT_00732D30[],DAT_00732D34[];
extern "C" Actor* sub_00609C40(Input*,int,bool*,int);
extern "C" void sub_00427290(P*,Actor*);
int sub_006DC190(const char*,int);
extern "C" Info* sub_00443A00(int);
extern "C" int sub_004C0CE0(int);
extern "C" void sub_00492520(Actor*,int,const char*,const char*,int);
void __stdcall sub_004278E0(P* p,Input* in,int x) {
 if(!in || !p)return;
 bool b=false;
 unsigned k=in->kind&15;
 if(k!=1 && k!=2)return;
 Actor* a=sub_00609C40(in,1,&b,0x820);
 if(in->sub_00420210()) {
  if(!a || (a->flags&128))return;
  if(p->sub_004019A0()) {
   sub_00427290(p,a);
   static int DAT_00806924=sub_006DC190(DAT_00732D4C,0);
   static int DAT_00806920=sub_006DC190(DAT_00732D40,0);
   int id=sub_00443A00(a->type)->id;
   if(id==DAT_00806924 || id==DAT_00806920) {
    sub_00492520(a,3,DAT_00732D34,DAT_00732D30,sub_004C0CE0(DAT_00825A78->getObj()));
    a->vf8(0,1);
    a->sub_0060A880(10000.0f,0);
    return;
   }
  }
  if((sub_00443A00(a->type)->flags&32) && a->part) {
   if(p->sub_00572BB0(a->part->sub_004ACDE0(x,5.0f)))a->sub_0060A4F0();
  }
 } else {
  if(a && p->sub_004019A0())sub_00427290(p,a);
 }
}

