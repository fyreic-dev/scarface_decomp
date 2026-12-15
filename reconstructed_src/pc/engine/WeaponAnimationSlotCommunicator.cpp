// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WeaponAnimationSlotCommunicator.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponAnimationSlotCommunicator::vfunc_02 (0x004E7DA0, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundSequenceLoader::vfunc_03 (0x00065190), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponAnimationSlotCommunicator::vfunc_02 (0x004E7DA0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073CC30[];
extern "C" void __cdecl sub_0043CE70(int);

class WeaponAnimationSlotCommunicator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual WeaponAnimationSlotCommunicator* vfunc_02(int a1);
};

WeaponAnimationSlotCommunicator* WeaponAnimationSlotCommunicator::vfunc_02(int a1)
{
    *(int*)this = (int)DAT_0073CC30;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WeaponAnimationSlotCommunicator::vfunc_01 (0x004E7FE0, 494 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Selects a list by group name and, according to the mode, adds an ID, clears its flag and invokes callbacks, or clears all group flags.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004E7FE0.cpp --va 0x004E7FE0 --bin pc --match sub_004E7FE0
// bin: pc
// what: Selects a list by group name and, according to the mode, adds an ID, clears its flag and invokes callbacks, or clears all group flags.
// va: 0x004E7FE0
// tool: gpt-6-astra
// how: read

struct Str{
 void*p;void sub_006ECD80(void*);void sub_005E1BB0();
 Str(void*x){sub_006ECD80(x);}~Str();
};
struct Name{bool sub_00668380(const Str&);};
struct Elem{char pad[0x59];unsigned char flag;};
struct Group{Elem**b,**e;char pad[0x28];Name name;unsigned size(){return e-b;}};
struct Arg{char pad[0x1c];unsigned short id;};
struct Record{unsigned short id;unsigned char flag,pad;};
struct List{Record*b,*e;int cap,pad;void sub_00448670(const Record*);};
struct Root{char pad[0x10];List first,second;};
extern "C" Root* DAT_00822ACC;
extern "C" void* DAT_00822AD0,*DAT_00822AD4;
struct Service{void sub_0040A580();};
extern "C" Service* __stdcall sub_0040A540(int);
void __stdcall sub_004E7FE0(int mode,Group*g,Arg*arg){
 if(!g||!arg)return;
 List*list=&DAT_00822ACC->first;
 bool flag=g->name.sub_00668380(Str(DAT_00822AD0))||g->name.sub_00668380(Str(DAT_00822AD4));
 Root*root=DAT_00822ACC;
 if(flag)list=&root->second;
 switch(mode){
 case 6:
  for(unsigned i=0;i<g->size();i++)g->b[i]->flag=0;
  break;
 case 3:{
  unsigned short id=arg->id;
  for(Record*p=list->b;p!=list->e;p++)if(p->id==id){p->flag=0;break;}
  for(unsigned i=0;i<g->size();i++)if(g->b[i]->flag)break;
  int code=4;if(list==&root->second)code=3;
  sub_0040A540(code)->sub_0040A580();
  break;
 }
 case 2:{
  Record rec;rec.id=arg->id;rec.flag=1;list->sub_00448670(&rec);
  break;
 }
 }
}

