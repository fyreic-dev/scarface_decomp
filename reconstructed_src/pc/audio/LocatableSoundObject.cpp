// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/LocatableSoundObject.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LocatableSoundObject::vfunc_00 (0x005EF410, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// LocatableSoundObject::vfunc_00 (0x005EF410, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B560[];

class LocatableSoundObject
{
public:
    virtual void* vfunc_00();
};

void* LocatableSoundObject::vfunc_00()
{
    return DAT_0082B560;
}

// ============================================================================
// [VERIFIED] LocatableSoundObject::vfunc_41 (0x005EF420, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LocatableSoundObject::vfunc_41 (0x001D6520), which was matched first;
// its addresses and names were swapped for this function's.
// LocatableSoundObject::vfunc_41 (0x005EF420, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class LocatableSoundObject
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
    virtual void vfunc_40();
    virtual int vfunc_41();
    char m_pad04[0xB8];
    int m_FieldBC; // +0xBC
};

int LocatableSoundObject::vfunc_41()
{
    return m_FieldBC;
}

// ============================================================================
// [VERIFIED] LocatableSoundObject::vfunc_01 (0x005EF5A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LocatableSoundObject::vfunc_01 (0x005EF5A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005EF350(void);
extern "C" void __cdecl sub_0043CE70(int);

class LocatableSoundObject
{
public:
    virtual void vfunc_00();
    virtual LocatableSoundObject* vfunc_01(int a1);
};

