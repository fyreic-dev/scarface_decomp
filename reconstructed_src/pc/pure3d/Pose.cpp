// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Pose.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_06 (0x00669530, 46 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Bumps a counter when given a nonzero argument or a flag is set, and runs a pending notification.
// ============================================================================
// bin: pc
// va: 0x00669530
// what: Bumps a counter when given a nonzero argument or a flag is set, and runs a pending notification.
// tool: claude-haiku
// sub_00669530 (46 bytes): thiscall, one stack arg (ret 4).
class Class_00669530
{
public:
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07(int a1) {}
    void sub_00669530(int a1);
    char m_pad04[0x8];
    int m_Field0C;
    char m_pad10[0xD];
    unsigned char m_Field1D;
};

void Class_00669530::sub_00669530(int a1)
{
    if (a1 != 0 || (m_Field1D & 1)) {
        m_Field0C += 1;
    }
    if (m_Field1D & 2) {
        v07(a1);
        m_Field1D &= 0xFD;
    }
}

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_07 (0x00669560, 280 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Rebuilds a skeleton pose's world matrices from each joint's rotation and position, parent by parent, then clears its changed flag.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00669560.cpp --va 0x00669560 --bin pc --match 'vfunc_07@Pose@pure3d@@|vfunc_07@Pose@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00669560
// what: Rebuilds a skeleton pose's world matrices from each joint's rotation and position, parent by parent, then clears its changed flag.
// how: twin
// unit: same source as proto 0x0023D380 (pure3d::Pose::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the proto match), carried over by port_twins.py

#include <string.h>
struct C_002003c0 { int sub_006608C0(); };
struct C_00660C90 { void sub_00660C90(unsigned int); };
struct C_00200e50 { int sub_006614D0(unsigned int, unsigned int); };
struct C_0023ff60 { void sub_006626E0(unsigned int); };

extern "C" void __fastcall sub_00669560(char* value, int unused, int value2)
{
    int v_l128[16];
    int v_l64[16];
    int ptr;
    int index2;
    int index3;
    int value3;
    int value4;
    int ptr2;
    int value5;
    int ptr3;
    if (value2 != 0) {
        ((C_002003c0*)(int)&v_l128)->sub_006608C0();
        ((C_0023ff60*)*(int*)((char*)(int)value + 0x14))->sub_006626E0((unsigned int)(int)&v_l128);
        ((C_00660C90*)(int)&v_l128)->sub_00660C90((unsigned int)*(int*)((char*)(int)value + 0x18));
        ((C_00200e50*)*(int*)((char*)(int)value + 0x10))->sub_006614D0((unsigned int)(int)&v_l128, (unsigned int)value2);
    } else {
        if ((*(unsigned char*)((char*)(int)value + 0x1d) & 1) == 0) {
            return;
        }
        ((C_002003c0*)(int)&v_l128)->sub_006608C0();
        ((C_0023ff60*)*(int*)((char*)(int)value + 0x14))->sub_006626E0((unsigned int)(int)&v_l128);
        ((C_00660C90*)(int)&v_l128)->sub_00660C90((unsigned int)*(int*)((char*)(int)value + 0x18));
        memcpy((void*)*(int*)((char*)(int)value + 0x10), (void*)(int)&v_l128, (unsigned int)64);
    }
    ((C_002003c0*)(int)&v_l64)->sub_006608C0();
    int index = 1;
    if (*(unsigned char*)((char*)(int)value + 0x1c) > 1) {
        ptr = 64;
        index2 = 12;
        index3 = 16;
        do {
            ((C_0023ff60*)(*(int*)((char*)(int)value + 0x14) + index3))->sub_006626E0((unsigned int)(int)&v_l64);
            ((C_00660C90*)(int)&v_l64)->sub_00660C90((unsigned int)(*(int*)((char*)(int)value + 0x18) + index2));
            value3 = *(unsigned short*)((char*)*(int*)((char*)*(int*)((char*)(int)value + 8) + 0x24) + index * 2);
            value4 = *(int*)((char*)(int)value + 0x10);
            ((C_00200e50*)(ptr + value4))->sub_006614D0((unsigned int)(int)&v_l64, (unsigned int)((value3 << 6) + value4));
            ptr2 = ptr;
            value5 = *(unsigned char*)((char*)(int)value + 0x1c);
            ++index;
            ptr3 = ptr2 + 64;
            index3 += 16;
            index2 += 12;
            ptr = ptr3;
        } while ((unsigned int)index < (unsigned int)value5);
    }
    *(unsigned char*)((char*)(int)value + 0x1d) &= (unsigned char)254;
    return;
}

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_11 (0x00669680, 144 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies each source record's sixteen-byte value, position and matrix into the corresponding output arrays and returns this object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00669680.cpp --va 0x00669680 --bin pc --match sub_00669680@Class_00669680
// bin: pc
// what: Copies each source record's sixteen-byte value, position and matrix into the corresponding output arrays and returns this object.
// va: 0x00669680
// tool: gpt-6.1-sol
// how: read

struct R16 {int a,b,c,d;};
struct Vec3 {float x,y,z; __forceinline Vec3& operator=(const Vec3&v){*(int*)&x=*(const int*)&v.x;*(int*)&y=*(const int*)&v.y;*(int*)&z=*(const int*)&v.z;return *this;}};
struct Matrix {int m[16];};
struct Mat {int pad[12];Vec3 pos;int w;};
struct Source {char pad[0x10];R16* values;Mat* pos;Matrix* matrices;};
struct Class_00669680 {
    char pad[8];Source*src;int padc;Matrix*matrices;R16*values;Vec3*pos;unsigned char count;
    Class_00669680* sub_00669680();
};
Class_00669680* Class_00669680::sub_00669680() {
    for(unsigned i=0;i<count;++i) {
        values[i]=src->values[i];
        pos[i]=src->pos[i].pos;
        matrices[i]=src->matrices[i];
    }
    return this;
}

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_08 (0x006698E0, 42 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Notifies a virtual hook with one argument, then copies a 64-byte entry at the given index to the destination.
// ============================================================================
// bin: pc
// va: 0x006698E0
// what: Notifies a virtual hook with one argument, then copies a 64-byte entry at the given index to the destination.
// tool: claude-haiku
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

class Class_006698E0
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int);
    void sub_006698E0(int a1, int a2, int a3);
    char m_pad04[0xC];
    int m_Field10;
};

void Class_006698E0::sub_006698E0(int a1, int a2, int a3)
{
    vfunc_06(a2);
    char* src = (char*)m_Field10 + (a1 << 6);
    memcpy((void*)a3, src, 64);
}

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_04 (0x006699C0, 16 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Pose::vfunc_04 (Proto 0x0023D830), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Pose::vfunc_04 (Proto 0x006699C0, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Pose
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1);
    char m_pad04[0x14];
    int m_Field18; // +0x18
};

int Pose::vfunc_04(int a1)
{
    return m_Field18 + ((a1 + (a1 * 2)) * 4);
}

}

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_05 (0x006699D0, 42 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006699D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006699D0.cpp --va 0x006699D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@Pose@pure3d@@|vfunc_05@Pose@pure3d@' --size 42

// Same machine code as pure3d::Pose::vfunc_05 (Proto 0x0023D840), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Pose::vfunc_05 (Proto 0x006699D0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

struct Unk_006699D0 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

struct Unk_006699D0_2 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

class Pose {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05(int a1, int a2);
    char m_pad04[0x14];
    int m_Field18; // +0x18
    char m_pad1C[0x1];
    unsigned char m_Field1D; // +0x1D
};

int Pose::vfunc_05(int arg0, int arg1) {
    Unk_006699D0_2 *src = (Unk_006699D0_2 *)arg1;
    Unk_006699D0 *ptr = (Unk_006699D0 *)(m_Field18 + ((arg0 + (arg0 * 2)) * 4));
    ptr->unk00 = src->unk00;
    ptr->unk04 = src->unk04;
    ptr->unk08 = src->unk08;
    m_Field1D |= 2;
    return (int)ptr;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_09 (0x00669A00, 14 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets bit 0 of a flag byte on this object when the argument is true.
// ============================================================================
// bin: pc
// va: 0x00669A00
// what: Sets bit 0 of a flag byte on this object when the argument is true.
// tool: x86-msvc71-r001 (fine-tuned local model)
// bin: pc
// va: 0x00669A00
// what: 
// tool: the portal's starter code (no AI)

// sub_00669A00 (PC 0x00669A00, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00669A00
{
public:
    void sub_00669A00(bool a1);
    char m_pad00[0x1D];
    unsigned char m_Field1D; // +0x1D
};

void Class_00669A00::sub_00669A00(bool a1)
{
    if (a1) {
        m_Field1D |= 1;
    }
}

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_10 (0x00669A10, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Pose::vfunc_10 (Proto 0x0023D880), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Pose::vfunc_10 (Proto 0x00669A10, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Pose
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
    char m_pad04[0x19];
    unsigned char m_Field1D; // +0x1D
};

void Pose::vfunc_10()
{
    m_Field1D &= 254;
}

}

// ============================================================================
// [VERIFIED] pure3d::Pose::vfunc_03 (0x00669BF0, 90 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resets this object's fields, releases any owned buffers, and frees the object when requested.
// ============================================================================
// bin: pc
// va: 0x00669BF0
// what: Resets this object's fields, releases any owned buffers, and frees the object when requested.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
extern "C" char DAT_00768CFC[];
extern "C" char DAT_0073523C[];
extern "C" void __cdecl OperatorDelete(void* p);

struct Obj_00669BF0 {
    virtual void v0();
    virtual void v1();
};

class Class_00669BF0 {
public:
    volatile unsigned m_vptr;
    char m_pad04[4];
    Obj_00669BF0* volatile m_field08;
    int m_field0C;
    int m_field10;
    int m_field14;
    int m_field18;
    unsigned char m_field1C;
    char m_pad1D[3];
    void* m_field20;
    Class_00669BF0* sub_00669BF0(unsigned int flags);
};

Class_00669BF0* Class_00669BF0::sub_00669BF0(unsigned int flags)
{
    m_vptr = (unsigned)DAT_00768CFC;
    Obj_00669BF0* p = m_field08;
    if (p != 0) {
        p->v1();
        m_field08 = 0;
    }
    void* q = m_field20;
    if (q != 0) {
        OperatorDelete(q);
    }
    m_field08 = 0;
    m_field1C = 0;
    m_field14 = 0;
    m_field18 = 0;
    m_field10 = 0;
    m_field20 = 0;
    m_vptr = (unsigned)DAT_0073523C;
    if (flags & 1) {
        OperatorDelete(this);
    }
    return this;
}

