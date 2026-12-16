// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionCrossFade.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 5 functions matched (60.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionCrossFade::vfunc_04 (0x006FAFB0, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionCrossFade::vfunc_04 (0x002DD3A0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionCrossFade::vfunc_04 (0x006FAFB0, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field14
{
    void sub_006FDB80();
};

namespace audio {

class SeqActionCrossFade
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_006F57A0(int, int);
    char m_pad04[0x10];
    Field14* m_Field14; // +0x14
};

void SeqActionCrossFade::vfunc_04(int a1)
{
    if (m_Field14) {
        m_Field14->sub_006FDB80();
        m_Field14 = 0;
    }
    sub_006F57A0(0, a1);
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionCrossFade::vfunc_00 (0x006FB100, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionCrossFade::vfunc_00 (0x006FB100, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F7E40[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionCrossFade
{
public:
    virtual SeqActionCrossFade* vfunc_00(int a1);
};

SeqActionCrossFade* SeqActionCrossFade::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7E40, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionCrossFade::vfunc_01 (0x006FB5F0, 411 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates a stored tag when replacement checks fail; otherwise updates eligible nodes, optionally clears the current node, and selects state 0 or 3.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006FB5F0.cpp --va 0x006FB5F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_006FB5F0@Obj
// bin: pc
// what: Updates a stored tag when replacement checks fail; otherwise updates eligible nodes, optionally clears the current node, and selects state 0 or 3.
// va: 0x006FB5F0
// tool: gpt-6.3-astra
// how: read

struct Ctx;
union Num { double d; unsigned u[2]; };
struct Value { unsigned value; };
struct Node {
 char pad[8];Node* next;
 char pad2[0x1c];Ctx* owner;
 char pad3[12];signed int type:4;unsigned rest:28;
 unsigned tag() const {return *(const unsigned*)((const char*)this+0x38);}
 void sub_006FDF60(const Num&);
 void sub_006FDB80();
 void sub_006FE030(const Num&,int);
};
struct Bucket { Bucket*next;char pad[12];Node**dummy; };
struct Links {Links*next;char pad[12];void*list;};
struct Manager {char pad[0x1c];Links* buckets;};
struct C24 {char pad[0x34];Manager* manager;};
struct C14 {char pad[0x24];C24* p;};
struct Ctx {char pad[0x14];C14* p;};
struct Config {char pad[8];Num a,b;bool custom,keep;char pad2[18];unsigned* p; unsigned* get() const {return p?p-1:0;} };
extern "C" bool __cdecl sub_006FAFE0(const unsigned*,const unsigned*,const unsigned*);
extern "C" bool __cdecl sub_00700E20(unsigned**,unsigned,unsigned);
struct Obj {
 int pad0;Config* config;char pad[12];Node*current;Node*other;unsigned value;
 bool sub_006FB470(Manager*,Node*);
 void sub_006F57A0(int,Ctx*);
 void sub_006FB5F0(Ctx*);
};
void Obj::sub_006FB5F0(Ctx* arg) {
 if(current) {
  Node* n=other;
  if(n && sub_006FB470(arg->p->p->manager,n)) {
   unsigned replacement=n->tag();
   unsigned* old=config->get();
   if(config->custom && old) {
    register unsigned previous=*old;
    if(!sub_006FAFE0(&previous,&value,&replacement)) {value=replacement;return;}
   } else {
    if(!sub_00700E20(&config->p,value,*(volatile unsigned*)&replacement)){value=*(volatile unsigned*)&replacement;return;}
   }
  }
  for(Links* b=arg->p->p->manager->buckets;b;b=b->next) {
   for(void* item=b->list;item;item=*(void**)item) {
    Node* node=(Node*)((char*)item-8);
    if(current==node) {
     Num temp;
     temp.u[0]=config->a.u[0];
     temp.u[1]=config->a.u[1];
     if(node->type==2)node->sub_006FDF60(temp);
    } else if(node->owner!=arg && node->type!=0 && node->type!=5) {
     Num temp=config->b;
     node->sub_006FE030(temp,0);
    }
   }
  }
  if(!config->keep){current->sub_006FDB80();current=0;}
 }

 if(config->keep && current)sub_006F57A0(3,arg);
 else sub_006F57A0(0,arg);
}

