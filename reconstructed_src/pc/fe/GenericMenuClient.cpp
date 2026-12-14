// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/GenericMenuClient.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_01 (0x005C4580, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericMenuClient::vfunc_01 (0x00197070), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C4580
// what: Calls virtual slot 0 on the embedded member object at +0x14.
// tool: Gemini 4 Neon

struct Embedded_005C4580
{
    virtual void vfunc_00();
    void Call() { vfunc_00(); }
};

class GenericMenuClient
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    char m_pad04[0x10];
    Embedded_005C4580 m_Field14; // +0x14
};

void GenericMenuClient::vfunc_01()
{
    m_Field14.Call();
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_04 (0x005C4590, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a method on a member object and plays a frontend sound unless the flag is set.
// ============================================================================
// bin: pc
// va: 0x005C4590
// what: Calls a method on a member object and plays a frontend sound unless the flag is set.
// tool: claude-haiku
extern "C" void __cdecl FrontendPlaySound(int a);

struct Obj_005C4590
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
};

class Class_005C4590
{
public:
    void sub_005C4590(unsigned char a1, int a2);
    char m_pad00[0x14];
    Obj_005C4590 m_Field14;
};

void Class_005C4590::sub_005C4590(unsigned char a1, int a2)
{
    m_Field14.v3();
    if (!a1)
        FrontendPlaySound(a2);
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_05 (0x005C45B0, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a method on a member object and plays a frontend sound unless the flag is set.
// ============================================================================
// bin: pc
// va: 0x005C45B0
// what: Calls a method on a member object and plays a frontend sound unless the flag is set.
// tool: claude-haiku
extern "C" void __cdecl FrontendPlaySound(int id);

class Sub_005C45B0
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
};

class Class_005C45B0
{
public:
    void sub_005C45B0(unsigned char a1, int a2);
    char m_pad00[0x14];
    Sub_005C45B0 m_Field14;
};

void Class_005C45B0::sub_005C45B0(unsigned char a1, int a2)
{
    m_Field14.v4();
    if (!a1) {
        FrontendPlaySound(a2);
    }
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_06 (0x005C45D0, 21 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Plays a frontend sound unless the flag is set.
// ============================================================================
// bin: pc
// va: 0x005C45D0
// what: Plays a frontend sound unless the flag is set.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00194350 (0x00194350), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005C45D0 (0x005C45D0, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl FrontendPlaySound(int);

void __stdcall sub_005C45D0(bool a1, int a2)
{
    if (!a1) {
        FrontendPlaySound(a2);
    }
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_09 (0x005C5140, 71 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Menu client: deletes the item at the given position and removes it from its list; returns true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C5140.cpp --va 0x005C5140 --bin pc --match 'vfunc_09@GenericMenuClient@@|vfunc_09@GenericMenuClient@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C5140
// what: Menu client: deletes the item at the given position and removes it from its list; returns true.
// how: twin
// unit: same source as xb 0x00197A00 (GenericMenuClient::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

struct VObject {
    virtual void Unk_00(int);
};

extern "C" bool __fastcall sub_005C5140(char* value, int unused, int value2)
{
    int value3;
    int value4;
    int ptr3;
    int ptr4;
    int cursor = *(int*)((char*)(int)value + 4);
    int ptr = value2 << 2;
    int ptr2 = *(int*)((char*)ptr + cursor);
    if (ptr2 != 0) {
        ((VObject*)ptr2)->Unk_00(1);
        value3 = *(int*)((char*)(int)value + 4);
        value4 = *(int*)((char*)(int)value + 8);
        ptr3 = value3 + ptr;
        cursor = ptr3 + 4;
        if (cursor != value4) {
            ptr4 = ptr3 - cursor;
            do {
                *(int*)((char*)ptr4 + cursor) = *(int*)cursor;
                cursor += 4;
            } while (cursor != value4);
        }
        *(int*)((char*)(int)value + 8) += -4;
    }
    return (bool)true;
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_10 (0x005C5190, 69 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Destroys the selected nonnull list object, shifts later pointers down and reduces the end pointer, then returns true.
// ============================================================================
// bin: pc
// va: 0x005C5190
// what: Destroys the selected nonnull list object, shifts later pointers down and reduces the end pointer, then returns true.
// tool: gpt-6-luna
// how: read

extern "C" void _ReadWriteBarrier();
struct Object {
    virtual void vfunc_00(int);
};

class Class_005C5190 {
  public:
    bool sub_005C5190();
    char m_pad00[0x4];
    long m_Field04;
    int m_Field08;
    char m_pad0C[0x1C];
    int m_Field28;
};

bool Class_005C5190::sub_005C5190() {
    int index = m_Field28;
    _ReadWriteBarrier();
    int off = index * 4;
    int elem = m_Field04;
    elem = *(int *)(off + elem);
    if (elem) {
        ((Object *)elem)->vfunc_00(1);
        int base = m_Field04 + off;
        int p = base + 4;
        int end = m_Field08;
        if (p != end) {
            int d = base - p;
            do {
                unsigned int t = *(int *)p;
                *(int *)(d + p) = t;
                p += 4;
            } while (p != end);
        }
        m_Field08 += -4;
    }
    return true;
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_02 (0x005C5F60, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C5F60.cpp --va 0x005C5F60 --bin pc --match 'vfunc_02@GenericMenuClient@@|vfunc_02@GenericMenuClient@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C5F60
// unit: same source as xb 0x001982A0 (GenericMenuClient::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// GenericMenuClient::vfunc_02 (0x001982A0, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_004A44D0(int);
extern "C" void __stdcall sub_005C5230(int);

class GenericMenuClient
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(bool a1, int a2);
};

void GenericMenuClient::vfunc_02(bool a1, int a2)
{
    int r_eax;

    sub_005C5230(1);
    r_eax = a1;
    if (!a1) {
        r_eax = a2;
        r_eax = sub_004A44D0(a2);
    }
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_03 (0x005C5F80, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C5F80.cpp --va 0x005C5F80 --bin pc --match 'vfunc_03@GenericMenuClient@@|vfunc_03@GenericMenuClient@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C5F80
// unit: same source as xb 0x001982C0 (GenericMenuClient::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// GenericMenuClient::vfunc_03 (0x001982C0, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_004A44D0(int);
extern "C" void __stdcall sub_005C5230(int);

class GenericMenuClient
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(bool a1, int a2);
};

void GenericMenuClient::vfunc_03(bool a1, int a2)
{
    int r_eax;

    sub_005C5230(0);
    r_eax = a1;
    if (!a1) {
        r_eax = a2;
        r_eax = sub_004A44D0(a2);
    }
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_07 (0x005C6150, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6150.cpp --va 0x005C6150 --bin pc --match 'vfunc_07@GenericMenuClient@@|vfunc_07@GenericMenuClient@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C6150
// unit: same source as xb 0x00198B50 (GenericMenuClient::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// GenericMenuClient::vfunc_07 (0x00198B50, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericMenuClient
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    int m_Field04; // +0x04
    char m_pad08[0x20];
    int m_Field28; // +0x28
    char m_pad2C[0xC];
    int m_Field38; // +0x38
};

int GenericMenuClient::vfunc_07()
{
    return *(int*)(m_Field04 + ((m_Field38 + m_Field28) * 4));
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_00 (0x005C61C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GenericMenuClient::vfunc_00 (0x005C61C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C6160(void);
extern "C" void __cdecl sub_0043CE70(int);

class GenericMenuClient
{
public:
    virtual GenericMenuClient* vfunc_00(int a1);
};

GenericMenuClient* GenericMenuClient::vfunc_00(int a1)
{
    sub_005C6160();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericMenuClient::vfunc_08 (0x005DBF80, 13 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericMenuClient::vfunc_08 (Proto 0x0016FC70), which was matched first;
// its addresses and names were swapped for this function's.
// GenericMenuClient::vfunc_08 (Proto 0x005DBF80, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericMenuClient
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
    virtual int vfunc_08(int a1);
    int m_Field04; // +0x04
};

int GenericMenuClient::vfunc_08(int a1)
{
    return *(int*)(m_Field04 + (a1 * 4));
}

