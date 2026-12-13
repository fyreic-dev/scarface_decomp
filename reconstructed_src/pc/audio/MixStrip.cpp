// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/MixStrip.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::MixStrip::vfunc_01 (0x006F6180, 143 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F6180
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_006F6180 (PC 0x006F6180, 143 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECBD0(int, int);
extern "C" int __cdecl sub_006EE9B0(void);
extern "C" bool __cdecl sub_006F3330(int, bool);
extern "C" bool __cdecl sub_006F33F0(int, int);

class Class_006F6180
{
public:
    bool sub_006F6180(int a1);
    char m_pad00[0x24];
    int m_Field24; // +0x24
    int m_Field28; // +0x28
    int m_Field2C; // +0x2C
    int m_Field30; // +0x30
    bool m_Field34; // +0x34
    bool m_Field35; // +0x35
};

bool Class_006F6180::sub_006F6180(int a1)
{
    if (sub_006ECBD0(a1, sub_006EE9B0())) {
        if (!sub_006F33F0(a1, m_Field24)) goto L_88;
        if (!sub_006F33F0(a1, m_Field28)) goto L_88;
        if (!sub_006F33F0(a1, m_Field2C)) goto L_88;
        if (!sub_006F33F0(a1, m_Field30)) goto L_88;
        if (!sub_006F3330(a1, m_Field34)) goto L_88;
        if (!sub_006F3330(a1, m_Field35)) goto L_88;
        return true;
    }
L_88:
    return false;
}

// ============================================================================
// [VERIFIED] audio::MixStrip::vfunc_00 (0x006F6460, 283 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads a string and settings from a stream and applies changes to two switches.
// ============================================================================
// bin: pc
// va: 0x006F6460
// what: Reads a string and settings from a stream and applies changes to two switches.
// how: read
// tool: gpt-6.1-sol
struct Tmp {
 int data[3];
 void sub_006EB6A0();
 char* sub_006EB6D0();
 void sub_006EBBD0();
};
extern "C" bool sub_006ECC20(void*,Tmp*);
extern "C" bool sub_006F33D0(void*,float*);
extern "C" bool sub_006F3300(void*,bool*);
extern "C" void* sub_006DC190(char*,int);
struct Obj {
 char pad[0x24]; float a,b,c,d; bool e,f;
 void sub_006F6390(void**);
 void sub_006F60D0(); void sub_006F6100();
 void sub_006F6070(); void sub_006F60A0();
 bool sub_006F6460(void* p);
};
bool Obj::sub_006F6460(void* p) {
 Tmp t; bool e2,f2;
 t.sub_006EB6A0();
 void* stream=p;
 bool ok = sub_006ECC20(stream,&t) && sub_006F33D0(stream,&a) && sub_006F33D0(stream,&b) && sub_006F33D0(stream,&c) && sub_006F33D0(stream,&d) && sub_006F3300(stream,&e2) && sub_006F3300(stream,&f2);
 char* text=t.sub_006EB6D0();
 p=sub_006DC190(text,0);
 sub_006F6390(&p);
 if(e2!=e) {e=e2; if(e2) sub_006F60D0(); else sub_006F6100();}
 if(f2!=f) {f=f2; if(f2) sub_006F6070(); else sub_006F60A0();}
 t.sub_006EBBD0();
 return ok;
}

