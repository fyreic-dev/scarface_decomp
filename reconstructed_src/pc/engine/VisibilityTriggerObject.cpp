// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VisibilityTriggerObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VisibilityTriggerObject::vfunc_00 (0x00642BD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VisibilityTriggerObject::vfunc_00 (0x00642BD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082FE0C[];

class VisibilityTriggerObject
{
public:
    virtual void* vfunc_00();
};

void* VisibilityTriggerObject::vfunc_00()
{
    return DAT_0082FE0C;
}

// ============================================================================
// [VERIFIED] VisibilityTriggerObject::vfunc_01 (0x00642CA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VisibilityTriggerObject::vfunc_01 (0x00642CA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00642BE0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VisibilityTriggerObject
{
public:
    virtual void vfunc_00();
    virtual VisibilityTriggerObject* vfunc_01(int a1);
};

VisibilityTriggerObject* VisibilityTriggerObject::vfunc_01(int a1)
{
    sub_00642BE0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VisibilityTriggerObject::vfunc_04 (0x00642D10, 414 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, rebuilds a registered object from up to 20 vector properties and a float, links it to this object, and clears processed properties.
// ============================================================================
// bin: pc
// va: 0x00642D10
// what: When enabled, rebuilds a registered object from up to 20 vector properties and a float, links it to this object, and clears processed properties.
// tool: gpt-6.2-sol
// how: read

struct Vec3 { int x, y, z; };

extern "C" {
void __cdecl sub_004BDBA0(void*);
void* __cdecl sub_004C11A0(void*, const char*);
float __cdecl sub_004C0880(const char*);
void* __cdecl sub_004BDB10(int, Vec3*, unsigned, void*);
unsigned __cdecl strlen(const char*);
void sub_00642CC0();
extern const char DAT_0075cfe8[];
extern const char DAT_0075cfe0[];
extern const char DAT_007637a8[];
extern const char DAT_0075a118[];
extern "C" __declspec(dllimport) int __cdecl sprintf(char*, const char*, ...);
}

struct Class_00642D10 {
    void sub_00642D10(bool flag);
    void sub_004444D0(bool);
    const char* sub_00444310(const char*, int);
    void sub_004453D0(const char*, int, int);
    char pad[0x20];
    void* field20;
};

void Class_00642D10::sub_00642D10(bool flag)
{
    sub_004444D0(flag);
    if (!flag) return;
    if (field20) {
        sub_004BDBA0(field20);
        field20 = 0;
    }
    int n = 0;
    volatile bool ok = true;
    union { unsigned bits; float value; } m;
    m.bits = n;
    volatile unsigned storedLength;
    Vec3 out;
    char buf[256];
    Vec3 arr[20];
    Vec3* p = arr;
    do {
        if (n>=20) break;
        sprintf(buf, DAT_0075cfe8, n);
        const char* s = sub_00444310(buf, 0);
        if (s) {
            unsigned len = strlen(s);
            storedLength=len;
            if (len) {
                register Vec3* dst = p;
                n += 1;
                p++;
                *dst = *(Vec3*)sub_004C11A0(&out, s);
            } else ok = false;
        } else ok = false;
        sub_004453D0(buf, 0, 0);
    } while (ok);
    const char* s = sub_00444310(DAT_0075cfe0, 0);
    if (s) {
        unsigned len = strlen(s);
        storedLength=len;
        if (len) m.value=sub_004C0880(s);
    }
    sub_004453D0(DAT_0075cfe0, 0, 0);
    if (n > 0) {
        field20 = sub_004BDB10(n, arr, m.bits, (void*)sub_00642CC0);
    }
    if (field20) *(Class_00642D10**)field20 = this;
    if (sub_00444310(DAT_007637a8, 0)) sub_004453D0(DAT_007637a8, 0, 0);
    if (sub_00444310(DAT_0075a118, 0)) sub_004453D0(DAT_0075a118, 0, 0);
}

