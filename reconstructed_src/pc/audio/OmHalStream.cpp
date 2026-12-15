// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/OmHalStream.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_10 (0x006EBDF0, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::OmHalStream::vfunc_10 (0x002D5910), which was matched first;
// its addresses and names were swapped for this function's.
// audio::OmHalStream::vfunc_10 (0x006EBDF0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_006EB6D0();
};

namespace audio {

class OmHalStream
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
};

void OmHalStream::vfunc_10()
{
    ((Object*)(int)this + 448)->sub_006EB6D0();
}

}

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_07 (0x006EBE00, 177 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006EBE00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006EBE00.cpp --va 0x006EBE00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@OmHalStream@audio@@|vfunc_07@OmHalStream@audio@' --size 177

struct Object {
    void sub_006EDDF0(int, int, int);
};

extern "C" int DAT_0085CE6C;
extern "C" void __cdecl sub_006DF6B0(int, int, int, int, int);
extern "C" int __cdecl sub_006EE870(int);
extern "C" void __cdecl sub_006EE890(int, int);

class Class_006EBE00 {
  public:
    int sub_006EBE00(int a1, int a2, int a3);
    char m_pad00[0x4];
    int m_Field04; // +0x04
    int m_Field08; // +0x08
    char m_pad0C[0x1AC];
    int m_Field1B8; // +0x1B8
};

int Class_006EBE00::sub_006EBE00(int a1, int a2, int a3) {
    int count;
    int value;
    int ptr;
    int field08_val;

    field08_val = m_Field08;
    if ((unsigned int)a3 > (unsigned int)m_Field08) {
        m_Field1B8 = field08_val;
    } else {
        m_Field1B8 = a3;
    }
    if (a2 == 1) {
        ((Object *)m_Field04)->sub_006EDDF0(a1, m_Field1B8, 1);
        return m_Field1B8;
    }
    ptr = sub_006EE870((int)&DAT_0085CE6C);
    count = m_Field1B8;
    if (count) {
        do {
            value = DAT_0085CE6C;
            if ((unsigned int)count <= (unsigned int)value) {
                value = count;
            }
            ((Object *)m_Field04)->sub_006EDDF0(ptr, value, 1);
            sub_006DF6B0(a1, a2, ptr, 1, value);
            a1 += value;
            count -= value;
        } while (count);
    }
    sub_006EE890((int)&DAT_0085CE6C, ptr);
    return m_Field1B8;
}

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_06 (0x006EBEC0, 219 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Copies up to a stored byte limit in chunks through an async memory copy, or via a helper when the source is a sentinel.
// ============================================================================
// bin: pc
// va: 0x006EBEC0
// what: Copies up to a stored byte limit in chunks through an async memory copy, or via a helper when the source is a sentinel.
// how: read
// tool: claude-haiku
extern "C" int DAT_0085CE6C;

extern "C" void* __cdecl sub_006EE870(int* p);
extern "C" void __cdecl sub_006EE890(int* g, void* p);
extern "C" void* __cdecl sub_006DF6E0(void* dst, void* src, void* ctx, int one, unsigned int size);

class Async_006EBEC0 {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual bool v4() = 0;
};

class Helper_006EBEC0 {
public:
    void sub_006EDDF0(void* p, unsigned int size, int flag);
};

class Obj_006EBEC0 {
public:
    void sub_006EBEC0(void* a1, void* a2, int a3);
    char m_00[4];
    Helper_006EBEC0* m_04;
    int m_08;
    char m_0c[0x1b8 - 0x0c];
    int m_1b8;
    void (*m_1bc)();
};

void Obj_006EBEC0::sub_006EBEC0(void* a1, void* a2, int a3)
{
    if ((unsigned int)a3 > (unsigned int)m_08) {
        m_1b8 = m_08;
    } else {
        m_1b8 = a3;
    }
    if (a2 == (void*)1) {
        m_04->sub_006EDDF0(a1, (unsigned int)m_1b8, 1);
        return;
    }
    void* p = sub_006EE870(&DAT_0085CE6C);
    a3 = m_1b8;
    if (m_1b8 != 0) {
        do {
            unsigned int chunk = ((unsigned int)a3 <= (unsigned int)DAT_0085CE6C) ? (unsigned int)a3 : (unsigned int)DAT_0085CE6C;
            m_04->sub_006EDDF0(p, chunk, 1);
            Async_006EBEC0* s = (Async_006EBEC0*)sub_006DF6E0(a1, a2, p, 1, chunk);
            s->v0();
            if (!s->v4()) {
                do {
                    m_1bc();
                } while (!s->v4());
            }
            s->v1();
            a1 = (char*)a1 + chunk;
            a3 = a3 - (int)chunk;
        } while (a3 != 0);
    }
    sub_006EE890(&DAT_0085CE6C, p);
}

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_08 (0x006EBFA0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::OmHalStream::vfunc_08 (0x002D5B00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::OmHalStream::vfunc_08 (0x006EBFA0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class OmHalStream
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
    virtual bool vfunc_08(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    char m_pad0C[0x1AC];
    int m_Field1B8; // +0x1B8
};

bool OmHalStream::vfunc_08(int a1)
{
    *(int*)a1 = m_Field1B8;
    m_Field08 -= m_Field1B8;
    m_Field1B8 = 0;
    return true;
}

}

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_09 (0x006EBFD0, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::OmHalStream::vfunc_09 (0x002D5B30), which was matched first;
// its addresses and names were swapped for this function's.
// audio::OmHalStream::vfunc_09 (0x006EBFD0, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class OmHalStream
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
    virtual int vfunc_09(int a1);
};

int OmHalStream::vfunc_09(int a1)
{
    return (a1 << 4) + (int)this + 184;
}

}

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_05 (0x006EBFF0, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::OmHalStream::vfunc_05 (Proto 0x00298C50), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006EBFF0
// what: Moves the audio stream's position forward by the given amount from where it is now.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" void __fastcall sub_006EBFF0(char* self, int edx_unused, int a4)
{
    int t1002;
    int t1003;
    int t1004;
    int t1005;
    int v_l4;
    int t1009;
    int t1010;
    int t1011;
    int t1012;
    int t1013;
    t1002 = (int)((int)(self));
    t1003 = (int)(*(int*)((char*)(t1002) + 4));
    t1004 = (int)(*(int*)((char*)(t1003)));
    t1005 = (int)((int)&v_l4);
    ((void (__cdecl*)(int, int))(*(int*)((char*)(t1004) + 16)))((int)(t1004), (int)(t1005));
    t1009 = (int)(*(int*)((char*)(t1002) + 4));
    t1010 = (int)(*(int*)((char*)(t1009)));
    t1011 = (int)((int)(a4));
    t1012 = (int)(v_l4);
    t1013 = (int)(t1012 + t1011);
    ((int (__cdecl*)(int, int))(*(int*)((char*)(t1010) + 20)))((int)(t1010), (int)(t1013));
    return;
}

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_03 (0x006EC020, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006EC020
// what: 
// tool: the portal's starter code (no AI)

// audio::OmHalStream::vfunc_03 (PC 0x006EC020, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_006F13A0(int);

namespace audio {

class OmHalStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int OmHalStream::vfunc_03()
{
    return sub_006F13A0((int)this + 12);
}

}

// ============================================================================
// [VERIFIED] audio::OmHalStream::vfunc_12 (0x006EC5F0, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::OmHalStream::vfunc_12 (0x002D6170), which was matched first;
// its addresses and names were swapped for this function's.
// audio::OmHalStream::vfunc_12 (0x006EC5F0, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field1C0
{
    void sub_006EBBD0();
};

extern "C" char DAT_007724CC[];
extern "C" char DAT_007F646C[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class OmHalStream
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
    char m_pad04[0x1BC];
    Field1C0 m_Field1C0; // +0x1C0
};

void OmHalStream::vfunc_12()
{
    if (this) {
        *(int*)this = (int)DAT_007724CC;
        m_Field1C0.sub_006EBBD0();
        sub_006EE890((int)DAT_007F646C, (int)this);
    }
}

}

