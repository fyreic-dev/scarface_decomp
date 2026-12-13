// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FourWheelerPhysicsTemplate.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FourWheelerPhysicsTemplate::vfunc_00 (0x006293B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FourWheelerPhysicsTemplate::vfunc_00 (0x006293B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DF84[];

class FourWheelerPhysicsTemplate
{
public:
    virtual void* vfunc_00();
};

void* FourWheelerPhysicsTemplate::vfunc_00()
{
    return DAT_0082DF84;
}

// ============================================================================
// [VERIFIED] FourWheelerPhysicsTemplate::vfunc_01 (0x006293C0, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006293C0.cpp --va 0x006293C0 --bin pc --match 'vfunc_01@FourWheelerPhysicsTemplate@@|vfunc_01@FourWheelerPhysicsTemplate@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x006293C0
// unit: same source as xb 0x0020BE10 (FourWheelerPhysicsTemplate::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as FourWheelerPhysicsTemplate::vfunc_01 (Proto 0x001D08F0), which was matched first;
// its addresses and names were swapped for this function's.
// FourWheelerPhysicsTemplate::vfunc_01 (Proto 0x0020BE10, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FourWheelerPhysicsTemplate
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
};

int FourWheelerPhysicsTemplate::vfunc_01(int a1)
{
    return (int)this + ((((a1 >= 4) - 1) & a1) * 2) + 4;
}

// ============================================================================
// [VERIFIED] FourWheelerPhysicsTemplate::vfunc_01 (0x00629410, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FourWheelerPhysicsTemplate::vfunc_01 (0x00629410, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006293E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class FourWheelerPhysicsTemplate
{
public:
    virtual void vfunc_00();
    virtual FourWheelerPhysicsTemplate* vfunc_01(int a1);
};

FourWheelerPhysicsTemplate* FourWheelerPhysicsTemplate::vfunc_01(int a1)
{
    sub_006293E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] FourWheelerPhysicsTemplate::vfunc_04 (0x0062FC00, 277 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Refreshes the base and embedded settings and copies the derived values into the object.
// ============================================================================
// bin: pc
// va: 0x0062FC00
// what: Refreshes the base and embedded settings and copies the derived values into the object.
// how: read
// tool: gpt-6.1-sol
struct Base{void sub_0062AD70(void*);};
extern "C" void __fastcall sub_004E5580(void* self);
extern "C" void* __cdecl sub_00444540(void* a, int b);
extern "C" void* __cdecl sub_007027CC(void* a, int b, void* c, void* d, int e);
struct Handle{void sub_004BF5B0(void*);};
extern "C" void __cdecl sub_0062F9E0(void* a, void* b, void* c, void* d);
extern "C" void __cdecl sub_0061C170(void* a, void* b, void* c, void* d);
extern "C" void __cdecl sub_0062FA60(void* a, void* b, void* c, void* d);
extern "C" void __cdecl sub_0062E1E0(void* a, void* b, void* c, void* d);
extern "C" void __cdecl sub_0062FAE0(void* a, void* b, void* c, void* d);
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007D9BD8[];
extern "C" char DAT_00763198[];
extern "C" char DAT_0076317C[];
extern "C" char DAT_00763160[];
extern "C" char DAT_0076314C[];
extern "C" char DAT_00763130[];
extern "C" void* DAT_007E9618;
extern "C" float DAT_00745E2C;

extern "C" void __fastcall sub_0062FC00(void* selfv, void* dummy, void* p) {
    char* self = (char*)selfv;
    ((Base*)self)->sub_0062AD70(p);
    sub_004E5580(self + 0x70);
    void* t = *(void**)(self + 0x2f4);
    if (t && *(char*)t != 0) {
        void* r = sub_00444540(t, 0);
        void* r2 = sub_007027CC(r, 0, DAT_007B8C70, DAT_007D9BD8, 0);
        ((Handle*)(self+0x2f8))->sub_004BF5B0(r2);
    }
    sub_0062F9E0(*(void**)(self + 0x2fc), self + 0x300, self + 0x2e0, DAT_00763198);
    sub_0061C170(*(void**)(self + 0x2ec), self + 0x2f0, self + 0xf8, DAT_0076317C);
    sub_0062FA60(*(void**)(self + 0x304), self + 0x308, self + 0x104, DAT_00763160);
    sub_0062E1E0(*(void**)(self + 0x30c), self + 0x310, self + 0x2e4, DAT_0076314C);
    void* q = *(void**)(self + 0x314);
    if (!q) q = DAT_007E9618;
    sub_0062FAE0(q, self + 0x318, self + 0x2e8, DAT_00763130);
    float v = *(volatile float*)(self + 0x8c) * DAT_00745E2C;
    *(unsigned int*)(self + 0x28) = *(unsigned int*)(self + 0x8c);
    *(float*)(self + 0x2c) = v;
}

// ============================================================================
// [VERIFIED] FourWheelerPhysicsTemplate::vfunc_00 (0x006936B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: FourWheelerPhysicsTemplate: Always returns 4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006936B0.cpp --va 0x006936B0 --bin pc --match 'vfunc_00@FourWheelerPhysicsTemplate@@|vfunc_00@FourWheelerPhysicsTemplate@'
// bin: pc
// va: 0x006936B0
// what: FourWheelerPhysicsTemplate: Always returns 4.
// how: twin
// unit: byte twin of xb 0x0027A200 (FourWheelerPhysicsTemplate::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as DramaticCamera::vfunc_38 (Proto 0x001D08E0), which was matched first;
// its addresses and names were swapped for this function's.
// FourWheelerPhysicsTemplate::vfunc_00 (Proto 0x0027A200, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FourWheelerPhysicsTemplate
{
public:
    virtual int vfunc_00();
};

int FourWheelerPhysicsTemplate::vfunc_00()
{
    return 4;
}

