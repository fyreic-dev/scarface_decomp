// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/CollisionBehaviourTypeGroup.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_00 (0x00420A30, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CollisionBehaviourTypeGroup::vfunc_00 (0x00420A30, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FD72C[];

class CollisionBehaviourTypeGroup
{
public:
    virtual void* vfunc_00();
};

void* CollisionBehaviourTypeGroup::vfunc_00()
{
    return DAT_007FD72C;
}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_02 (0x00420F40, 9 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads flag bit 2 of the byte at +0x1E.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00420F40.cpp --va 0x00420F40 --bin pc --match 'vfunc_02@CollisionBehaviourTypeGroup@@|vfunc_02@CollisionBehaviourTypeGroup@'
// bin: pc
// va: 0x00420F40
// what: Reads flag bit 2 of the byte at +0x1E.
// how: twin
// unit: byte twin of xb 0x00012A20 (CollisionBehaviourTypeGroup::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'read one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_00420F40
{
public:
    bool sub_00420F40();
    char m_pad00[0x1E];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
};

bool Class_00420F40::sub_00420F40()
{
    return m_Flag2;
}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_13 (0x00420F50, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_13 (0x00012A30), which was matched first;
// its addresses and names were swapped for this function's.
// CollisionBehaviourTypeGroup::vfunc_13 (0x00420F50, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CollisionBehaviourTypeGroup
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
    char m_pad04[0x1A];
    unsigned char m_Field1E; // +0x1E
};

void CollisionBehaviourTypeGroup::vfunc_13()
{
    m_Field1E |= 2;
}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_01 (0x004220F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CollisionBehaviourTypeGroup::vfunc_01 (0x004220F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00420A20(void);
extern "C" void __cdecl sub_0043CE70(int);

class CollisionBehaviourTypeGroup
{
public:
    virtual void vfunc_00();
    virtual CollisionBehaviourTypeGroup* vfunc_01(int a1);
};

CollisionBehaviourTypeGroup* CollisionBehaviourTypeGroup::vfunc_01(int a1)
{
    sub_00420A20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_07 (0x004439E0, 27 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004439E0.cpp --va 0x004439E0 --bin pc --match 'vfunc_07@CollisionBehaviourTypeGroup@@|vfunc_07@CollisionBehaviourTypeGroup@'
// bin: pc
// va: 0x004439E0
// unit: byte twin of xb 0x0002AC70 (CollisionBehaviourTypeGroup::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CollisionBehaviourTypeGroup::vfunc_07 (0x0002AC70, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CollisionBehaviourTypeGroup
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
    virtual void vfunc_05(int);
    virtual void vfunc_06();
    virtual void vfunc_07();
};

void CollisionBehaviourTypeGroup::vfunc_07()
{
    vfunc_04(1);
    vfunc_05(1);
    vfunc_06();
}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_25 (0x00443AB0, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks whether the current pointer equals the supplied pointer.
// ============================================================================
// bin: pc
// va: 0x00443AB0
// what: Checks whether the current pointer equals the supplied pointer.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00443AB0.cpp --va 0x00443AB0 --bin pc --match sub_00443AB0@Obj --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
struct Entry {void* value;int other;};
extern "C" Entry* DAT_0080EFAC;
struct Obj {
 char pad[0x1c];unsigned short id;
 void* get() {unsigned short i=id;if(i!=65535)return DAT_0080EFAC[i].value;return 0;}
 unsigned char sub_00443AB0(void*);
};
unsigned char Obj::sub_00443AB0(void* p) {return get()==p;}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_03 (0x00443DE0, 114 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Hashes a nonempty name, optionally stores its lookup value, and replaces the object's hash-table registration when the key changes.
// ============================================================================
// bin: pc
// va: 0x00443DE0
// what: Hashes a nonempty name, optionally stores its lookup value, and replaces the object's hash-table registration when the key changes.
// tool: gpt-6-luna
// how: read

extern "C" int __cdecl sub_006DC230(char* a, int b);
extern "C" int __cdecl sub_004990B0(char* a, int b);
struct G_00443DE0;
extern "C" G_00443DE0* DAT_0080EE94;

struct G_00443DE0 {
    void sub_004BF0F0(void* a, unsigned key);
    void sub_004BEF50(void* a, int b);
};

class sub_00443DE0_Obj {
public:
    virtual void f0();
    void sub_00443DE0(char* a1);
    virtual void f1();
    virtual unsigned char f2();
    unsigned long m4;
    int pad8;
    int mc;
    char pad10[0x1e - 0x10];
    struct Flag{unsigned char low:2,enabled:1,high:5;} b1e;
};

void sub_00443DE0_Obj::sub_00443DE0(char* a1)
{
    b1e.enabled = f2();
    unsigned ebx = 0;
    if (a1 && *a1 != 0) {
        ebx = sub_006DC230(a1, 0);
        if (b1e.enabled) {
            m4 = sub_004990B0(a1, 0);
        }
    }
    if (ebx != (unsigned)mc) {
        if ((unsigned)mc > 0) {
            DAT_0080EE94->sub_004BEF50(this, mc);
        }
        mc = ebx;
        DAT_0080EE94->sub_004BF0F0(this,ebx);
    }
}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_04 (0x004444D0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004444D0.cpp --va 0x004444D0 --bin pc --match 'vfunc_04@CollisionBehaviourTypeGroup@@|vfunc_04@CollisionBehaviourTypeGroup@'
// bin: pc
// va: 0x004444D0
// unit: byte twin of xb 0x0002B700 (CollisionBehaviourTypeGroup::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CollisionBehaviourTypeGroup::vfunc_04 (0x0002B700, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00444200(void);

class CollisionBehaviourTypeGroup
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

void CollisionBehaviourTypeGroup::vfunc_04(int a1)
{
    sub_00444200();
}

// ============================================================================
// [VERIFIED] CollisionBehaviourTypeGroup::vfunc_06 (0x00445510, 58 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sends a named request when the linked object's low flag bit is set, otherwise invokes the base virtual operation.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00445510.cpp --va 0x00445510 --bin pc --match sub_00445510@Class_00445510
// bin: pc
// what: Sends a named request when the linked object's low flag bit is set, otherwise invokes the base virtual operation.
// va: 0x00445510
// tool: gpt-6-luna
// how: read

extern "C" char DAT_00736F10[];
extern "C" void __cdecl sub_00492520(int a, int b, int c);

union Mask{unsigned __int64 bits;struct{volatile unsigned lo;unsigned hi;};Mask(unsigned x){bits=x;} operator bool() const{return lo||hi;}};
class Base_00445510
{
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
    virtual void v13();
};

class Class_00445510 : public Base_00445510
{
public:
    void sub_00445510();
    char m_pad04[0x10];
    int m_Field14;
};

void Class_00445510::sub_00445510()
{

    if (m_Field14 != 0) {
        Mask local(*(int*)(m_Field14 + 0x10) & 1);
        if (local) {
            sub_00492520((int)this, 1, (int)DAT_00736F10);
            return;
        }
    }
    ((Base_00445510*)this)->v13();
}

