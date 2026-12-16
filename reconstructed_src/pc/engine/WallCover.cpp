// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WallCover.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WallCover::vfunc_01 (0x0056BEA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WallCover::vfunc_01 (0x0056BEA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0056B7C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class WallCover
{
public:
    virtual void vfunc_00();
    virtual WallCover* vfunc_01(int a1);
};

WallCover* WallCover::vfunc_01(int a1)
{
    sub_0056B7C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WallCover::vfunc_08 (0x0056D5D0, 1024 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates player-dependent states, timers and cached positions, plays transition animations, and resets activity when player checks require it.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0056D5D0.cpp --va 0x0056D5D0 --bin pc --match sub_0056D5D0@Obj
// bin: pc
// what: Updates player-dependent states, timers and cached positions, plays transition animations, and resets activity when player checks require it.
// va: 0x0056D5D0
// tool: gpt-6.2-sol
// how: read

struct Vec {float x,y,z;Vec& operator=(const Vec&b){x=b.x;y=b.y;z=b.z;return *this;}};
int sub_006683B0(const char*);
struct Hash {int value;void sub_006ECD80(int);void sub_005E1BB0();__forceinline Hash(const char*s){sub_006ECD80(sub_006683B0(s));}~Hash(){sub_005E1BB0();}};
extern "C" {
extern Hash DAT_008258F8, DAT_008258F4;
extern char DAT_007476A8[], DAT_00747694[];
void sub_0072D3F0();
void sub_0072D3E0();
int sub_0070276E(void (__cdecl*)());
}
struct InitHashF8 {
 __forceinline InitHashF8() {
   DAT_008258F8.sub_006ECD80(sub_006683B0(DAT_007476A8));
   sub_0070276E(sub_0072D3F0);
 }
};
struct InitHashF4 {
 __forceinline InitHashF4() {
   DAT_008258F4.sub_006ECD80(sub_006683B0(DAT_00747694));
   sub_0070276E(sub_0072D3E0);
 }
};
struct CharacterObject {char pad[0x64];Vec pos; __forceinline void copyPosition(Vec* out) const { *out=pos; } bool sub_00572C30();bool sub_00572880();bool sub_00572E30();bool sub_00572CA0();int sub_00575CE0();void PlayAnimation(const Hash&,float,int);};
struct Clock {
 char pad[0x2c]; unsigned time;
 __forceinline unsigned getTime() const {return time;}
};
extern "C" {extern CharacterObject* DAT_00825A78;extern Clock* DAT_0080AC04;extern unsigned DAT_00825900;extern float DAT_007CF5B0;extern char DAT_007476A8[],DAT_00747694[];}
struct Input {int a;unsigned dt; __forceinline unsigned timeStep() const {return dt;} };
struct Obj {
 char pad[0x30];int state;char pad34[0x74];Vec a,b;char padC0[0x14];CharacterObject* player;unsigned d8,dc,e0;char padE4[2];bool flag;
 void sub_0056CF20();void sub_0056C970();void sub_0056C9A0();bool sub_0056B8B0();bool sub_0056C880();bool sub_0056BEC0();void sub_0056B8D0(Vec*,Vec*);void sub_0056B830();void sub_0056B860();void sub_0056C750();void sub_0056BA20();
 void sub_0056D5D0(Input*);
};
void Obj::sub_0056D5D0(Input* in){
/* @region R0000 */
 player=DAT_00825A78;
 if(!player)return;
 if(player->sub_00572C30() || player->sub_00572880() || player->sub_00572E30()){sub_0056BA20();flag=false;return;}
 sub_0056CF20();
 if(player->sub_00572CA0() && player->sub_00575CE0())dc=DAT_0080AC04->getTime();
/* @endregion *//* @region R0097 */
 switch(state){
/* @endregion *//* @region R00AD */
 case 1:sub_0056C970();player->copyPosition(&b);break;
/* @endregion *//* @region R00EB */
 case 2:case 3:sub_0056C9A0();d8+=in->timeStep();break;
/* @endregion *//* @region R0112 */
 case 5:if(sub_0056B8B0())state=4;e0+=in->timeStep();if(e0>DAT_00825900)sub_0056B830();break;
/* @endregion *//* @region R015D */
 case 4:if(!sub_0056C880() && !sub_0056BEC0()){
 state=6;sub_0056B8D0(&b,&a);
 static InitHashF8 initializeHashF8;
 player->PlayAnimation(DAT_008258F8,DAT_007CF5B0,0);sub_0056B860();sub_0056C750();
 }break;
/* @endregion *//* @region R0213 */
 case 6:if(sub_0056B8B0())state=3;d8=0;break;
/* @endregion *//* @region R023E */
 case 8:if(sub_0056B8B0())state=7;e0+=in->timeStep();if(e0>DAT_00825900)sub_0056B830();break;
/* @endregion *//* @region R0289 */
 case 7:if(!sub_0056C880() && !sub_0056BEC0()){
 state=9;sub_0056B8D0(&b,&a);
 static InitHashF4 initializeHashF4;
 player->PlayAnimation(DAT_008258F4,DAT_007CF5B0,0);sub_0056B860();sub_0056C750();
 }break;
/* @endregion *//* @region R0344 */
 case 9:if(sub_0056B8B0())state=2;d8=0;break;
/* @endregion *//* @region R036F */
 case 10:player->copyPosition(&b);if(sub_0056B8B0())sub_0056BA20();break;
 }
/* @endregion *//* @region R03B8 */
/* @endregion *//* @region R03C5 */
/* @endregion *//* @region R03D8 */
/* @endregion */
}

