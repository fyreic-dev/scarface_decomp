// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDColourFadeAnimation.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDColourFadeAnimation::vfunc_05 (0x005DB340, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDColourFadeAnimation::vfunc_05 (0x001C4B80), which was matched first;
// its addresses and names were swapped for this function's.
// HUDColourFadeAnimation::vfunc_05 (0x005DB340, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class HUDColourFadeAnimation
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(bool a1, bool a2, bool a3);
    char m_pad04[0x20];
    bool m_Field24; // +0x24
    bool m_Field25; // +0x25
    bool m_Field26; // +0x26
};

bool HUDColourFadeAnimation::vfunc_05(bool a1, bool a2, bool a3)
{
    m_Field24 = a1;
    m_Field25 = a2;
    m_Field26 = a3;
    return a3;
}

// ============================================================================
// [VERIFIED] HUDColourFadeAnimation::vfunc_02 (0x005DBD60, 123 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Restarts the colour fade, starting from the target element's current colour when asked.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005DBD60.cpp --va 0x005DBD60 --bin pc --match 'vfunc_02@HUDColourFadeAnimation@@|vfunc_02@HUDColourFadeAnimation@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005DBD60
// what: Restarts the colour fade, starting from the target element's current colour when asked.
// how: twin
// unit: same source as xb 0x001C5520 (HUDColourFadeAnimation::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
};
struct VObject2 {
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
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20(int, int, int);
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual int Unk_04();
};

extern "C" void __fastcall sub_005DBD60(char* value, int unused, int value2)
{
    float f;
    int ptr;
    int ptr2;
    int value3;
    int value4;
    int ptr3;
    *(float*)((char*)(int)value + 0x18) = (float)0;
    if ((unsigned char)value2 != 0) {
        f = *(float*)((char*)(int)value + 8);
    } else {
        f = *(float*)((char*)(int)value + 0xc);
    }
    *(float*)((char*)(int)value + 0xc) = f;
    *(float*)((char*)(int)value + 8) = f;
    ((VObject*)(int)value)->Unk_04();
    *(unsigned char*)((char*)(int)value + 0x1c) = 1;
    if ((unsigned char)value2 != 0) {
        ptr = *(int*)((char*)(int)value + 4);
        if (ptr != 0) {
            if (*(int*)((char*)ptr + 0x10) != 0) {
                ptr2 = *(int*)*(int*)ptr;
                value3 = (int)value + 38;
                value4 = (int)value + 37;
                ptr3 = (int)value + 36;
                ((VObject2*)ptr2)->Unk_20(ptr3, value4, value3);
                *(float*)((char*)(int)value + 0xc) = (float)(int)*(unsigned char*)ptr3;
            }
        }
    }
    *(int*)((char*)(int)value + 8) = *(int*)((char*)(int)value + 0xc);
    ((VObject3*)(int)value)->Unk_04();
    *(unsigned char*)((char*)(int)value + 0x1c) = 1;
    return;
}

// ============================================================================
// [VERIFIED] HUDColourFadeAnimation::vfunc_04 (0x005DBDE0, 58 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Applies the colour fade's current level to the target element's colour, with the first channel scaled from 55 up to 255.
// ============================================================================
// bin: pc
// va: 0x005DBDE0
// what: Applies the colour fade's current level to the target element's colour, with the first channel scaled from 55 up to 255.
// tool: Claude Opus 5.5 (matching swarm)

// HUDColourFadeAnimation::vfunc_04 (PC 0x005DBDE0, 58 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_30();
    virtual int vfunc_31(unsigned char, unsigned char, unsigned char);
};

extern "C" float DAT_0074661C;
extern "C" float DAT_00756E1C;

struct Holder2 { Object* m_Object; };
struct Holder1 { Holder2* m_Holder; };

class HUDColourFadeAnimation
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    Holder1* m_Field04; // +0x04
    float m_Field08; // +0x08
};

void HUDColourFadeAnimation::vfunc_04()
{
    if (m_Field04) {
        Object* o = m_Field04->m_Holder->m_Object;
        o->vfunc_31((unsigned char)(m_Field08 * (200.0f / 255.0f) + DAT_0074661C), (unsigned char)m_Field08, (unsigned char)m_Field08);
    }
}

