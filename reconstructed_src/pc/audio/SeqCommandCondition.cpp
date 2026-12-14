// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqCommandCondition.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqCommandCondition::vfunc_01 (0x006F7550, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqCommandCondition::vfunc_01 (0x006F7550, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007730E0[];
extern "C" char DAT_007F733C[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqCommandCondition
{
public:
    virtual SeqCommandCondition* vfunc_01(int a1);
};

SeqCommandCondition* SeqCommandCondition::vfunc_01(int a1)
{
    *(int*)this = (int)DAT_007730E0;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F733C, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqCommandCondition::vfunc_00 (0x006F7710, 213 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Selects a linked sequence from a text comparison on first use, runs its current node and advances, or notifies the input when exhausted.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006F7710.cpp --va 0x006F7710 --bin pc --match sub_006F7710@Obj
// bin: pc
// what: Selects a linked sequence from a text comparison on first use, runs its current node and advances, or notifies the input when exhausted.
// va: 0x006F7710
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00773184[];
struct Text {int a,b,c;void sub_006EB6A0();bool sub_006EBA60(const char*);void sub_006EBBD0();};
extern "C" void __cdecl sub_006FFB20(void*,Text*,void*);
struct Input;
struct Node {virtual void a()=0;virtual void b()=0;virtual void run(Input*)=0;};
struct Config {char pad[8];char* first;int z;char name;};
struct Deep {char pad[80];char table;};
struct Mid {char pad[52];Deep* deep;};
struct Meta {char pad[36];Mid* mid;};
struct Obj;
struct Input {char pad[20];Meta* meta;char* p18;void sub_00700770(Obj*);};
struct Obj {
 char pad[8];Config* a;Config* b;Node* current;
 void sub_006F7710(Input*);
};
inline Node* node(char* p){return p?(Node*)(p-4):0;}
void Obj::sub_006F7710(Input* input) {
 char* p=input->p18;
 if(p){p-=8;if(p)return;}
 if((int)current==-1) {
 Text text;text.sub_006EB6A0();
 sub_006FFB20(&input->meta->mid->deep->table,&text,&a->name);
 if(text.sub_006EBA60(DAT_00773184)) current=node(a->first);
 else current=node(b->first);
 text.sub_006EBBD0();
 }
 if(!current){input->sub_00700770(this);return;}
 current->run(input);
 char* pnext=*(char**)(current?(char*)current+4:0);
 current=node(pnext);
}

