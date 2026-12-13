// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageKeyboardConfigItem.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageKeyboardConfig::PauseMenuPageKeyboardConfigItem::vfunc_05 (0x005E39C0, 281 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries settings by ID and enables or disables related controls.
// ============================================================================
// bin: pc
// va: 0x005E39C0
// what: Queries settings by ID and enables or disables related controls.
// how: read
// tool: gpt-6.1-sol
extern "C" {
extern char DAT_007589E8[], DAT_007589C0[], DAT_0075899C[], DAT_00758978[], DAT_0075894C[];
const char* __cdecl sub_00491A70(const char*, int);
bool __cdecl IsNonEmptyNonExcludedName(const char*);
}
union Flag { bool b; int word; };
struct Arg { int pad[2]; int id; void sub_005C4510(Flag); };
struct Widget {
virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
virtual void v16(); virtual void enable(int);
virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
virtual void v30(); virtual void v31(); virtual void v32();
virtual void size(int,int); virtual void get(int*,int*);
virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
virtual void text(const char*,int,int);
};
struct Obj { char pad[0x34]; Widget* a; Widget* b; Widget* c; Widget* d; void sub_005E39C0(Arg*); };
void Obj::sub_005E39C0(Arg* arg) {
int id=arg->id;
Flag flag; flag.b=IsNonEmptyNonExcludedName(sub_00491A70(DAT_007589E8,id));
arg->sub_005C4510(flag);
bool active=IsNonEmptyNonExcludedName(sub_00491A70(DAT_007589C0,id));
const char* s=sub_00491A70(DAT_0075899C,id);
if(a) { int x=0,y=0; a->get(&x,&y); a->size(active?230:210,y); a->text(s,0,0); }
s=sub_00491A70(DAT_00758978,id);
if(b) { b->enable(1); b->text(s,0,0); }
Flag enabled; enabled.b=IsNonEmptyNonExcludedName(sub_00491A70(DAT_0075894C,id));
if(c) c->enable(enabled.word);
if(d) d->enable(enabled.word);
}

