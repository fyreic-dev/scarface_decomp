// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventNestTrack.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventNestTrack::vfunc_00 (0x006F6920, 52 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F6920
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F6920.cpp --va 0x006F6920 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventNestTrack@audio@@|vfunc_00@SeqEventNestTrack@audio@' --size 52

// Same machine code as audio::SeqEventNestTrack::vfunc_01 (0x002D8D00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventNestTrack::vfunc_00 (0x006F6920, 52 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECC20(int, int);
extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventNestTrack {
  public:
    virtual void vfunc_00();
    virtual int vfunc_00(int a1);
};

int SeqEventNestTrack::vfunc_00(int a1) {
    if (sub_006F5740(a1)) {
        if (sub_006ECC20(a1, (int)this + 8)) {
            return 1;
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventNestTrack::vfunc_03 (0x006F6960, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a value kept in the game's data.
// ============================================================================
// bin: pc
// va: 0x006F6960
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventNestTrack::vfunc_03 (0x006F6960, 6 bytes)
extern "C" int DAT_0085D4F0;

namespace audio {

class SeqEventNestTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventNestTrack::vfunc_03()
{
    return DAT_0085D4F0;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventNestTrack::vfunc_04 (0x006F6970, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_04 (0x002D8D90), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventNestTrack::vfunc_04 (0x006F6970, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_006EBBD0();
};

extern "C" char DAT_007F6FE8[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventNestTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual SeqEventNestTrack* vfunc_04(int a1);
    void sub_006F5730();
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
};

SeqEventNestTrack* SeqEventNestTrack::vfunc_04(int a1)
{
    m_Field08.sub_006EBBD0();
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F6FE8, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventNestTrack::vfunc_02 (0x006F6A80, 130 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Derives a key from linked context and local data, looks up an entry and passes the original argument to its callback when found.
// ============================================================================
// bin: pc
// va: 0x006F6A80
// what: Derives a key from linked context and local data, looks up an entry and passes the original argument to its callback when found.
// tool: gpt-6.1-sol
// how: read

struct Local56{int data[3];void sub_006EB6A0();int sub_006EB6D0();void sub_006EBBD0();};
struct Arg56;
struct Virtual56{virtual void v0();virtual void v1();virtual void v2(Arg56*);};
struct Item56{char pad[0x18];Virtual56 obj;};
struct Table56{Item56* sub_004A2250(Arg56* volatile*);};
struct Manager56{char pad[0x28];Table56 table;};
struct P3456{char pad[0x78];Manager56* manager;};
struct P2456{char pad[0x34];P3456* p;};
struct P1456{char pad[0x24];P2456* p;};
struct Arg56{char pad[0x14];P1456* p;};
extern "C" void __cdecl sub_006FFB20(void*,Local56*,void*);
extern "C" int __cdecl sub_006DC190(int,int);
class Class_006F6A80{public:void sub_006F6A80(Arg56*);};
void Class_006F6A80::sub_006F6A80(Arg56* volatile arg){
 Local56 local;local.sub_006EB6A0();
 Arg56* original=arg;
 sub_006FFB20((char*)original->p->p->p+0x50,&local,(char*)this+8);
 Manager56* m=original->p->p->p->manager;
 int value=local.sub_006EB6D0();
 arg=(Arg56*)sub_006DC190(value,0);
 Item56* p=m->table.sub_004A2250(&arg);
 if(p)p->obj.v2(original);
 local.sub_006EBBD0();
}

// ============================================================================
// [VERIFIED] audio::SeqEventNestTrack::vfunc_01 (0x006F7EC0, 52 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7EC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7EC0.cpp --va 0x006F7EC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqEventNestTrack@audio@@|vfunc_01@SeqEventNestTrack@audio@' --size 52

// Same machine code as audio::SeqEventNestTrack::vfunc_01 (0x002D8D00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventNestTrack::vfunc_01 (0x006F7EC0, 52 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECBD0(int, int);
extern "C" bool __stdcall sub_006F5760(int);

namespace audio {

class SeqEventNestTrack {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
};

int SeqEventNestTrack::vfunc_01(int a1) {
    if (sub_006F5760(a1)) {
        if (sub_006ECBD0(a1, (int)this + 8)) {
            return 1;
        }
    }
    return 0;
}

} // namespace audio