LocatableSoundObject* LocatableSoundObject::vfunc_01(int a1)
{
    sub_005EF350();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] LocatableSoundObject::vfunc_04 (0x005EF690, 286 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves configuration and a linked object, releases the old resource, creates and configures a named replacement, and refreshes state.
// ============================================================================
// bin: pc
// va: 0x005EF690
// what: Resolves configuration and a linked object, releases the old resource, creates and configures a named replacement, and refreshes state.
// tool: gpt-6.1-sol
// how: read

struct Iface {
    virtual void v0(void);  virtual void v1(void);  virtual void v2(void);  virtual void v3(void);
    virtual void v4(void);  virtual void v5(void);  virtual void v6(void);  virtual void v7(void);
    virtual void v8(void);  virtual void v9(void);  virtual void v10(void); virtual void v11(void);
    virtual void v12(void); virtual void v13(void); virtual void v14(void); virtual void v15(void);
    virtual void v16(void); virtual void v17(void); virtual void v18(void); virtual void v19(void);
    virtual void v20(void); virtual void v21(void); virtual void v22(void); virtual void v23(void);
    virtual void v24(void); virtual void v25(void); virtual void v26(void); virtual void v27(void);
    virtual void v28(void); virtual void v29(int x);
};

struct Node {
    char p0[0x24];
    char* f24;
    int f28;
};

struct Loc {
    unsigned char a;
    int b;
};

struct Self : Iface {
    char p0[0xb0 - 4];
    int fb0;
    int fb4;
    char pb8[4];
    int fbc;
    int fc0;
    char pc4[0xd0 - 0xc4];
    int fd0;

    void sub_004430D0(int v);
    void sub_005EF620(void);
};

struct Str {
    int a,b;
    void sub_0043FEE0(char* s);
};

extern "C" char DAT_007d9d38[];
extern "C" char DAT_007b8c70[];
extern "C" int sub_00444540(int a, int b);
extern "C" void sub_0049AEC0(int p);
extern "C" int sub_007027CC(int a, int b, int c, int d, int e);
extern "C" int __cdecl sub_0049C3D0(void* p);
extern "C" void __cdecl sub_0049AFD0(int a, int b);
extern "C" void sub_0049AFB0(int a, int b);
extern "C" void sub_0049CD30(int a, const Str* b, int c, int d);

extern "C" void __fastcall sub_005EF690(Self* self, void* unused, int arg) {
    self->sub_004430D0(arg);
    self->fc0 = 0;
    if (self->fd0)
        self->fc0 = sub_00444540(self->fd0, 0);
    char* edi = 0;
    Node* n = (Node*)self->fc0;
    if (n)
        edi = n->f24;
    self->fb0 = 0;
    if (n)
        self->fb0 = sub_007027CC(sub_00444540(n->f28, 0), 0, (int)DAT_007b8c70, (int)DAT_007d9d38, 0);
    if (self->fbc) {
        sub_0049AEC0(self->fbc);
        self->fbc = 0;
    }
    if (edi && *edi) {
        Loc loc;
        loc.b = 2;
        loc.a = 1;
        self->fbc = sub_0049C3D0(&loc);
        sub_0049AFD0(self->fbc, 1);
        sub_0049AFB0(self->fbc, 1);
        Str s;
        s.sub_0043FEE0(edi);
        sub_0049CD30(self->fbc, &s, self->fb4, 0);
    }
    self->v29(self->fb4);
    self->sub_005EF620();
}

// ============================================================================
// [VERIFIED] LocatableSoundObject::vfunc_08 (0x005EF7E0, 740 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Updates linked playback state and maintains nearby candidate slots by comparing each object's distance from the player.
// ============================================================================
// bin: pc
// va: 0x005EF7E0
// what: Updates linked playback state and maintains nearby candidate slots by comparing each object's distance from the player.
// tool: gpt-6.1-sol
// how: read

namespace math { struct Vector { float x; float y; float z; float sub_00401880(); }; }


struct Obj {
    char _0[0x64];
    bool sub_00572880();
    math::Vector pos;
};

struct Self {
    char _0[0xb4];
    math::Vector* b4;
    unsigned long _b8;
    void* bc;
    long _c0;
    float c4;
    int c8;
    char _cc[8];
    unsigned char d4;
    unsigned char d5;
    unsigned char d6;
    void sub_005EF620();
    void sub_005EF7E0(void* arg);
};

extern "C" {
    bool sub_0049AF90(void* p);
    void sub_0049AF70(void* p, int n);
    bool sub_0049B020(void* p);
    void sub_0049AF50(void* p, int* q, bool b);
    extern unsigned char DAT_007da9e4;
    extern int DAT_0081cc08;
    extern Obj* DAT_00825a78;
    extern Self* DAT_0082b49c[3];
    extern int DAT_0082b4ac;
    extern Self* DAT_0082b4a8;
    extern float DAT_00745edc;
    extern float DAT_00732b88;
    extern float DAT_0072f994;
}

void Self::sub_005EF7E0(void* arg) {
    if (!bc) return;
    bool flagA = sub_0049AF90(bc);
    if (!(d4 && d5 && d6)) {
        if (flagA) sub_0049AF70(bc, 500);
    }
    if (!d4 || !d6) return;
    if (DAT_0081cc08 == c8) return;
    if (DAT_007da9e4) sub_005EF620();
    if (d5 && !flagA) {
        bool result = sub_0049B020(bc);
        sub_0049AF50(bc, &c8, !result);
    }
    d5 = 0;
    math::Vector vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    Obj* obj = DAT_00825a78;
    if (obj) {
        vec.x = obj->pos.x;
        vec.y = obj->pos.y;
        vec.z = obj->pos.z;
    }
    float dx = vec.x - b4->x;
    float dy = vec.y - b4->y;
    float dz = vec.z - b4->z;
    float dist2 = dx * dx + dy * dy + dz * dz;
    bool flagB = !(c4 < DAT_0072f994) && !(dist2 < c4 * c4);
    int idx;
    if (!flagB && !sub_0049B020(bc)) {
        idx = DAT_0082b4ac;
        Self* cur = DAT_0082b49c[idx];
        if (cur == 0) {
            DAT_0082b49c[idx] = this;
        } else {
            math::Vector delta;
            delta.x = vec.x - cur->b4->x;
            delta.y = vec.y - cur->b4->y;
            delta.z = vec.z - cur->b4->z;
            float magSqr = delta.sub_00401880();
            if (magSqr>dist2) DAT_0082b49c[idx] = this;
        }
    } else {
        if (!flagB) {
            bool flagC = DAT_00825a78->sub_00572880() && !(dist2 < DAT_00745edc);
            if (flagC == 0) {
                Self* cur = DAT_0082b4a8;
                float magSqr = DAT_00732b88;
                if (cur) {
                    math::Vector delta;
                    delta.x = vec.x - cur->b4->x;
                    delta.y = vec.y - cur->b4->y;
                    delta.z = vec.z - cur->b4->z;
                    magSqr = delta.sub_00401880();
                }
                if (magSqr>dist2) DAT_0082b4a8 = this;
            }
        }
        idx = DAT_0082b4ac;
    }
    if (DAT_0082b49c[idx] != this) return;
    float maxSqr = 0.0f;
    for (unsigned i = 0; i < 3; ++i) {
        Self* cand = DAT_0082b49c[i];
        if (!cand) {
            DAT_0082b4ac = i;
            return;
        }
        float ex = vec.x - cand->b4->x;
        float ey = vec.y - cand->b4->y;
        float ez = vec.z - cand->b4->z;
        float magSqr = ex * ex + ey * ey + ez * ez;
        if (magSqr > maxSqr) {
            maxSqr = magSqr;
            DAT_0082b4ac = i;
        }
    }
}

