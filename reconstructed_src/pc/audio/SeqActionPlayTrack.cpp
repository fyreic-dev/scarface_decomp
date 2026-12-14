// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionPlayTrack.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionPlayTrack::vfunc_00 (0x006F85D0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionPlayTrack::vfunc_00 (0x006F85D0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F7664[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionPlayTrack
{
public:
    virtual SeqActionPlayTrack* vfunc_00(int a1);
};

SeqActionPlayTrack* SeqActionPlayTrack::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7664, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionPlayTrack::vfunc_06 (0x006F86E0, 187 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Derives a key from linked text, looks up an entry and issues a request with stored parameters when the lookup succeeds.
// ============================================================================
// bin: pc
// va: 0x006F86E0
// what: Derives a key from linked text, looks up an entry and issues a request with stored parameters when the lookup succeeds.
// tool: gpt-6.1-sol
// how: read

struct Unk_006F86E0 { char pad_00[0x14]; /* off 0x0 */ void *unk14; /* off 0x14 */ };
struct Unk_006F86E0_2 { char pad_00[0x24]; /* off 0x0 */ void *unk24; /* off 0x24 */ };
struct Unk_006F86E0_3 { char pad_00[0x34]; /* off 0x0 */ void *unk34; /* off 0x34 */ };
struct Unk_006F86E0_4 { char pad_00[0x4]; /* off 0x0 */ void *unk04; /* off 0x4 */ };
struct Unk_006F86E0_6 { char pad_00[0x50]; /* off 0x0 */ int unk50; /* off 0x50 */ };
struct Unk_006F86E0_5 { char pad_00[0x8]; /* off 0x0 */ int unk08; /* off 0x8 */ int unk0C; /* off 0xc */ unsigned char unk10; /* off 0x10 */ char pad_11[0x3]; /* off 0x11 */ int unk14; /* off 0x14 */ };

struct C_002c66b0 { void sub_006EB6A0(); };
struct C_002c69c0 { void sub_006EB9B0(unsigned int); };
struct C_002c69e0 { void sub_006EBBD0(); };
struct C_002c66e0 { int sub_006EB6D0(); };
extern "C" int __cdecl sub_006DC190(...);
struct C_006f0c30 { int sub_006F0C30(unsigned int, bool, unsigned int, void*, float); };
struct C_006f0f30 { int sub_006F0F30(unsigned int); };
extern "C" void __cdecl sub_006FFB20(...);

extern "C" void __fastcall sub_006F86E0(char* value, int unused, int obj)
{
    Unk_006F86E0 *o = (Unk_006F86E0 *)obj;
    Unk_006F86E0_4 *a = (Unk_006F86E0_4 *)value;
    int v_l12[3];
    int v_l24[3];
    int value2;
    int ptr = (int)((Unk_006F86E0_3 *)((Unk_006F86E0_2 *)o->unk14)->unk24)->unk34;
    ((C_002c66b0*)(int)&v_l24)->sub_006EB6A0();
    ((C_002c69c0*)(int)&v_l12)->sub_006EB9B0((unsigned int)&((Unk_006F86E0_5 *)a->unk04)->unk14);
    Unk_006F86E0_6 *m = (Unk_006F86E0_6 *)ptr;
    sub_006FFB20((unsigned int)&m->unk50, (unsigned int)(int)&v_l24, (unsigned int)(int)&v_l12);
    ((C_002c69e0*)(int)&v_l12)->sub_006EBBD0();
    int value3 = (int)((C_002c66e0*)(int)&v_l24)->sub_006EB6D0();
    int value4 = (int)sub_006DC190((unsigned int)value3, (unsigned int)0);
    int ptr2 = (int)((Unk_006F86E0_3 *)((Unk_006F86E0_2 *)o->unk14)->unk24)->unk34;
    int value5 = (int)((C_006f0f30*)ptr2)->sub_006F0F30((unsigned int)(int)&value4);
    if (value5 != 0) {
        Unk_006F86E0_5 *p3 = (Unk_006F86E0_5 *)a->unk04;
        v_l12[0] = p3->unk0C;
        v_l12[1] = p3->unk08;
        ((C_006f0c30*)ptr)->sub_006F0C30((unsigned int)value5, (p3->unk10 == 0), 0, (void*)&v_l12[0], -10000.0f);
    }
    ((C_002c69e0*)(int)&v_l24)->sub_006EBBD0();
    return;
}

