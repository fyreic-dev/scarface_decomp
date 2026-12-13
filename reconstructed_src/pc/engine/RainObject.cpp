// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/RainObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] RainObject::vfunc_00 (0x005EADF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// RainObject::vfunc_00 (0x005EADF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B098[];

class RainObject
{
public:
    virtual void* vfunc_00();
};

void* RainObject::vfunc_00()
{
    return DAT_0082B098;
}

// ============================================================================
// [VERIFIED] RainObject::vfunc_04 (0x005EAE00, 295 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up a named resource and registers its data with the available manager.
// ============================================================================
// bin: pc
// va: 0x005EAE00
// what: Looks up a named resource and registers its data with the available manager.
// how: read
// tool: gpt-6.1-sol
struct Block { int data[22]; };
struct Manager { void sub_004732A0(Block); };
struct Entry { char pad[0x24]; const char* resource; int unk; const char* name; const char* group; };
extern "C" {
extern char DAT_007D9D58[], DAT_007B8C70[], DAT_007D9D38[];
void* __cdecl sub_00444540(void*,int);
Entry* __cdecl sub_007027CC(void*,int,const void*,const void*,int);
int __cdecl sub_0042BF10(const char*);
Manager* __cdecl sub_00464310();
void __cdecl sub_00466E90(const char*,const char*,int,Manager*);
void __cdecl sub_004738C0(Block);
void __cdecl sub_00463A40(bool);
}
struct Obj {
char pad[0xa5]; unsigned char flags; char pad2[2]; int a8; int ac; void* b0; void* b4; bool b8; char pad3[3]; Block block; int f114; int f118; Entry* f11c;
void sub_004430D0(int);
void sub_005EAE00(int);
};
void Obj::sub_005EAE00(int arg) {
sub_004430D0(arg);
a8=0;
Entry* entry=0;
if(b0) entry=sub_007027CC(sub_00444540(b0,0),0,DAT_007B8C70,DAT_007D9D58,0);
int resource=0;
const char* group=0;
const char* name=0;
if(entry) {
resource=sub_0042BF10(entry->resource);
group=entry->group;
name=entry->name;
}
Manager* manager=sub_00464310();
if(resource && group && *group && name && *name && !manager) {
sub_00466E90(name,group,resource,manager);
flags|=2;
}
f11c=0;
if(b4) f11c=sub_007027CC(sub_00444540(b4,0),0,DAT_007B8C70,DAT_007D9D38,0);
sub_004738C0(block);
manager=sub_00464310();
if(manager) {
manager->sub_004732A0(block);
sub_00463A40(b8);
}
}

// ============================================================================
// [VERIFIED] RainObject::vfunc_01 (0x005EB020, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// RainObject::vfunc_01 (0x005EB020, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005EAD80(void);
extern "C" void __cdecl sub_0043CE70(int);

class RainObject
{
public:
    virtual void vfunc_00();
    virtual RainObject* vfunc_01(int a1);
};

RainObject* RainObject::vfunc_01(int a1)
{
    sub_005EAD80();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

