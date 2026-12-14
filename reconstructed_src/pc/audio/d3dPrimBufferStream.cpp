// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/d3dPrimBufferStream.cpp (17 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 17 of 18 functions matched (94.44%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_15 (0x00703DC0, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// pure3d::d3dPrimBufferStream::vfunc_15 (PC 0x00703DC0, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dPrimBufferStream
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
    virtual void vfunc_15(int a1, int a2, int a3, int a4, int a5);
};

void d3dPrimBufferStream::vfunc_15(int a1, int a2, int a3, int a4, int a5)
{
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_24 (0x00703DD0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::InstanceRenderable::vfunc_10 (0x00054F90), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPrimBufferStream::vfunc_24 (0x00703DD0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_007037B0(void);

namespace pure3d {

class d3dPrimBufferStream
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
    virtual void vfunc_24();
};

void d3dPrimBufferStream::vfunc_24()
{
    sub_007037B0();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_00 (0x00704070, 48 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704070
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_00 (PC 0x00704070, 48 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream
{
public:
    virtual void vfunc_00(int a1, int a2, int a3);
    void sub_007037B0();
    char m_pad04[0x20];
    int m_Field24; // +0x24
};

void d3dPrimBufferStream::vfunc_00(int a1, int a2, int a3)
{
    sub_00703DE0();
    *(int*)m_Field24 = a1;
    *(int*)(m_Field24 + 4) = a2;
    *(int*)(m_Field24 + 8) = a3;
    sub_007037B0();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_11 (0x007041B0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007041B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_007041B0.cpp --va 0x007041B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@d3dPrimBufferStream@pure3d@@|vfunc_11@d3dPrimBufferStream@pure3d@' --size 42

// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_11 (PC 0x007041B0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

struct Unk_007041B0 {
    int unk00[1]; /* off 0x0 */
};

struct Unk_007041B0_2 {
    int unk00[1]; /* off 0x0 */
};

namespace pure3d {

class d3dPrimBufferStream {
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
    virtual int vfunc_11(int a1, int a2);
    char m_pad04[0x2C];
    int m_Field30; // +0x30
    char m_pad34[0x10];
    int m_Field44; // +0x44
};

int d3dPrimBufferStream::vfunc_11(int a1, int a2) {
    sub_00703DE0();
    if (a2 < 2) {
        Unk_007041B0 *tbl = (Unk_007041B0 *)m_Field30;
        tbl->unk00[a2] = a1;
        return a2;
    }
    Unk_007041B0_2 *tbl2 = (Unk_007041B0_2 *)((int *)m_Field44 - 2);
    tbl2->unk00[a2] = a1;
    return a2;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_13 (0x007041E0, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007041E0
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_13 (PC 0x007041E0, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream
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
    virtual int vfunc_13(float a1, float a2, int a3);
    char m_pad04[0x34];
    int m_Field38; // +0x38
};

int d3dPrimBufferStream::vfunc_13(float a1, float a2, int a3)
{
    sub_00703DE0();
    *(float*)(m_Field38 + (a3 * 8)) = a1;
    *(float*)(m_Field38 + (a3 * 8) + 4) = a2;
    return a3;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_16 (0x00704210, 21 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704210
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00704210.cpp --va 0x00704210 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_16@d3dPrimBufferStream@pure3d@@|vfunc_16@d3dPrimBufferStream@pure3d@' --size 21

// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_16 (PC 0x00704210, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream {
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
    virtual int vfunc_16(int a1);
    char m_pad04[0x30];
    int m_Field34; // +0x34
};

int d3dPrimBufferStream::vfunc_16(int arg0) {
    int result;

    sub_00703DE0();
    result = m_Field34;
    *(int *)m_Field34 = arg0;
    return result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_09 (0x00704230, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704230
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_09 (PC 0x00704230, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream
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
    virtual int vfunc_09(int a1, int a2, int a3);
    char m_pad04[0x38];
    int m_Field3C; // +0x3C
};

int d3dPrimBufferStream::vfunc_09(int a1, int a2, int a3)
{
    sub_00703DE0();
    *(int*)m_Field3C = a1;
    *(int*)(m_Field3C + 4) = a2;
    *(int*)(m_Field3C + 8) = a3;
    return a2;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_10 (0x00704260, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704260
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_10 (PC 0x00704260, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream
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
    virtual int vfunc_10(int a1, int a2, int a3);
    char m_pad04[0x3C];
    int m_Field40; // +0x40
};

int d3dPrimBufferStream::vfunc_10(int a1, int a2, int a3)
{
    sub_00703DE0();
    *(int*)m_Field40 = a1;
    *(int*)(m_Field40 + 4) = a2;
    *(int*)(m_Field40 + 8) = a3;
    return a2;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_07 (0x00704290, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704290
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_07 (PC 0x00704290, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07(int a1, int a2, int a3);
    char m_pad04[0x44];
    int m_Field48; // +0x48
};

int d3dPrimBufferStream::vfunc_07(int a1, int a2, int a3)
{
    sub_00703DE0();
    *(int*)m_Field48 = a1;
    *(int*)(m_Field48 + 4) = a2;
    *(int*)(m_Field48 + 8) = a3;
    return a2;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_08 (0x007042C0, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007042C0
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_08 (PC 0x007042C0, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream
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
    virtual int vfunc_08(int a1, int a2, int a3);
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
};

int d3dPrimBufferStream::vfunc_08(int a1, int a2, int a3)
{
    sub_00703DE0();
    *(int*)m_Field4C = a1;
    *(int*)(m_Field4C + 4) = a2;
    *(int*)(m_Field4C + 8) = a3;
    return a2;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_17 (0x007042F0, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores four values, each scaled by 3, into a byte buffer after a setup call.
// ============================================================================
// bin: pc
// va: 0x007042F0
// what: Stores four values, each scaled by 3, into a byte buffer after a setup call.
// tool: claude-haiku
struct Obj42 {
    char pad0[0x50];
    unsigned char* f50;
    void sub_00703DE0();
    void sub_007042F0(unsigned char a, unsigned char b, unsigned char c, unsigned char d);
};

void Obj42::sub_007042F0(unsigned char a, unsigned char b, unsigned char c, unsigned char d) {
    sub_00703DE0();
    f50[0] = (unsigned char)(c * 3);
    f50[1] = (unsigned char)(b * 3);
    f50[2] = (unsigned char)(a * 3);
    f50[3] = (unsigned char)(d * 3);
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_18 (0x00704330, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704330
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBufferStream::vfunc_18 (PC 0x00704330, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream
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
    virtual int vfunc_18(int a1, int a2, int a3);
    char m_pad04[0x50];
    int m_Field54; // +0x54
};

int d3dPrimBufferStream::vfunc_18(int a1, int a2, int a3)
{
    sub_00703DE0();
    *(int*)m_Field54 = a1;
    *(int*)(m_Field54 + 4) = a2;
    *(int*)(m_Field54 + 8) = a3;
    return a2;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_23 (0x00704360, 51 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704360
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00704360.cpp --va 0x00704360 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_23@d3dPrimBufferStream@pure3d@@|vfunc_23@d3dPrimBufferStream@pure3d@' --size 51

// pure3d::d3dPrimBufferStream::vfunc_23 (PC 0x00704360, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

class d3dPrimBufferStream {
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
    virtual void vfunc_23(int a1, int a2);
    void sub_007037B0();
    char m_pad04[0x20];
    int m_Field24; // +0x24
    char m_pad28[0x8];
    int m_Field30; // +0x30
};

struct Unk_00704360_2 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

struct Unk_00704360_3 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

void d3dPrimBufferStream::vfunc_23(int a1, int a2) {
    Unk_00704360_2 *src = (Unk_00704360_2 *)a1;
    Unk_00704360_3 *dst;

    sub_00703DE0();
    dst = (Unk_00704360_3 *)m_Field24;
    dst->unk00 = src->unk00;
    dst->unk04 = src->unk04;
    dst->unk08 = src->unk08;
    *(int *)m_Field30 = a2;
    sub_007037B0();
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_22 (0x007043A0, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007043A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_007043A0.cpp --va 0x007043A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_22@d3dPrimBufferStream@pure3d@@|vfunc_22@d3dPrimBufferStream@pure3d@' --size 64

// pure3d::d3dPrimBufferStream::vfunc_22 (PC 0x007043A0, 64 bytes)

extern "C" void __cdecl sub_00703DE0(void);

namespace pure3d {

struct Unk_007043A0 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

class d3dPrimBufferStream {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int, int, int);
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
    virtual void vfunc_22(int a1, int a2);
    void sub_007037B0();
    char m_pad04[0x20];
    int m_Field24; // +0x24
};

void d3dPrimBufferStream::vfunc_22(int arg0, int arg1) {
    sub_00703DE0();
    Unk_007043A0 *dst = (Unk_007043A0 *)m_Field24;
    Unk_007043A0 *src = (Unk_007043A0 *)arg0;
    dst->unk00 = src->unk00;
    dst->unk04 = src->unk04;
    dst->unk08 = src->unk08;
    Unk_007043A0 *arg = (Unk_007043A0 *)arg1;
    vfunc_01(arg->unk00, arg->unk04, arg->unk08);
    sub_007037B0();
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_21 (0x007043E0, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007043E0
// what: Writes one vertex with a position and a texture coordinate into the buffer's stream:
// what: 0x00703DE0 first, then the two parts, then 0x007037B0 moves on to the next vertex.
// tool: Claude Fable 5.2

// pure3d::d3dPrimBufferStream::vfunc_21 (PC 0x007043E0, 59 bytes)
namespace pure3d {

// A point with its own member-by-member assignment.
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Vector2
{
    float u, v;
};

class d3dPrimBufferStream
{
public:
    void vfunc_21(const Vector* position, const Vector2* uv);
    void vfunc_20(const Vector* position, unsigned int colour, const Vector2* uv);
    void sub_00703DE0();
    void sub_007037B0();
    char m_pad00[0x24];
    Vector* m_Position;      // +0x24: where the vertex being written keeps each part
    char m_pad28[0x8];
    unsigned int* m_Colour;  // +0x30
    int m_Field34;
    Vector2* m_UV;           // +0x38
};

void d3dPrimBufferStream::vfunc_21(const Vector* position, const Vector2* uv)
{
    sub_00703DE0();
    *m_Position = *position;
    *m_UV = *uv;
    sub_007037B0();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_20 (0x00704420, 68 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00704420
// what: Writes one vertex with a position, a colour and a texture coordinate into the buffer's stream:
// what: 0x00703DE0 first, then the three parts, then 0x007037B0 moves on to the next vertex.
// tool: Claude Fable 5.2

// pure3d::d3dPrimBufferStream::vfunc_20 (PC 0x00704420, 68 bytes)
namespace pure3d {

// A point with its own member-by-member assignment.
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Vector2
{
    float u, v;
};

class d3dPrimBufferStream
{
public:
    void vfunc_21(const Vector* position, const Vector2* uv);
    void vfunc_20(const Vector* position, unsigned int colour, const Vector2* uv);
    void sub_00703DE0();
    void sub_007037B0();
    char m_pad00[0x24];
    Vector* m_Position;      // +0x24: where the vertex being written keeps each part
    char m_pad28[0x8];
    unsigned int* m_Colour;  // +0x30
    int m_Field34;
    Vector2* m_UV;           // +0x38
};

void d3dPrimBufferStream::vfunc_20(const Vector* position, unsigned int colour, const Vector2* uv)
{
    sub_00703DE0();
    *m_Position = *position;
    *m_Colour = colour;
    *m_UV = *uv;
    sub_007037B0();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBufferStream::vfunc_19 (0x00704470, 81 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies values into linked records and invokes update methods between transfers.
// ============================================================================
// bin: pc
// va: 0x00704470
// what: Copies values into linked records and invokes update methods between transfers.
// how: read
// tool: gpt-6-luna
extern "C" void __cdecl sub_00703DE0(void);
struct Unk_00704470 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};
struct Unk_00704470_2 {
    volatile int unk00; /* off 0x0 */
    volatile int unk04; /* off 0x4 */
};
class Class_00704470 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int, int, int);
    void sub_00704470(Unk_00704470 *arg0, Unk_00704470 *arg1, Unk_00704470_2 *volatile arg2);
    void sub_007037B0();
    char m_pad04[0x20];        /* off 0x4 */
    Unk_00704470 *m_Field24;   /* off 0x24 */
    char m_pad28[0x10];        /* off 0x28 */
    Unk_00704470_2 *m_Field38; /* off 0x38 */
};
void Class_00704470::sub_00704470(Unk_00704470 *arg0, Unk_00704470 *arg1, Unk_00704470_2 *volatile arg2) {
    sub_00703DE0();
    Unk_00704470 *dst = m_Field24;
    dst->unk00 = arg0->unk00;
    dst->unk04 = arg0->unk04;
    dst->unk08 = arg0->unk08;
    vfunc_01(arg1->unk00, arg1->unk04, arg1->unk08);
    Unk_00704470_2 *src = arg2;
    int value0 = src->unk00;
    Unk_00704470_2 *out = m_Field38;
    out->unk00 = value0;
    int value1 = src->unk04;
    out->unk04 = value1;
    sub_007037B0();
}

