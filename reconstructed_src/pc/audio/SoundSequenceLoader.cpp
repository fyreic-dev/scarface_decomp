// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SoundSequenceLoader.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SoundSequenceLoader::vfunc_03 (0x00480A80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SoundSequenceLoader::vfunc_03 (0x00480A80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0043D6E0(void);
extern "C" void __cdecl sub_006EC630(int);

class SoundSequenceLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SoundSequenceLoader* vfunc_03(int a1);
};

SoundSequenceLoader* SoundSequenceLoader::vfunc_03(int a1)
{
    sub_0043D6E0();
    if (a1 & 1) {
        sub_006EC630((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] SoundSequenceLoader::vfunc_04 (0x004811F0, 634 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves a name to a hash, reuses or loads an object, outputs its wrapper and ID, and sets a field according to matching node keys.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004811F0.cpp --va 0x004811F0 --bin pc --match sub_004811F0
// bin: pc
// what: Resolves a name to a hash, reuses or loads an object, outputs its wrapper and ID, and sets a field according to matching node keys.
// va: 0x004811F0
// tool: floor-recovery
// how: read

extern "C" int sub_006EDCA0();
extern "C" void sub_0047C680();
extern "C" char DAT_00738E9C[];
extern "C" char DAT_00738E98[];
void* sub_004A6C30(unsigned);
void sub_004A6C60(void*);
int sub_006DC190(unsigned, int);

struct Q {
    int a, b, c, d;
    Q(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct Class_006EDB60 { char data[0x24]; ~Class_006EDB60(); };
struct Class_006EDEA0_and_006EDB60 : Class_006EDB60 { Class_006EDEA0_and_006EDB60(const char*); };
struct Class_006EDCB0 { int m0; bool m4; Class_006EDCB0(Class_006EDB60*, bool); };
struct D { Class_006EDCB0* b; Q* q; void (*fn)(); };

struct Class_006EBBD0 { int a, b, c; ~Class_006EBBD0(); unsigned sub_006EB6D0() const; };
struct Class_006EB7A0 : Class_006EBBD0 { Class_006EB7A0(const char*, int); };

struct Node { char pad[0x10]; int f10; };
struct T {
    virtual void AddRef();
    virtual void Release();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void Load(D*);
    char pad[0x14];
    int f18; int f1c; int f20; int f24;
    Node* sub_006ED5A0();
    Node* sub_006ED5B0(Node*);
};
struct Mgr { virtual void v0(); virtual T* Find(long long*); };
struct Class_004A6C40 { static void* operator new(unsigned n) { return sub_004A6C30(n); } static void operator delete(void*); };
struct Class_004A7220 : public Class_004A6C40 {
    virtual void AddRef();
    char pad[0x34];
    Class_004A7220(T*);
    
    
};
struct Mgr2 { Class_004A7220* sub_004A6F50(long long*); };

extern "C" Mgr* DAT_00811D78;
extern "C" Mgr2* DAT_0081CDAC;

bool sub_00480A00(D*, long long*);
T* sub_00481130(long long*);

__forceinline int MakeUID(const char* str) {
    Class_006EB7A0 s(str, 0);
    unsigned c = s.sub_006EB6D0();
    return sub_006DC190(c, 0);
}

void __stdcall sub_004811F0(Class_004A7220** out1, int* out2, const char* name, int a4, int a5) {
    Q q(sub_006EDCA0(), sub_006EDCA0(), sub_006EDCA0(), sub_006EDCA0());
    Class_006EDEA0_and_006EDB60 a(name);
    Class_006EDCB0 b(&a, false);
    D d = { &b, &q, sub_0047C680 };
    long long uid = 0;
    if (!sub_00480A00(&d, &uid)) return;
    T* found = sub_00481130(&uid);
    T* x = DAT_00811D78->Find(&uid);
    x->AddRef();
    if (found) {
        T* old = x;
        x = 0;
        Class_004A7220* w = DAT_0081CDAC->sub_004A6F50(&uid);
        if (w) {
            w->AddRef();
            *out1 = w;
            *out2 = (int)uid;
        } else {
            x = found;
            found->AddRef();
        }
        old->Release();
    } else {
        x->Load(&d);
    }
    if (x) {
        Class_004A7220* w = new Class_004A7220(x);
        w->AddRef();
        *out1 = w;
        *out2 = x->f18;
        Node* n = x->sub_006ED5A0();
        int h1 = MakeUID(DAT_00738E9C);
        int h2 = MakeUID(DAT_00738E98);
        while (n) {
            if (h1 == n->f10) x->f24 = 0x102;
            else if (h2 == n->f10) x->f24 = 0x103;
            n = x->sub_006ED5B0(n);
        }
        x->Release();
    }
}

