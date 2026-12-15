// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CharacterRenderable.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::CharacterRenderable::vfunc_13 (0x0046C5F0, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a copy of the three-number vector at +0xB0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0046C5F0.cpp --va 0x0046C5F0 --bin pc --match 'vfunc_13@CharacterRenderable@renderer@@|vfunc_13@CharacterRenderable@renderer@'
// bin: pc
// va: 0x0046C5F0
// what: Returns a copy of the three-number vector at +0xB0.
// how: twin
// unit: byte twin of xb 0x00050D70 (renderer::CharacterRenderable::vfunc_13): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'return a vector field', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

struct Vector_0046C5F0 { float x, y, z; };

class Class_0046C5F0
{
public:
    Vector_0046C5F0 sub_0046C5F0();
    char m_pad00[0xB0];
    Vector_0046C5F0 m_FieldB0; // +0xB0
};

Vector_0046C5F0 Class_0046C5F0::sub_0046C5F0()
{
    return m_FieldB0;
}

// ============================================================================
// [VERIFIED] renderer::CharacterRenderable::vfunc_10 (0x0046C620, 15 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0046C620
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0046C620.cpp --va 0x0046C620 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@CharacterRenderable@renderer@@|vfunc_10@CharacterRenderable@renderer@' --size 15

// unit: same source as xb 0x00050DA0 (renderer::CharacterRenderable::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::CharacterRenderable::vfunc_10 (0x00050DA0, 16 bytes)

extern "C" int __cdecl sub_004740F0(void);

namespace renderer {

class CharacterRenderable {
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
    char m_pad04[0x80];
    int m_Field84; // +0x84
};

void CharacterRenderable::vfunc_10() {
    int value;

    value = m_Field84;
    if (value) {
        sub_004740F0();
    }
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::CharacterRenderable::vfunc_09 (0x0046C8F0, 218 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up an object at a transformed position and updates the cached reference and flags.
// ============================================================================
// bin: pc
// va: 0x0046C8F0
// what: Looks up an object at a transformed position and updates the cached reference and flags.
// how: read
// tool: gpt-6.1-sol
class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual VObj* v13();
};

struct Blob { int d[16]; };
struct V3 { int x, y, z; };
struct Ret { char pad[0x10]; Blob* data; };

extern "C" VObj* __stdcall sub_00473FC0(int a);
extern "C" void __stdcall sub_006614D0(Blob* out, void* in);

class Class_0045FA50
{
public:
    VObj* sub_0045FA50(V3 v, unsigned char* f);
};
extern "C" Class_0045FA50* DAT_008111CC;

class Class_0046C8F0
{
public:
    void sub_0046C8F0(int a1);
    char p0[0x10];
    VObj* volatile m10;
    char p1[0x81 - 0x14];
    unsigned char b81;
    char p2[0xb0 - 0x82];
    V3 w;
};

void Class_0046C8F0::sub_0046C8F0(int a1)
{
    b81 |= 2;
    VObj* o = sub_00473FC0(0);
    Ret* r = (Ret*)o->v13();
    Blob local = *r->data;
    sub_006614D0(&local, p1);
    w.x = local.d[12];
    w.y = local.d[13];
    w.z = local.d[14];
    unsigned char f;
    f = 0;
    VObj* esi = DAT_008111CC->sub_0045FA50(w, &f);
    unsigned char t = (unsigned char)((b81 ^ f) & 1);
    b81 ^= t;
    if (esi != m10) {
        VObj* old = m10;
        if (old) {
            old->v1();
            m10 = 0;
        }
        if (esi) esi->v0();
        old = m10;
        if (old) old->v1();
        m10 = esi;
    }
}

// ============================================================================
// [VERIFIED] renderer::CharacterRenderable::vfunc_03 (0x0046CA60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::CharacterRenderable::vfunc_03 (0x0046CA60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0046C860(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class CharacterRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual CharacterRenderable* vfunc_03(int a1);
};

CharacterRenderable* CharacterRenderable::vfunc_03(int a1)
{
    sub_0046C860();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::CharacterRenderable::vfunc_12 (0x00473B40, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies a transform matrix into the renderable and sets its update flag.
// ============================================================================
// bin: pc
// va: 0x00473B40
// what: Copies a transform matrix into the renderable and sets its update flag.
// tool: gemini-4 (high effort)
struct Mat4x4 {
    float m[16];
};

namespace renderer {
class CharacterRenderable {
public:
    unsigned char pad04[0x10];
    Mat4x4 m_mat;
    unsigned char pad54[0x2C];
    unsigned int m_flags;

    virtual void vfunc_12(const Mat4x4* mat);
};

void CharacterRenderable::vfunc_12(const Mat4x4* mat) {
    m_mat = *mat;
    m_flags |= 0x200;
}
}

// ============================================================================
// [VERIFIED] renderer::CharacterRenderable::vfunc_08 (0x00473C20, 92 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets a flag bit from its argument and calls a function on every element it holds.
// ============================================================================
// bin: pc
// va: 0x00473C20
// what: Sets a flag bit from its argument and calls a function on every element it holds.
// tool: GPT-6 Astra for fyreic

struct Object
{
    int sub_00458EC0(int);
};

struct Byte80
{
    unsigned char m_Low : 4;
    unsigned char m_Flag : 1;
    unsigned char m_High : 3;
};

namespace renderer {

class CharacterRenderable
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
    virtual void vfunc_08(int a1);
    char m_pad04[0x54];
    int m_Field58; // +0x58
    int m_Field5C; // +0x5C
    char m_pad60[0x20];
    Byte80 m_Field80; // +0x80
};

void CharacterRenderable::vfunc_08(int a1)
{
    int count;
    int offset;
    int remaining;

    int* p58 = &m_Field58;
    m_Field80.m_Flag = a1;
    count = (p58[1] - p58[0]) / 48;
    if (count > 0) {
        offset = 0;
        remaining = count;
        do {
            ((Object*)(p58[0] + offset + 12))->sub_00458EC0(a1);
            offset += 48;
            remaining -= 1;
        } while (remaining);
    }
}

}

// ============================================================================
// [VERIFIED] renderer::CharacterRenderable::vfunc_14 (0x00473C80, 60 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the embedded member's handler for every stored entry.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00473C80.cpp --va 0x00473C80 --bin pc --match sub_00473C80@Obj
// bin: pc
// what: Runs the embedded member's handler for every stored entry.
// va: 0x00473C80
// tool: gpt-6.1-sol
// how: read

struct Elem{void sub_00458EA0();};
struct Entry {char pad[12];Elem e;char tail[35];};
template<class T>struct Vector { T*first,*last,*cap;int size()const{return last-first;}T&operator[](int i){return first[i];}};
struct Obj{char pad[0x58];Vector<Entry> v;void sub_00473C80();};
void Obj::sub_00473C80(){int n=v.size();if(n>0){for(int i=0;i<n;i++)v[i].e.sub_00458EA0();}}

