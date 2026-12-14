// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericMeter.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericMeter::vfunc_03 (0x004C8FF0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericMeter::vfunc_03 (Proto 0x0016B4F0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericMeter::vfunc_03 (Proto 0x004C8FF0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericMeter
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float vfunc_03();
    float m_Field04; // +0x04
};

float GenericMeter::vfunc_03()
{
    return m_Field04;
}

// ============================================================================
// [VERIFIED] GenericMeter::vfunc_04 (0x005A2350, 37 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores the given value, or 1.0 if it is below the threshold.
// ============================================================================
// bin: pc
// va: 0x005A2350
// what: Stores the given value, or 1.0 if it is below the threshold.
// tool: claude-haiku
extern "C" const float DAT_0072f994;

class Class_005A2350
{
public:
    void sub_005A2350(float a1);
    char m_pad00[8];
    float m_Field08;
};

void Class_005A2350::sub_005A2350(float a1)
{
    if (a1 >= DAT_0072f994)
        m_Field08 = a1;
    else
        m_Field08 = 1.0f;
}

// ============================================================================
// [VERIFIED] GenericMeter::vfunc_05 (0x005A2380, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericMeter::vfunc_05 (Proto 0x0016B520), which was matched first;
// its addresses and names were swapped for this function's.
// GenericMeter::vfunc_05 (Proto 0x005A2380, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericMeter
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual float vfunc_05();
    char m_pad04[0x4];
    float m_Field08; // +0x08
};

float GenericMeter::vfunc_05()
{
    return m_Field08;
}

// ============================================================================
// [VERIFIED] GenericMeter::vfunc_00 (0x005A27C0, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundSequenceLoader::vfunc_03 (0x00065190), which was matched first;
// its addresses and names were swapped for this function's.
// GenericMeter::vfunc_00 (0x005A27C0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074DA74[];
extern "C" void __cdecl sub_0043CE70(int);

class GenericMeter
{
public:
    virtual GenericMeter* vfunc_00(int a1);
};

GenericMeter* GenericMeter::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_0074DA74;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericMeter::vfunc_01 (0x005A27E0, 149 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clamps the input to the configured range and stores it as a float when the maximum is one, otherwise truncates it to an integer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A27E0.cpp --va 0x005A27E0 --bin pc --match sub_005A27E0@Class_005A27E0
// bin: pc
// what: Clamps the input to the configured range and stores it as a float when the maximum is one, otherwise truncates it to an integer.
// va: 0x005A27E0
// tool: gpt-6.1-sol
// how: read

extern "C" const float DAT_0072F994;
class Class_005A27E0{public:int pad;float val,max;void sub_005A27E0(float);};
__forceinline float clamp(float v,const float&hi){return (v>=DAT_0072F994&&v<=hi)?v:(v>hi?hi:DAT_0072F994);}
void Class_005A27E0::sub_005A27E0(float v){if(*(int*)&max==0x3f800000)val=clamp(v,max);else val=(float)(int)clamp(v,max);}

