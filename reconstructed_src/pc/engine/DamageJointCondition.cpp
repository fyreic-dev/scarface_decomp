// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DamageJointCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DamageJointCondition::vfunc_08 (0x00593370, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as UpperBodyAnimStateCondition::vfunc_08 (0x000DD100), which was matched first;
// its addresses and names were swapped for this function's.
// DamageJointCondition::vfunc_08 (0x00593370, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007D1AB4[];

class DamageJointCondition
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
};

int DamageJointCondition::vfunc_08(int a1)
{
    int r_eax;

    r_eax = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 >= (unsigned int)1) goto L_16;
        r_eax = DAT_007D1AB4[a1];
    }
L_16:
    return r_eax;
}

// ============================================================================
// [VERIFIED] DamageJointCondition::vfunc_03 (0x00593640, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DamageJointCondition::vfunc_03 (0x00593640, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00593360(void);
extern "C" void __cdecl sub_006E9810(int);

class DamageJointCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DamageJointCondition* vfunc_03(int a1);
};

DamageJointCondition* DamageJointCondition::vfunc_03(int a1)
{
    sub_00593360();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] DamageJointCondition::vfunc_15 (0x00593660, 60 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up an object from a field of the argument and checks it against a table entry picked by a stored index.
// ============================================================================
// bin: pc
// va: 0x00593660
// what: Looks up an object from a field of the argument and checks it against a table entry picked by a stored index.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int DAT_007D1AB8[];
extern "C" int __cdecl sub_00443A00(int);

class Class_00571860
{
public:
    bool sub_00571860(int);
};

class Class_00593660
{
public:
    bool sub_00593660(int a1, int a2);
    char m_pad00[0x10];
    int m_Field10; // +0x10
};

bool Class_00593660::sub_00593660(int a1, int a2)
{
    bool r = false;
    if (a1) {
        int p = sub_00443A00(*(int*)(a1 + 0x1c));
        if (p) {
            r = ((Class_00571860*)p)->sub_00571860(DAT_007D1AB8[m_Field10]);
        }
    }
    return r;
}

