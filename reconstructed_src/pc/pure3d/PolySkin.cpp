// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/PolySkin.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 14 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_08 (0x00695010, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes two values to the attached object's virtual callback when present, then always forwards them to a local operation.
// ============================================================================
// bin: pc
// va: 0x00695010
// what: Passes two values to the attached object's virtual callback when present, then always forwards them to a local operation.
// tool: gpt-6.1-sol
// how: read

struct Args{int a,b;};
struct Field6C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int);
};

class Class_00695010
{
public:
    void sub_00695010(Args arg);
    void sub_006833C0(int a1, int a2);
    char m_pad00[0x6C];
    Field6C* m_Field6C;
};

void Class_00695010::sub_00695010(Args arg)
{
    if (m_Field6C) {
        m_Field6C->vfunc_08(arg.a, arg.b);
    }
    sub_006833C0(arg.a, arg.b);
}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_10 (0x00695040, 74 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When the main object is set, updates the secondary and primary objects and then runs the follow-up step.
// ============================================================================
// bin: pc
// va: 0x00695040
// what: When the main object is set, updates the secondary and primary objects and then runs the follow-up step.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// Same machine code as sub_0024E990 (Proto 0x0024E990), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00695040 (Proto 0x00695040, 74 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field58
{
    void sub_006A45A0(int, int);
};

struct Field60
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int);
};

struct Field6C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int);
};

class Class_00695040
{
public:
    void sub_00695040(int a1, int a2);
    void sub_006834C0(int, int);
    char m_pad00[0x58];
    Field58* m_Field58; // +0x58
    int m_Field5C; // +0x5C
    Field60* m_Field60; // +0x60
    char m_pad64[0x8];
    Field6C* m_Field6C; // +0x6C
};

