// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/JointCollisionAction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] JointCollisionAction::vfunc_07 (0x00417F70, 314 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Replaces a handle using linked or default vector and scalar values, associates it with an object and child entry, and returns true.
// ============================================================================
// bin: pc
// va: 0x00417F70
// what: Replaces a handle using linked or default vector and scalar values, associates it with an object and child entry, and returns true.
// tool: claude-haiku
// how: read

struct Vec { float x,y,z; };
struct Field08 { int sub_0041F5A0(); };
struct Child { int sub_00402D30(int); void* sub_00402D80(int); };
struct Unk_00417F70_2 {
    char pad_00[8]; /* off 0x0 */
    Child* unk08; /* off 0x8 */
};
struct Object {
    Vec sub_0060D650() const;
    float sub_0060D6B0();
    Object* sub_00575CE0();
    int sub_0060D710();
};
extern "C" char DAT_00730E44[],DAT_00730E58[];
extern "C" void sub_00420760(void*,int);
extern "C" void sub_00420870(void*,void*);
extern "C" void sub_004208D0(void*,Object*);
extern "C" void* sub_00421940(const char*,const char*,const Vec&,float,int);
extern "C" void* sub_005868E0();
extern "C" bool sub_005865E0();
struct Unk_00417F70 {
    bool sub_00417F70(int);
    char pad_00[8]; /* off 0x0 */
    Field08* unk08; /* off 0x8 */
    Unk_00417F70_2* unk0C; /* off 0xC */
    Object* unk10;  /* off 0x10 */
    int unk14;      /* off 0x14 */
    void* unk18;    /* off 0x18 */
};
bool Unk_00417F70::sub_00417F70(int unused) {
    if(unk18) sub_00420760(unk18,1);
    Child* child=unk0C->unk08;
    unk14=child->sub_00402D30(unk08->sub_0041F5A0());
    Vec v;
    v.x=0;v.y=0;v.z=0;
    float value=0.2f;
    bool flag = false;
    if(unk10) {
        Object* o=unk10->sub_00575CE0();
        if(o) {
            v=o->sub_0060D650();
            value=o->sub_0060D6B0();
            flag = o->sub_0060D710()==5;
        }
    }
    if(flag && sub_005868E0()) {
        sub_005868E0();
        if(sub_005865E0()) {
            v.x=0;v.y=0;v.z=-0.7f;
            value=0.6f;
        }
    }
    unk18=sub_00421940(DAT_00730E44,DAT_00730E58,v,value,0);
    if(unk18) {
        sub_004208D0(unk18,unk10);
        Child* c=unk0C->unk08;
        void* r=c->sub_00402D80(unk14);
        sub_00420870(unk18,r);
        sub_00420760(unk18,1);
    }
    return true;
}

// ============================================================================
// [VERIFIED] JointCollisionAction::vfunc_12 (0x004180B0, 69 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as JointCollisionAction::vfunc_11 (Proto 0x000D2150), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x004180B0
// what: Applies the given joint's matrix from the linked skeleton to the action's drawable, or resets the drawable without a skeleton; returns true.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_00420760(...);
extern "C" int __cdecl sub_00420870(...);
struct C_00402d80 { int sub_00402D80(unsigned int); };

extern "C" bool __fastcall sub_004180B0(char* value, int unused, int unused2)
{
    int ptr2;
    int value2;
    int value3;
    int value4;
    int ptr = *(int*)((char*)(int)value + 0xc);
    if (ptr != 0) {
        ptr2 = *(int*)((char*)ptr + 8);
        value2 = *(int*)((char*)(int)value + 0x14);
        ptr = (int)((C_00402d80*)ptr2)->sub_00402D80((unsigned int)value2);
        value3 = *(int*)((char*)(int)value + 0x18);
        if (value3 != 0) {
            sub_00420870((unsigned int)value3, (unsigned int)ptr);
            return (bool)true;
        }
    } else {
        value4 = *(int*)((char*)(int)value + 0x18);
        if (value4 != 0) {
            ptr = (int)sub_00420760((unsigned int)value4, (unsigned int)0);
        }
    }
    return (bool)true;
}

// ============================================================================
// [VERIFIED] JointCollisionAction::vfunc_03 (0x00418220, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// JointCollisionAction::vfunc_03 (0x00418220, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004181B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class JointCollisionAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual JointCollisionAction* vfunc_03(int a1);
};

JointCollisionAction* JointCollisionAction::vfunc_03(int a1)
{
    sub_004181B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

