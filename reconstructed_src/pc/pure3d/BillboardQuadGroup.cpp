// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/BillboardQuadGroup.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroup::vfunc_17 (0x00696750, 9 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::BillboardQuadGroup::vfunc_16 (Proto 0x0022BBF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BillboardQuadGroup::vfunc_17 (Proto 0x00696750, 9 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00763FFC;

namespace pure3d {

class BillboardQuadGroup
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
    virtual float vfunc_17(int a1, int a2);
};

float BillboardQuadGroup::vfunc_17(int a1, int a2)
{
    return DAT_00763FFC;
}

}

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroup::vfunc_10 (0x00697170, 92 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::BillboardQuadGroup::vfunc_10 (Proto 0x0022C1F0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00697170
// what: Replaces the billboard group's shader, swapping references, and sets a flag when the new one's mode byte is one of seven values.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual int Unk_00();
};
struct VObject2 {
    virtual void Unk_00();
    virtual int Unk_01();
};

extern "C" void __fastcall sub_00697170(char* value, int unused, int obj)
{
    int value2;
    if (obj != 0) {
        value2 = ((VObject*)obj)->Unk_00();
    }
    int ptr = *(int*)((char*)(int)value + 0x7c);
    if (ptr != 0) {
        value2 = ((VObject2*)ptr)->Unk_01();
    }
    *(int*)((char*)(int)value + 0x7c) = obj;
    if (obj != 0) {
        *(unsigned char*)&value2 = *(unsigned char*)((char*)obj + 0x14);
        if ((unsigned char)value2 == 1 || !((unsigned char)value2 != 2 && ((unsigned char)value2 != 3 && ((unsigned char)value2 != 7 && ((unsigned char)value2 != 4 && ((unsigned char)value2 != 5 && (unsigned char)value2 != 6)))))) {
            *(int*)((char*)(int)value + 0xc) = 1;
            return;
        }
    }
    *(int*)((char*)(int)value + 0xc) = 0;
    return;
}

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroup::vfunc_14 (0x00698880, 24 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards the given value, with a fixed tag, to an interface held by a holder object.
// ============================================================================
// bin: pc
// va: 0x00698880
// what: Forwards the given value, with a fixed tag, to an interface held by a holder object.
// tool: claude-haiku
class IFace_00698880
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7(int a, int b) {}
};

class Holder_00698880
{
public:
    char m_pad00[0x0c];
    IFace_00698880* m_0c;
};

class Class_00698880
{
public:
    void sub_00698880(int a1);
    char m_pad00[0x7c];
    Holder_00698880* m_7c;
};

void Class_00698880::sub_00698880(int a1)
{
    Holder_00698880* h = m_7c;
    int a2 = a1;
    h->m_0c->v7(0x45444146, a2);
}

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroup::vfunc_12 (0x006988A0, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns bit 2 of the flags byte at +0x16 of the object pointed to at +0x7C, or false when the pointer is null.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006988A0.cpp --va 0x006988A0 --bin pc --match 'vfunc_12@BillboardQuadGroup@pure3d@@'
// bin: pc
// va: 0x006988A0
// what: Returns bit 2 of the flags byte at +0x16 of the object pointed to at +0x7C, or false when the pointer is null.
// how: twin
// unit: byte twin of xb 0x0027C220 (xb_0027C220): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

namespace pure3d {

struct Shader_006988A0
{
    char m_pad00[0x16];
    unsigned char m_Bits01 : 2;
    unsigned char m_Bit2 : 1; // +0x16 bit 2
};

class BillboardQuadGroup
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
    virtual bool vfunc_12();
    char m_pad04[0x78];
    Shader_006988A0* m_Field7C; // +0x7C
};

bool BillboardQuadGroup::vfunc_12()
{
    if (m_Field7C)
        return m_Field7C->m_Bit2;
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroup::vfunc_08 (0x00698940, 671 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Draws the element list through a shared stream using camera matrices and a computed blend value, restoring modified device state.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00698940.cpp --va 0x00698940 --bin pc --match sub_00698940@Self
// bin: pc
// what: Draws the element list through a shared stream using camera matrices and a computed blend value, restoring modified device state.
// va: 0x00698940
// tool: claude-haiku
// how: read

#define V(n) virtual void f##n();
#define V10(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7) V(n##8) V(n##9)

struct Matrix { float m[16]; };
struct Stream;

struct Obj100 {
    V10(0) V(10) V(11) V(12) V(13)
    virtual float Get();
    V(15) V(16)
    virtual bool Has();
};

struct Device {
    V10(0) V10(1) V10(2) V(30) V(31)
    virtual Stream* Begin(void*, int, int, int, int);
    virtual void End(Stream*);
    V(34) V(35) V(36) V(37) V(38) V(39) V10(4) V10(5)
    V(60) V(61) V(62) V(63) V(64) V(65) V(66) V(67)
    virtual void SetA(int);
    virtual int GetA();
    virtual void SetB(bool);
    virtual bool GetB();
    V(72) V(73) V(74) V(75) V(76) V(77) V(78) V(79)
    V(80) V(81) V(82) V(83) V(84) V(85)
    virtual void SetC(bool);
    virtual bool GetC();
    V(88) V(89) V10(9)
    virtual Obj100* GetObj(int);
};

struct Obj2 {
    V10(0) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
    virtual void v18(int);
    V(19) V(20) V(21) V(22)
    virtual void v23(int);
};
struct G2 { Obj2* obj; };

struct CamObj {
    V10(0) V(10) V(11) V(12) V(13) V(14)
    virtual Matrix* v15();
    virtual Matrix* v16();
};
struct Cam {
    char pad[0x18];
    CamObj* f18;
    Matrix* GetA() { return f18->v16(); }
    Matrix* GetB() { return f18->v15(); }
};
struct Ctx {
    Matrix* sub_0067E7E0();
    Cam* sub_004979A0();
};

extern "C" Device* DAT_00831684;
extern "C" G2* DAT_00831688;
extern "C" Ctx* DAT_00831690;

struct Elem {
    void sub_006968B0(Stream*, Matrix*, Matrix*, Matrix*, float, int);
};
struct P7c {
    char pad[0xc];
    void* fc;
    void* Get() const { return fc; }
};
struct Vec {
    Elem** m_begin;
    Elem** m_end;
    unsigned size() const { return m_end - m_begin; }
    Elem** begin() { return m_begin; }
    Elem*& operator[](unsigned n) { return *(begin() + n); }
};

struct Self {
    V10(0) V(10) V(11) V(12) V(13) V(14) V(15) V(16)
    virtual float v17(Matrix*, Matrix*);
    char pad[0x74];
    int f78;
    P7c* f7c;
    bool f80;
    bool f81;
    unsigned char f82;
    Vec vec;
    float sub_00698360();
    void sub_00698940();
};

void Self::sub_00698940() {
    if (vec.size() > 0) {
        float f = 1.0f;
        if (f82 == 1) {
            float a = DAT_00831684->GetObj(0x200300)->Get();
            f = sub_00698360() * (1.0f - a);
        } else {
            Obj100* o = DAT_00831684->GetObj(0x200300);
            if (o && o->Has()) f = 1.0f - o->Get();
        }
        bool saved1 = DAT_00831684->GetB();
        if (saved1 != f81) DAT_00831684->SetB(f81);
        int saved2 = DAT_00831684->GetA();
        if (!f80 && saved2 != 1) DAT_00831684->SetA(1);
        bool saved3 = DAT_00831684->GetC();
        if (saved3) DAT_00831684->SetC(false);
        Matrix m1 = *DAT_00831690->sub_0067E7E0();
        Matrix m2 = *DAT_00831690->sub_004979A0()->GetA();
        Matrix m3 = *DAT_00831690->sub_004979A0()->GetB();
        f *= v17(&m1, &m2);
        DAT_00831688->obj->v23(0);
        Stream* s = DAT_00831684->Begin(f7c->Get(), 0, 0x2021, vec.size() * 6, 0);
        for (int i = 0; i < vec.size(); i++) {
            vec[i]->sub_006968B0(s, &m1, &m2, &m3, f, f78);
        }
        DAT_00831684->End(s);
        DAT_00831688->obj->v18(0);
        if (saved3) DAT_00831684->SetC(true);
        if (!f80 && saved2 != 1) DAT_00831684->SetA(saved2);
        if (saved1 != f81) DAT_00831684->SetB(saved1);
    }
}

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroup::vfunc_03 (0x00698C90, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BillboardQuadGroup::vfunc_03 (0x00698C90, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006988C0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class BillboardQuadGroup
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual BillboardQuadGroup* vfunc_03(int a1);
};

BillboardQuadGroup* BillboardQuadGroup::vfunc_03(int a1)
{
    sub_006988C0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