void Class_00695040::sub_00695040(int a1, int a2)
{
    if (m_Field60) {
        if (m_Field6C) {
            m_Field6C->vfunc_08(0, 1);
        }
        m_Field60->vfunc_06(0);
        m_Field58->sub_006A45A0(m_Field5C, (int)m_Field60);
        sub_006834C0(a1, a2);
    }
}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_27 (0x00695090, 19 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00695090
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00695090.cpp --va 0x00695090 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_27@PolySkin@pure3d@@|vfunc_27@PolySkin@pure3d@' --size 19

// unit: same source as xb 0x00277D30 (pure3d::PolySkin::vfunc_27): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::PolySkin::vfunc_25 (Proto 0x002297B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_27 (Proto 0x00277D30, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00683600(void);

namespace pure3d {

class PolySkin {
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
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual int vfunc_27();
    char m_pad04[0x68];
    int m_Field6C; // +0x6C
};

int PolySkin::vfunc_27() {
    int result;

    result = sub_00683600();
    if (m_Field6C) {
        result += 1;
    }
    return result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_28 (0x006950B0, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PolySkin::vfunc_26 (Proto 0x002297D0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006950B0
// what: Returns the skin's own stored item when its id matches, otherwise looks it up by id in the base container.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00683630 { int sub_00683630(unsigned int); };

extern "C" int __fastcall sub_006950B0(char* value, int unused, int value2)
{
    int result = *(int*)((char*)(int)value + 0x6c);
    int value3 = value2;
    if (result != 0) {
        if (*(int*)((char*)result + 8) == value3) {
            return result;
        }
    }
    value2 = value3;
    return (int)((C_00683630*)(int)value)->sub_00683630((unsigned int)value2);
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_29 (0x006950D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006950D0
// tool: Claude Opus 5.5
namespace pure3d {
class PolySkin
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23(); virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27(); virtual void vfunc_28();
    virtual int vfunc_29(int a1);
    int sub_00683690(int);
    char m_pad04[0x68];
    int m_Field6C; // +0x6C
};
int PolySkin::vfunc_29(int a1)
{
    if (m_Field6C) {
        if (!a1)
            return m_Field6C;
        a1 -= 1;
    }
    return sub_00683690(a1);
}
}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_24 (0x00695160, 59 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the argument to the update method of every object in the list, in order.
// ============================================================================
// bin: pc
// va: 0x00695160
// what: Passes the argument to the update method of every object in the list, in order.
// how: read
// tool: x86-msvc71-r001 (fine-tuned local model)
// sub_00695160 (0x00695160, 59 bytes)

struct Object {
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
    virtual void vfunc_10(int);
};

struct Unk_00695160 {
    Object *field_00; /* off 0x00 */
    char pad_04[0xC]; /* off 0x04 */
};

class Class_00695160 {
  public:
    void sub_00695160(int arg0);
    char m_pad00[0x44];      /* off 0x00 */
    Unk_00695160 *m_Field44; /* off 0x44 */
    Unk_00695160 *m_Field48; /* off 0x48 */
};

void Class_00695160::sub_00695160(int arg0) {
    int count = m_Field48 - m_Field44;
    for (int i = 0; i < count; i++) {
        Object *ptr = m_Field44[i].field_00;
        ptr->vfunc_10(arg0);
    }
}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_12 (0x006951A0, 38 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006951A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006951A0.cpp --va 0x006951A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_12@PolySkin@pure3d@@|vfunc_12@PolySkin@pure3d@' --size 38

// Same machine code as pure3d::PolySkin::vfunc_12 (Proto 0x00229880), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_12 (Proto 0x006951A0, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class PolySkin {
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
    virtual void vfunc_12(int a1);
    char m_pad04[0x5C];
    int m_Field60; // +0x60
};

void PolySkin::vfunc_12(int a1) {
    int value;

    if (a1) {
        ((Object *)a1)->vfunc_00();
    }
    value = m_Field60;
    if (m_Field60) {
        ((Object *)value)->vfunc_01();
    }
    m_Field60 = a1;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_03 (0x00695260, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_03 (0x00695260, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006950F0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class PolySkin
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual PolySkin* vfunc_03(int a1);
};

PolySkin* PolySkin::vfunc_03(int a1)
{
    sub_006950F0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_05 (0x00695450, 33 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: PolySkin: makes a new 112-byte PolySkin that is a copy of this one; null if out of memory.
// ============================================================================
// bin: pc
// va: 0x00695450
// what: PolySkin: makes a new 112-byte PolySkin that is a copy of this one; null if out of memory.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00695450.cpp --va 0x00695450 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@PolySkin@pure3d@@|vfunc_05@PolySkin@pure3d@' --size 33

// origin-what: PolySkin: makes a new 112-byte PolySkin that is a copy of this one; null if out of memory.
// origin-how: twin
// unit: byte twin of xb 0x00278110 (pure3d::PolySkin::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::PolySkin::vfunc_05 (Proto 0x00229B30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_05 (Proto 0x00278110, 33 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00695280(int, int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class PolySkin {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int PolySkin::vfunc_05() {
    int ptr;

    ptr = sub_006E97D0(112);
    if (ptr) {
        return ((Object *)ptr)->sub_00695280((int)this, 0);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_30 (0x00695480, 40 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00695480
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00695480.cpp --va 0x00695480 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@PolySkin@pure3d@@|vfunc_30@PolySkin@pure3d@' --size 40

// Same machine code as pure3d::PolySkin::vfunc_28 (Proto 0x00229B60), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_30 (Proto 0x00695480, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00695280(int, int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class PolySkin {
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
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual int vfunc_30(int a1);
};

int PolySkin::vfunc_30(int a1) {
    int ptr;

    ptr = sub_006E97D0(112);
    if (ptr) {
        return ((Object *)ptr)->sub_00695280((int)this, a1);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_17 (0x00696760, 10 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PolySkin::vfunc_17 (Proto 0x00231EB0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_17 (Proto 0x00696760, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class PolySkin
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
    virtual bool vfunc_17(bool a1);
    char m_pad04[0x4C];
    bool m_Field50; // +0x50
};

bool PolySkin::vfunc_17(bool a1)
{
    m_Field50 = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_18 (0x00696770, 10 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PolySkin::vfunc_18 (Proto 0x00231EC0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_18 (Proto 0x00696770, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class PolySkin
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
    virtual int vfunc_18(int a1);
    char m_pad04[0x50];
    int m_Field54; // +0x54
};

int PolySkin::vfunc_18(int a1)
{
    m_Field54 = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_19 (0x006A4300, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PolySkin::vfunc_19 (Proto 0x00231ED0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_19 (Proto 0x006A4300, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class PolySkin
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
    virtual void vfunc_18();
    virtual bool vfunc_19();
    char m_pad04[0x4C];
    bool m_Field50; // +0x50
};

bool PolySkin::vfunc_19()
{
    return m_Field50;
}

}

// ============================================================================
// [VERIFIED] pure3d::PolySkin::vfunc_20 (0x006A4310, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PolySkin::vfunc_20 (Proto 0x00231EE0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PolySkin::vfunc_20 (Proto 0x006A4310, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class PolySkin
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
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual float vfunc_20();
    char m_pad04[0x50];
    float m_Field54; // +0x54
};

float PolySkin::vfunc_20()
{
    return m_Field54;
}

}

