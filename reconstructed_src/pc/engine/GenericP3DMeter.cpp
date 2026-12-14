// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericP3DMeter.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_09 (0x005A23D0, 60 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericP3DMeter::vfunc_09 (0x0018EF10), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005A23D0
// what: 3D meter: finds its model by name, keeps its animation and stores the animation's length; returns whether all were found.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual double Unk_0D();
};

extern "C" int __cdecl sub_00438F20(...);

extern "C" bool __fastcall sub_005A23D0(char* value, int unused, int obj)
{
    int ptr2;
    int ptr = obj;
    if (ptr != 0) {
        ptr = (int)sub_00438F20((unsigned int)ptr);
        *(int*)((char*)(int)value + 0x10) = ptr;
        if (ptr != 0) {
            ptr = *(int*)((char*)ptr + 0x2c);
            ptr2 = *(int*)((char*)ptr + 0x38);
            *(int*)((char*)(int)value + 0xc) = ptr2;
            if (ptr2 != 0) {
                *(float*)((char*)(int)value + 0x14) = (float)((VObject*)ptr2)->Unk_0D();
                return (bool)true;
            }
        }
    }
    return (bool)false;
}

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_08 (0x005A2410, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericP3DMeter::vfunc_08 (0x0018EF50), which was matched first;
// its addresses and names were swapped for this function's.
// GenericP3DMeter::vfunc_08 (0x005A2410, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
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
};

class GenericP3DMeter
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
    char m_pad04[0xC];
    Field10* m_Field10; // +0x10
};

void GenericP3DMeter::vfunc_08()
{
    m_Field10->vfunc_17();
}

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_10 (0x005A2470, 27 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | 1 external relocation(s) unchecked
// What it does: Hands its number, cut down to a whole number, to slot 29 of the object at +0x10.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A2470.cpp --va 0x005A2470 --bin pc --match 'vfunc_10@GenericP3DMeter@'
// bin: pc
// va: 0x005A2470
// what: Hands its number, cut down to a whole number, to slot 29 of the object at +0x10.
// how: twin
// unit: byte twin of xb 0x0018F430 (xb_0018F430): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class Object_005A2470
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
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29(short value);   // +0x74: a narrow whole number (the bytes show 16 or 8 bits, not which)
};

class GenericP3DMeter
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
    virtual void vfunc_10(float value);
    char m_pad04[0x0C];
    Object_005A2470* m_Field10;  // +0x10
};

void GenericP3DMeter::vfunc_10(float value)
{
    m_Field10->vfunc_29((short)value);
}

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_11 (0x005A2490, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericP3DMeter::vfunc_11 (Proto 0x0016B5C0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericP3DMeter::vfunc_11 (Proto 0x005A2490, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
    void sub_004388F0();
};

class GenericP3DMeter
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
    char m_pad04[0xC];
    Field10* m_Field10; // +0x10
};

void GenericP3DMeter::vfunc_11()
{
    m_Field10->sub_004388F0();
}

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_00 (0x005A2880, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GenericP3DMeter::vfunc_00 (0x005A2880, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A23C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GenericP3DMeter
{
public:
    virtual GenericP3DMeter* vfunc_00(int a1);
};

GenericP3DMeter* GenericP3DMeter::vfunc_00(int a1)
{
    sub_005A23C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_01 (0x005A28A0, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably clamps the given value into a range and updates this object's smoothed offset from it.
// ============================================================================
// bin: pc
// va: 0x005A28A0
// what: Probably clamps the given value into a range and updates this object's smoothed offset from it.
// how: read
// tool: gemini-4 (high effort)
extern "C" float DAT_0072F994;
extern "C" float DAT_007D3F4C;

class Class_005A28A0
{
public:
    void sub_005A28A0(float a1);
    char m_pad00[0x4];
    float m_Field04; // +0x04
    float m_Field08; // +0x08
    char m_pad0C[0xC];
    float m_Field18; // +0x18
    float m_Field1C; // +0x1C
    bool m_Field20; // +0x20
};

void Class_005A28A0::sub_005A28A0(float a1)
{
    if (a1 >= 0.0f && a1 <= m_Field08)
    {
    }
    else
    {
        if (a1 > m_Field08)
            a1 = m_Field08;
        else
            a1 = 0.0f;
    }
    if (m_Field20)
    {
        float f = m_Field1C;
        m_Field1C = 0.0f;
        m_Field04 += (f / DAT_007D3F4C) * m_Field18;
    }
    m_Field20 = true;
    m_Field18 = a1 - m_Field04;
}

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_06 (0x005A2900, 119 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Advances an animation timer and reports the current interpolated value, resetting when the cycle ends.
// ============================================================================
// bin: pc
// va: 0x005A2900
// what: Advances an animation timer and reports the current interpolated value, resetting when the cycle ends.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A2900.cpp --va 0x005A2900 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@GenericP3DMeter@@|vfunc_06@GenericP3DMeter@' --size 119

extern "C" float DAT_007D3F4C;
extern "C" float DAT_0072F994;

class Class_005A2900 {
  public:
    char m_pad00[0x4];  /* off 0x00 */
    float m_Field04;    /* off 0x04 */
    char m_pad08[0x10]; /* off 0x08 */
    float m_Field18;    /* off 0x18 */
    float m_Field1C;    /* off 0x1C */
    char m_Field20;     /* off 0x20 */
    void sub_005A2420(float arg0);
    void sub_005A2900(float *arg0);
};

void Class_005A2900::sub_005A2900(float *arg0) {
    float value = arg0[2] + m_Field1C;
    m_Field1C = value;
    if (value >= DAT_007D3F4C) {
        m_Field04 = m_Field04 + m_Field18;
        m_Field1C = 0;
        m_Field18 = 0;
    }
    if (m_Field18 == DAT_0072F994) {
        sub_005A2420(m_Field04);
        m_Field20 = 0;
        return;
    }
    sub_005A2420(m_Field1C / DAT_007D3F4C * m_Field18 + m_Field04);
}

// ============================================================================
// [VERIFIED] GenericP3DMeter::vfunc_02 (0x005A2980, 142 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets a status field, stores a clamped and optionally truncated value and sends a scaled fraction of the maximum to an attached object.
// ============================================================================
// bin: pc
// va: 0x005A2980
// what: Resets a status field, stores a clamped and optionally truncated value and sends a scaled fraction of the maximum to an attached object.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A2980.cpp --va 0x005A2980 --bin pc --match '?sub_005A2980@Class_005A2980@@QAEXM@Z'

extern "C" float DAT_0072F994;

struct Obj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v06();
    virtual void v05();
    virtual void v07();
    virtual void v08();
    virtual void v10();
    virtual void v09();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(float f);
};


class Class_005A2980{public:int m0;float m4,m8;Obj*p;int m10;float m14;int m18;void sub_005A2980(float);__declspec(noinline)void sub_005A27E0(float);};
__forceinline float clamp(float v,const float&hi){return(v>=0.0f&&v<=hi)?v:(v>hi?hi:0.0f);}
void Class_005A2980::sub_005A27E0(float v){if(*(int*)&m8==0x3f800000)m4=clamp(v,m8);else m4=(float)(int)clamp(v,m8);}
void Class_005A2980::sub_005A2980(float v){
m18=0;
float c=(v>=0.0f&&v<=m8)?v:(v>m8?m8:0.0f);
sub_005A27E0(c);
if(m8>DAT_0072F994){if(p)p->v14((m4/m8)*m14);}else{if(p)p->v14(0);}
}

