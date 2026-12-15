// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageOptionsItem.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageOptions::PauseMenuPageOptionsItem::vfunc_05 (0x005E4360, 340 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates an option entry and its label and value controls from configuration, with special value-text handling for display resolution.
// ============================================================================
// bin: pc
// va: 0x005E4360
// what: Updates an option entry and its label and value controls from configuration, with special value-text handling for display resolution.
// tool: gpt-6-astra
// how: read

struct Flag{bool value;};
struct Ent { char pad[8]; const char* name; void sub_005C4510(Flag); };
extern "C" {
const char* __cdecl sub_00491A70(const char* a, const char* b);
bool __cdecl IsNonEmptyNonExcludedName(const char* s);

extern char DAT_00758E38[];
extern char DAT_00758E18[];
extern char DAT_00758DFC[];
extern char DAT_00758DD8[];
extern char DAT_00758DBC[];
extern char DAT_00758D98[];
extern char DAT_00758D74[];
int __cdecl strcmp(const char*,const char*);
}


struct UI {virtual void v0();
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
virtual void v17(Flag);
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
virtual void v33(int,unsigned);
virtual void v34(unsigned*,unsigned*);
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39(const char*,int,int);};
struct Owner {char pad[0x34];UI* a;UI* b;void sub_005E4360(Ent*);};
void Owner::sub_005E4360(Ent* e){
const char* name=e->name;
Flag n1={IsNonEmptyNonExcludedName(sub_00491A70(DAT_00758E38,name))};
e->sub_005C4510(n1);
bool n2=IsNonEmptyNonExcludedName(sub_00491A70(DAT_00758E18,name));
const char* s3=sub_00491A70(DAT_00758DFC,name);
bool cmp=strcmp(s3,"[PAUSE_OPTIONS_DISPLAY_RESOLUTION]")==0;
if(a){
unsigned x=0,y=0;
a->v34(&x,&y);
a->v33(n2?230:210,y);
a->v39(s3,0,0);
}
bool n3=IsNonEmptyNonExcludedName(sub_00491A70(DAT_00758DBC,name));
Flag n4={IsNonEmptyNonExcludedName(sub_00491A70(DAT_00758D98,name))};
const char* s6=sub_00491A70(DAT_00758D74,name);
if(b){
b->v17(n4);
if(n3) b->v39(s6,0,1);
else if(cmp) b->v39(s6,0,1);
else b->v39(s6,0,0);
}
}

