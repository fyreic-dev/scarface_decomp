// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/d3dPrimStream.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_06 (0x00657970, 20 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls a virtual method with the first argument and zero for the second, returning its result.
// ============================================================================
// bin: pc
// va: 0x00657970
// what: Calls a virtual method with the first argument and zero for the second, returning its result.
// tool: claude-haiku
struct Iface_00657970
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual int v5(int a, int b, int c) { return 0; }
};

class Class_00657970
{
public:
    int sub_00657970(int a1, int a2, int a3, int a4, int a5);
};

int Class_00657970::sub_00657970(int a1, int a2, int a3, int a4, int a5)
{
    Iface_00657970* o = (Iface_00657970*)this;
    return o->v5(a1, a2, 0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_00 (0x006579D0, 37 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores three integers at the pointer held in its field at +8 and then calls sub_00657A00.
// ============================================================================
// bin: pc
// va: 0x006579D0
// what: Stores three integers at the pointer held in its field at +8 and then calls sub_00657A00.
// tool: GPT-6 Astra for fyreic

// pure3d::d3dPrimStream::vfunc_00 (PC 0x006579D0, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dPrimStream
{
public:
    virtual void vfunc_00(int a1, int a2, int a3);
    void sub_00657A00();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

void d3dPrimStream::vfunc_00(int a1, int a2, int a3)
{
    *(int*)m_Field08 = a1;
    *(int*)(m_Field08 + 4) = a2;
    *(int*)(m_Field08 + 8) = a3;
    sub_00657A00();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_01 (0x00657A80, 32 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Writes a normal's three numbers where the stream's normal pointer (+0x0C) points.
// ============================================================================
// bin: pc
// va: 0x00657A80
// what: Writes a normal's three numbers where the stream's normal pointer (+0x0C) points.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00657A80.cpp --va 0x00657A80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match '?Normal@' --size 32

// origin-what: Writes a normal's three numbers where the stream's normal pointer (+0x0C) points.
// origin-tool: the portal's starter code, named by claude-fable-5-2

struct Unk_00657A80 {
    int unk00; /* off 0x00 */
    int unk04; /* off 0x04 */
    int unk08; /* off 0x08 */
};

namespace pure3d {

class d3dPrimStream {
  public:
    virtual void vfunc_00();
    virtual int Normal(int a1, int a2, int a3);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

int d3dPrimStream::Normal(int arg0, int arg1, int arg2) {
    int result;

    ((Unk_00657A80 *)m_Field0C)->unk00 = arg0;
    ((Unk_00657A80 *)m_Field0C)->unk04 = arg1;
    result = m_Field0C;
    ((Unk_00657A80 *)m_Field0C)->unk08 = arg2;
    return result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_04 (0x00657AA0, 17 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a value into an array held by this object and returns the array.
// ============================================================================
// bin: pc
// va: 0x00657AA0
// what: Stores a value into an array held by this object and returns the array.
// tool: GPT-6 Astra for fyreic

// pure3d::d3dPrimStream::vfunc_04 (PC 0x00657AA0, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dPrimStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1, int a2);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int d3dPrimStream::vfunc_04(int a1, int a2)
{
    int t1;

    t1 = m_Field10;
    *(int*)(m_Field10 + (a2 * 4)) = a1;
    return t1;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_05 (0x00657AC0, 28 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Writes its two float arguments as a pair at the given index and returns that index.
// ============================================================================
// bin: pc
// va: 0x00657AC0
// what: Writes its two float arguments as a pair at the given index and returns that index.
// tool: GPT-6 Astra for fyreic

// pure3d::d3dPrimStream::vfunc_05 (PC 0x00657AC0, 28 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dPrimStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05(float a1, float a2, int a3);
    char m_pad04[0x10];
    int m_Field14; // +0x14
};

int d3dPrimStream::vfunc_05(float a1, float a2, int a3)
{
    *(float*)(m_Field14 + (a3 * 8)) = a1;
    *(float*)(m_Field14 + (a3 * 8) + 4) = a2;
    return a3;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_14 (0x00657AE0, 42 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Copies a three-value vertex into a buffer, writes a second value, and advances the primitive stream to the next vertex.
// ============================================================================
// bin: pc
// va: 0x00657AE0
// what: Copies a three-value vertex into a buffer, writes a second value, and advances the primitive stream to the next vertex.
// tool: claude-haiku
namespace pure3d {

class d3dBasePrimStream
{
public:
    void sub_00657A00();
};

}

class Class_00657AE0
{
public:
    void sub_00657AE0(int a1, int a2);
    char m_pad00[0x8];
    int* m_Field08; // +0x08
    char m_pad0C[0x4];
    int* m_Field10; // +0x10
};

void Class_00657AE0::sub_00657AE0(int a1, int a2)
{
    int* src = (int*)a1;
    int* dst = m_Field08;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    *m_Field10 = a2;
    ((pure3d::d3dBasePrimStream*)this)->sub_00657A00();
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_13 (0x00657B10, 56 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Copies two three-value vertices into two buffers and advances the primitive stream to the next vertex.
// ============================================================================
// bin: pc
// va: 0x00657B10
// what: Copies two three-value vertices into two buffers and advances the primitive stream to the next vertex.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00657B10.cpp --va 0x00657B10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@d3dPrimStream@pure3d@@|vfunc_13@d3dPrimStream@pure3d@' --size 56

namespace pure3d {

struct Unk_00657B10 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

class d3dBasePrimStream {
  public:
    void sub_00657A00();
};

class Class_00657B10 {
  public:
    void sub_00657B10(int arg0, int arg1);

    char m_pad00[0x8];       // +0x00
    Unk_00657B10 *m_Field08; // +0x08
    Unk_00657B10 *m_Field0C; // +0x0C
};

void Class_00657B10::sub_00657B10(int arg0, int arg1) {
    Unk_00657B10 *src0 = (Unk_00657B10 *)arg0;
    Unk_00657B10 *dst0 = m_Field08;
    dst0->unk00 = src0->unk00;
    dst0->unk04 = src0->unk04;
    dst0->unk08 = src0->unk08;

    Unk_00657B10 *src1 = (Unk_00657B10 *)arg1;
    Unk_00657B10 *dst1 = m_Field0C;
    dst1->unk00 = src1->unk00;
    dst1->unk04 = src1->unk04;
    dst1->unk08 = src1->unk08;

    ((d3dBasePrimStream *)this)->sub_00657A00();
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_12 (0x00657B50, 50 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// ============================================================================
// bin: pc
// va: 0x00657B50
// what: Writes one vertex with a position and a texture coordinate into the stream, and moves on.
// tool: Claude Fable 5.2

// pure3d::d3dPrimStream::vfunc_12 (PC 0x00657B50, 50 bytes)
namespace pure3d {

struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Vector2
{
    float u, v;
};

class d3dPrimStream
{
public:
    void vfunc_12(const Vector* position, const Vector2* uv);
    void vfunc_11(const Vector* position, unsigned int colour, const Vector2* uv);
    void sub_00657A00();     // d3dBasePrimStream::sub_00657A00
    char m_pad00[0x8];
    Vector* m_Position;      // +0x08: where the vertex being written keeps each part
    int m_Field0C;
    unsigned int* m_Colour;  // +0x10
    Vector2* m_UV;           // +0x14
};

void d3dPrimStream::vfunc_12(const Vector* position, const Vector2* uv)
{
    *m_Position = *position;
    *m_UV = *uv;
    sub_00657A00();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_11 (0x00657B90, 59 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// ============================================================================
// bin: pc
// va: 0x00657B90
// what: Writes one vertex with a position, a colour and a texture coordinate into the stream, and moves on.
// tool: Claude Fable 5.2

// pure3d::d3dPrimStream::vfunc_11 (PC 0x00657B90, 59 bytes)
namespace pure3d {

struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Vector2
{
    float u, v;
};

class d3dPrimStream
{
public:
    void vfunc_12(const Vector* position, const Vector2* uv);
    void vfunc_11(const Vector* position, unsigned int colour, const Vector2* uv);
    void sub_00657A00();     // d3dBasePrimStream::sub_00657A00
    char m_pad00[0x8];
    Vector* m_Position;      // +0x08: where the vertex being written keeps each part
    int m_Field0C;
    unsigned int* m_Colour;  // +0x10
    Vector2* m_UV;           // +0x14
};

void d3dPrimStream::vfunc_11(const Vector* position, unsigned int colour, const Vector2* uv)
{
    *m_Position = *position;
    *m_Colour = colour;
    *m_UV = *uv;
    sub_00657A00();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_10 (0x00657BD0, 73 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Writes two vertex positions and a texture coordinate into the primitive stream, then advances to the next vertex.
// ============================================================================
// bin: pc
// va: 0x00657BD0
// what: Writes two vertex positions and a texture coordinate into the primitive stream, then advances to the next vertex.
// how: read
// tool: gemini-4 (high effort)
struct Vec3 { int x, y, z; };
struct Vec2 { int u, v; };

namespace pure3d {
    class d3dBasePrimStream {
    public:
        void sub_00657A00();
        void sub_00657BD0(Vec3* v1, Vec3* v2, Vec2* v3);
        char m_pad00[0x8];
        Vec3* m_Field08; // +0x08
        Vec3* m_Field0C; // +0x0C
        int m_Field10;   // +0x10
        Vec2* m_Field14; // +0x14
    };
}

void pure3d::d3dBasePrimStream::sub_00657BD0(Vec3* v1, Vec3* v2, Vec2* v3)
{
    Vec3* ptr = m_Field08;
    ptr->x = v1->x;
    ptr->y = v1->y;
    ptr->z = v1->z;
    Vec3* ptr2 = m_Field0C;
    ptr2->x = v2->x;
    ptr2->y = v2->y;
    ptr2->z = v2->z;
    *m_Field14 = *v3;
    sub_00657A00();
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_15 (0x00657D30, 251 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Locks a buffer, optionally copies pending data, and computes stride and attribute pointers from flags and component counts.
// ============================================================================
// bin: pc
// va: 0x00657D30
// what: Locks a buffer, optionally copies pending data, and computes stride and attribute pointers from flags and component counts.
// tool: gpt-6.1-sol
// how: read

typedef int(__stdcall *VFn)(void *, int, int, int *, int);

extern "C" int __cdecl sub_005E1BB0(int);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);

struct Unk_00657D30_2 {
    char pad_00[8]; /* off 0x0 */
    int unk08;      /* off 0x8 */
};

struct Unk_00657D30_3 {
    VFn *vtable; /* off 0x0 */
};

class Class_00657D30 {
  public:
    char pad_00[4];              /* off 0x0 */
    int unk04;                   /* off 0x4 */
    int unk08;                   /* off 0x8 */
    int unk0C;                   /* off 0xc */
    int unk10;                   /* off 0x10 */
    int unk14;                   /* off 0x14 */
    char pad_18[4];              /* off 0x18 */
    int unk1C;                   /* off 0x1c */
    int unk20;                   /* off 0x20 */
    char unk24[0x130 - 0x24];    /* off 0x24 */
    Unk_00657D30_3 *unk130;      /* off 0x130 */
    unsigned char unk134;        /* off 0x134 */
    char pad_135[0x148 - 0x135]; /* off 0x135 */
    int unk148;                  /* off 0x148 */
    int unk14C;                  /* off 0x14c */
    char pad_150[8];             /* off 0x150 */
    Unk_00657D30_2 *unk158;      /* off 0x158 */
    int unk15C;                  /* off 0x15c */
    void sub_00657D30(unsigned char flag);
};

void Class_00657D30::sub_00657D30(unsigned char flag) {
    int out = 0;
    Unk_00657D30_3 *obj = unk130;
    sub_005E1BB0(obj->vtable[11]((void *)obj, 0, 0, &out, 0));
    int eax = out;
    unk134 = 1;
    if (flag && unk20 > 0) {
        int sz = unk04 * unk20;
        memcpy((void *)eax, unk24, sz);
        eax += unk04 * unk20;
        unk15C += unk20;
        unk1C = unk20;
    } else {
        unk1C = 0;
    }
    Unk_00657D30_2 *desc = unk158;
    unk08 = eax;
    unk04 = 0xc;
    eax += 0xc;
    if (desc->unk08 & 0x10) {
        unk0C = eax;
        unk04 = 0x18;
        eax += 0xc;
    } else {
        unk0C = 0;
    }
    int f = desc->unk08;
    if (f & 0x20) {
        unk04 += 4;
        unk10 = eax;
        eax += 4;
    } else if (f & 0x4000) {
        int c = unk148;
        if (c > 0) {
            c = c * 4;
            unk04 += c;
            unk10 = eax;
            eax += c;
        } else {
            unk10 = 0;
        }
    } else {
        unk10 = 0;
    }
    int d = unk14C;
    if (d != 0) {
        unk14 = eax;
        unk04 += d * 8;
    } else {
        unk14 = 0;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimStream::vfunc_16 (0x00657E40, 356 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Issues virtual updates for eligible pending data, resolves a missing resource, advances the buffer index, and clears and deducts the count.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00657E40.cpp --va 0x00657E40 --bin pc --match sub_00657E40@Ctx
// bin: pc
// what: Issues virtual updates for eligible pending data, resolves a missing resource, advances the buffer index, and clears and deducts the count.
// va: 0x00657E40
// tool: gpt-6.1-sol
// how: read

extern "C" int DAT_007F01A0;
extern "C" void* __cdecl sub_005E1BB0(void*);
static __declspec(noinline) int sub_00703640(int sel,int v){switch(sel){case 0:return v/3;case 1:return v-2;case 2:return v/2;case 3:return v-1;case 4:return v;default:return 0;}}

#define VT(o) (*(void***)(o))

class Ctx
{
public:
    char p0[0x4];
    void sub_00657E40();
    unsigned m_4;
    char p1[0x14];
    int m_1C;
    char p2[0x108];
    void* m_128;
    void** m_12C;
    void* m_130;
    unsigned char m_134;
    int m_138;
    void* m_13C;
    char p3[0x4];
    int m_144;
    char p4[0x10];
    void* m_158;
    int m_15C;
};

void Ctx::sub_00657E40()
{
    void* tmp;
    if (m_134) {
        void* o = m_130;
        ((void (__stdcall*)(void*))VT(o)[0x30 / 4])(o);
        m_134 = 0;
    }
    if (m_1C > 0) {
        if (m_138 == 5 && m_1C <= 2) goto bail;
        if (m_138 == 3 && m_1C <= 1) goto bail;
        ((void (__stdcall*)(void*, void**))VT(m_128)[0x174 / 4])(m_128, &tmp);
        ((void (__stdcall*)(void*, int))VT(m_128)[0x15c / 4])(m_128, *(int*)((char*)m_158 + 0x20));
        int*tex=(int*)((char*)m_158+0x14);
        if (*tex == 0 && *((char*)m_158 + 0x28) == 0) {
            register void* a = *(void**)((char*)m_158 + 0x18);
            void* c = *(void**)((char*)*(void**)((char*)a + 0x21c) + 0x10);
            void* r = ((void* (__stdcall*)(void*, int, int*))VT(c)[0x16c / 4])(c, *(int*)((char*)m_158 + 0x24), tex);
            sub_005E1BB0(r);
        }
        ((void (__stdcall*)(void*, int))VT(m_128)[0x170 / 4])(m_128, *tex);
        ((void (__stdcall*)(void*, int, void*, int, int))VT(m_128)[0x190 / 4])(m_128, 0, m_130, 0, m_4);
        {
            ((void (__stdcall*)(void*, int, int, int))VT(m_128)[0x144 / 4])(m_128, m_138, 0, sub_00703640((int)m_13C,m_1C));
        }
        m_144 = m_144 + 1;
        if (m_144 == DAT_007F01A0) m_144 = 0;
        void* nx = m_12C[m_144];
        m_15C -= m_1C;
        m_130 = nx;
        m_1C = 0;
        if (tmp) {
            ((void (__stdcall*)(void*))VT(tmp)[2])(tmp);
        }
        return;
    }
bail:
    m_15C -= m_1C;
    m_1C = 0;
}

