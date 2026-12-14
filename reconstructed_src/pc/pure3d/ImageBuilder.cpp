// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ImageBuilder.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ImageBuilder::vfunc_00 (0x0068A540, 251 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably sets up a buffer object for a given count and element size, computing stride and offset, and returns true.
// ============================================================================
// bin: pc
// va: 0x0068A540
// what: Probably sets up a buffer object for a given count and element size, computing stride and offset, and returns true.
// how: read
// tool: claude-haiku
extern "C" void* __cdecl OperatorNew_Lib(unsigned int);
extern "C" void* __fastcall sub_0068BC90(void* p);
extern "C" void* __fastcall sub_0068BF40(void* p);

struct Obj {
    virtual void v0(int, int);
    virtual void v1(int, int);
    virtual void v2(int, int);
    virtual void v3(int, int);
    virtual void v4(int, int);
    virtual void v5(int, int);
    virtual void v6(int, int);
    virtual void v7(int, int);
    virtual void v8(int, int);
    virtual void v9(int, int);
    virtual void v10(int, int);
    virtual void v11(int, int);
    virtual void v12(int, int);
    virtual void v13(int, int);
    virtual void v14(int, int);
    virtual void v15(int);
    virtual void v16(int, int);
    virtual void v17(int, int);
    virtual void v18(int, int);
    char pad[0x18];
    int f1c;
    int f20;
    unsigned char f24;
};

struct Outer {
    int m0;
    Obj* m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    bool sub_0068A540(int a1, int a2, int a3, int a4, int a5, int a6);
};

bool Outer::sub_0068A540(int a1, int a2, int a3, int a4, int a5, int a6) {
    int mul = 1;
    if (m18 > 8 || a3 > 8) {
        void* p = OperatorNew_Lib(0x28);
        m4 = (Obj*)(p ? sub_0068BF40(p) : 0);
        mul = 4;
    } else {
        void* p = OperatorNew_Lib(0x42c);
        m4 = (Obj*)(p ? sub_0068BC90(p) : 0);
        int bp = 1 << a3;
        m4->v18(a5, bp);
        m4->v15(bp);
    }
    m4->v7(a1, a2);
    m4->f24 = 1;
    m4->f1c = (a3 == 32) ? 8 : 1;
    mc = m4->f20;
    int t = mul * a1;
    m10 = 0;
    m14 = t;
    if (a4 == 1) {
        mc += (a2 - 1) * mul * a1;
        m14 = -t;
        m8 = a5;
        return true;
    }
    m8 = a5;
    return true;
}

// ============================================================================
// [VERIFIED] pure3d::ImageBuilder::vfunc_01 (0x0068A640, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies one row of pixels into the image being built and moves on to the next row.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068A640.cpp --va 0x0068A640 --bin pc --match 'vfunc_01@ImageBuilder@pure3d@@|vfunc_01@ImageBuilder@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0068A640
// what: Copies one row of pixels into the image being built and moves on to the next row.
// how: twin
// unit: same source as proto 0x0021B090 (pure3d::ImageBuilder::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the proto match), carried over by port_twins.py

#include <string.h>

extern "C" int __fastcall sub_0068A640(char* value, int unused, int obj)
{
    memcpy((void*)*(int*)((char*)(int)value + 0xc), (void*)obj, (unsigned int)(*(int*)((char*)*(int*)((char*)(int)value + 4) + 0xc) << 2));
    int value2 = *(int*)((char*)(int)value + 0xc) + *(int*)((char*)(int)value + 0x14);
    int value3 = *(int*)((char*)(int)value + 0x10) + 1;
    *(int*)((char*)(int)value + 0xc) = value2;
    *(int*)((char*)(int)value + 0x10) = value3;
    return (int)value;
}

// ============================================================================
// [VERIFIED] pure3d::ImageBuilder::vfunc_02 (0x0068A680, 105 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies incoming bytes into a buffer, either as one block or through a lookup table, then advances the write position and count.
// ============================================================================
// bin: pc
// va: 0x0068A680
// what: Copies incoming bytes into a buffer, either as one block or through a lookup table, then advances the write position and count.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068A680.cpp --va 0x0068A680 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@ImageBuilder@pure3d@@|vfunc_02@ImageBuilder@pure3d@' --size 105

extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

struct Unk_0068A680_2 {
    char pad_00[0xC];      /* off 0x00 */
    int unk0C;             /* off 0x0C */
    char pad_10[0x4];      /* off 0x10 */
    int unk14;             /* off 0x14 */
};

struct Unk_0068A680 {
    char pad_00[0x4];      /* off 0x00 */
    Unk_0068A680_2* unk04; /* off 0x04 */
    int* unk08;            /* off 0x08 */
    char* unk0C;           /* off 0x0C */
    int unk10;             /* off 0x10 */
    int unk14;             /* off 0x14 */
};

struct Self {
    void sub_0068A680(const unsigned char* src);
};

void Self::sub_0068A680(const unsigned char* src)
{
    Unk_0068A680* self = (Unk_0068A680*)this;
    Unk_0068A680_2* ptr = self->unk04;
    int count = ptr->unk0C;
    if (ptr->unk14 == 8) {
        memcpy(self->unk0C, src, count);
    } else {
        int i;
        for (i = 0; i < count; i++) {
            ((int*)self->unk0C)[i] = self->unk08[src[i]];
        }
    }
    self->unk0C += self->unk14;
    self->unk10 += 1;
}

