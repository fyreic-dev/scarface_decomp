// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_FollowActor.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_FollowActor::vfunc_39 (0x005326A0, 9 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_FollowActor::vfunc_39 (0x00125970), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FollowActor::vfunc_39 (0x005326A0, 9 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_FollowActor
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
    char m_pad04[0x55];
    bool m_Field59; // +0x59
    bool m_Field5A; // +0x5A
};

void AITask_FollowActor::vfunc_39()
{
    m_Field59 = false;
    m_Field5A = false;
}

// ============================================================================
// [VERIFIED] AITask_FollowActor::vfunc_40 (0x005326B0, 264 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a configured integer for an existing target when distance checks are disabled or the adjusted radius is exceeded, otherwise zero.
// ============================================================================
// bin: pc
// va: 0x005326B0
// what: Returns a configured integer for an existing target when distance checks are disabled or the adjusted radius is exceeded, otherwise zero.
// tool: floor-recovery
// how: read

extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
extern "C" char DAT_00743790[];
extern "C" float DAT_00743788;
const char* __cdecl sub_00491F50(const char*);
struct V {float x,y,z;};
struct Entity {char pad[100];V pos;};
extern "C" Entity* __cdecl sub_00443A00(int);
struct Obj {
 char pad[32];int other;char pad24[40];int target;float radius;char pad54[4];bool f58;char f59;bool f5a;
 bool sub_0050D660();
 int sub_005326B0();
};
int Obj::sub_005326B0() {
 static int value=atoi(sub_00491F50(DAT_00743790));
 Entity* obj=sub_00443A00(target);
 if(obj) {
  if(!f58) {
   const V& p=sub_00443A00(other)->pos;
   float dx=p.x-obj->pos.x;
   float dy=p.y-obj->pos.y;
   float dz=p.z-obj->pos.z;
   float d2=dz*dz+dy*dy+dx*dx;
   float r;
   if(sub_0050D660() && !f5a) r=radius;
   else r=radius+1.0f;
   float r2=r*r;
   if(!(d2>r2)) return 0;
  }
  return value;
 }
 return 0;
}

// ============================================================================
// [VERIFIED] AITask_FollowActor::vfunc_37 (0x005329F0, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_FollowActor::vfunc_37 (0x00125A70), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FollowActor::vfunc_37 (0x005329F0, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004FA500(int);
};

extern "C" int __cdecl sub_00443A00(int);

class AITask_FollowActor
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
    char m_pad04[0x20];
    int m_Field24; // +0x24
    char m_pad28[0x31];
    bool m_Field59; // +0x59
    bool m_Field5A; // +0x5A
};

void AITask_FollowActor::vfunc_37()
{
    *(unsigned short*)(sub_00443A00(m_Field24) + 1242) = 2;
    ((Object*)sub_00443A00(m_Field24))->sub_004FA500(10);
    m_Field59 = false;
    m_Field5A = false;
}

// ============================================================================
// [VERIFIED] AITask_FollowActor::vfunc_00 (0x00532A70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FollowActor::vfunc_00 (0x00532A70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008241E8[];

class AITask_FollowActor
{
public:
    virtual void* vfunc_00();
};

void* AITask_FollowActor::vfunc_00()
{
    return DAT_008241E8;
}

// ============================================================================
// [VERIFIED] AITask_FollowActor::vfunc_01 (0x00532A80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FollowActor::vfunc_01 (0x00532A80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00532AA0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_FollowActor
{
public:
    virtual void vfunc_00();
    virtual AITask_FollowActor* vfunc_01(int a1);
};

AITask_FollowActor* AITask_FollowActor::vfunc_01(int a1)
{
    sub_00532AA0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

