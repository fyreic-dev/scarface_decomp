// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TODObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TODObject::vfunc_00 (0x005EC870, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// TODObject::vfunc_00 (0x005EC870, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B11C[];

class TODObject
{
public:
    virtual void* vfunc_00();
};

void* TODObject::vfunc_00()
{
    return DAT_0082B11C;
}

// ============================================================================
// [VERIFIED] TODObject::vfunc_01 (0x005ECAB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TODObject::vfunc_01 (0x005ECAB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005EC850(void);
extern "C" void __cdecl sub_0043CE70(int);

class TODObject
{
public:
    virtual void vfunc_00();
    virtual TODObject* vfunc_01(int a1);
};

TODObject* TODObject::vfunc_01(int a1)
{
    sub_005EC850();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TODObject::vfunc_04 (0x005ECAD0, 323 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Applies six groups of stored values and, unless alternate mode is set, updates camera field of view, time of day and other settings.
// ============================================================================
// bin: pc
// va: 0x005ECAD0
// what: Applies six groups of stored values and, unless alternate mode is set, updates camera field of view, time of day and other settings.
// tool: gpt-6.2-sol
// how: read

extern "C" void __stdcall sub_004444D0(int);
extern "C" void __cdecl sub_00461B60(int,int);
extern "C" void __cdecl sub_00461C30(int,int);
extern "C" void __cdecl sub_00461C50(int,int);
extern "C" int __cdecl sub_006DC230(int,int);
extern "C" void __cdecl sub_00461B80(int,int);
extern "C" void __cdecl sub_00461BA0(int,int);
extern "C" void __cdecl sub_00461B50(bool);
extern "C" void __cdecl sub_00461B00(unsigned);
extern "C" void __cdecl sub_00464D30(unsigned,unsigned,int);
extern "C" void __cdecl sub_00461C10(float,float,float);
extern "C" void __cdecl sub_00461BC0(unsigned char);
extern "C" void __cdecl sub_00461AE0(unsigned*,unsigned*,int*);
extern "C" float DAT_0072F994,DAT_00763FFC;

class Class_005ECAD0 {
public:
    void sub_005ECAD0(int);
    char pad[0x30];
    unsigned char enabled;
    unsigned field34,field38,field3c;
    int values[5][6];
    unsigned char fieldB8;
    float fieldBC,fieldC0,fieldC4;
    unsigned char fieldC8;
};

void Class_005ECAD0::sub_005ECAD0(int argument)
{
    sub_004444D0(argument);
    int i=0;
    int* p=values[1];
    do {
        sub_00461B60(i,p[-6]);
        sub_00461C30(i,p[0]);
        sub_00461C50(i,p[6]);
        if (int value=p[12]) sub_00461B80(i,sub_006DC230(value,0));
        if (int value=p[18]) sub_00461BA0(i,sub_006DC230(value,0));
        ++i;
        ++p;
    } while (i<6);
    if (!fieldC8) {
        sub_00461B50(!enabled);
        sub_00461B00(field34);
        sub_00464D30(field38,field3c,0);
        float& value=*reinterpret_cast<float*>(&argument);
        if (fieldBC>=DAT_0072F994 && fieldBC<=DAT_00763FFC) value=fieldBC;
        else {
            value=1.0f;
            if (!(fieldBC>DAT_00763FFC)) value=0.0f;
        }
        sub_00461C10(value,fieldC0,fieldC4);
        sub_00461BC0(fieldB8);
    } else {
        sub_00461AE0(&field38,&field3c,&argument);
    }
}

