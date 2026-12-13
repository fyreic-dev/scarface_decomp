// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PresentationManager.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PresentationManager::vfunc_00 (0x004F3680, 326 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles a message after checking shared state and updates the pending mode.
// ============================================================================
// bin: pc
// va: 0x004F3680
// what: Handles a message after checking shared state and updates the pending mode.
// how: read
// tool: claude-haiku
struct Ext {
    bool sub_004E87C0();
    bool sub_005A5260(int);
    bool sub_005A5190();
    int sub_005A52B0(int);
    void sub_005A59E0(const char*, float, const char*);
};

struct Sub { int a, b, c, d; };
struct Msg { int a, b, c; };
struct Obj2 { char pad[0x60]; unsigned char flags; };
struct Q { char pad[0x7c]; unsigned char b; };

extern "C" Ext* DAT_00822af8;
extern "C" Ext* DAT_00827508;
extern "C" Obj2* DAT_0082a2a8;
extern "C" char DAT_0073e070;
extern "C" char DAT_0073e03c;
extern "C" char DAT_0073e004;

struct Self {
    char pad0[0x40];
    int m40;
    int m44;
    int m48;
    Sub* m4c;
    Sub* m50;
    char pad54[0x20];
    unsigned char b74;
    int m78;

    void sub_004F3680(unsigned msg, Msg* m);
};

void Self::sub_004F3680(unsigned msg, Msg* m) {
    if (msg == 0xc3) {
        Ext* o = DAT_00822af8;
        if (o && o->sub_004E87C0()) return;
        Ext* p = DAT_00827508;
        if (p && !p->sub_005A5260(0x1a)) return;
        if (this->m40 == 1) return;
        if (!m) return;
        Ext* esi = DAT_00827508;
        Obj2* edi = DAT_0082a2a8;
        int eax = esi->sub_005A52B0(0x4f);
        int c = m->c;
        if (c == 0 || c == 1) {
            if (edi && eax && ((edi->flags & 8) || ((Q*)eax)->b != 0)) {
                this->b74 = 1;
                this->m78 = m->c;
                return;
            }
        }
        if (esi) esi->sub_005A59E0(&DAT_0073e03c, 0.2f, &DAT_0073e070);
        if (this->m40 != 1) this->m44 = 1;
        if (this->m4c) this->m4c->d = m->c;
    } else if (msg == 0xcb) {
        Ext* esi = DAT_00827508;
        if (esi) {
            if (esi->sub_005A5190()) return;
            if (!esi->sub_005A5260(-1)) return;
        }
        Ext* o = DAT_00822af8;
        if (o && o->sub_004E87C0()) return;
        if (esi) esi->sub_005A59E0(&DAT_0073e004, 0.2f, 0);
        if (this->m40 != 2) this->m44 = 2;
        if (this->m50) this->m50->d = m->c;
    }
}

// ============================================================================
// [VERIFIED] PresentationManager::vfunc_00 (0x004F45D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PresentationManager::vfunc_00 (0x004F45D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F43F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class PresentationManager
{
public:
    virtual PresentationManager* vfunc_00(int a1);
};

PresentationManager* PresentationManager::vfunc_00(int a1)
{
    sub_004F43F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PresentationManager::vfunc_01 (0x004F49B0, 85 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably handles a state event and returns a code depending on the current slot and object type.
// ============================================================================
// bin: pc
// va: 0x004F49B0
// what: Probably handles a state event and returns a code depending on the current slot and object type.
// tool: claude-haiku
struct Obj {
    char p00[4];
    int m04;
};

struct Self {
    char p00[0xc];
    int m0c;
    char p10[0x44 - 0x10];
    int m44;
    int m48;
    Obj* m4c[4];
    void sub_004F45F0(int a, int b, int c);
};

extern "C" int __fastcall sub_004F49B0(Self* self, int unused, int a, int n)
{
    self->sub_004F45F0(a, n, 0);
    if (n == 0x40 && self->m44 < 4) {
        if (self->m48 == 6 || self->m0c == 6) {
            Obj* o = self->m4c[self->m44];
            int t = o->m04;
            if (t == 4 || t == 0) {
                return 4;
            }
        }
        return 2;
    }
    return 4;
}

// ============================================================================
// [VERIFIED] PresentationManager::vfunc_02 (0x004F4A10, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// PresentationManager::vfunc_02 (0x004F4A10, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F45F0(void);

class PresentationManager
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

void PresentationManager::vfunc_02()
{
    sub_004F45F0();
}

// ============================================================================
// [VERIFIED] PresentationManager::vfunc_03 (0x004F4A20, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Hands its two arguments and 3 to 0x230080 of the same object; returns 4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F4A20.cpp --va 0x004F4A20 --bin pc --match 'vfunc_03@PresentationManager@'
// bin: pc
// va: 0x004F4A20
// what: Hands its two arguments and 3 to 0x230080 of the same object; returns 4.
// how: twin
// unit: byte twin of xb 0x00230470 (xb_00230470): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class PresentationManager
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1, int a2);
    void sub_004F45F0(int a1, int a2, int a3);
};

int PresentationManager::vfunc_03(int a1, int a2)
{
    sub_004F45F0(a1, a2, 3);
    return 4;
}

