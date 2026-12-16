// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/BlendFrameController.cpp (16 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 16 of 19 functions matched (84.21%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_27 (0x0066A140, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: A blend controller's top layer's animation, or 0 when it has no layers.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A140.cpp --va 0x0066A140 --bin pc --match 'vfunc_27@BlendFrameController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066A140
// what: A blend controller's top layer's animation, or 0 when it has no layers.
// how: twin
// unit: same source as xb 0x00273560 (xb_00273560): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_0066A140
    {
        char m_pad00[0x18];
        float m_Weight;          // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        int m_Field24;           // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_0066A140 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

Animation* BlendFrameController::vfunc_27()
{
    if (m_Count > 0)
        return m_Layers[m_Count - 1].m_Animation;
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_12 (0x0066A2B0, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: A blend controller's frame rate: its top layer's animation's, or 30.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A2B0.cpp --va 0x0066A2B0 --bin pc --match 'vfunc_12@BlendFrameController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066A2B0
// what: A blend controller's frame rate: its top layer's animation's, or 30.
// how: twin
// unit: same source as xb 0x002736E0 (xb_002736E0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        char m_pad00[0x18];
        float m_Weight;          // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        int m_Field24;           // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

float BlendFrameController::vfunc_12()
{
    if (m_Count > 0)
        return m_Layers[m_Count - 1].m_Animation->m_FrameRate;
    return 30.0f;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_13 (0x0066A2D0, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: A blend controller's length in frames: its top layer's animation's, or 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A2D0.cpp --va 0x0066A2D0 --bin pc --match 'vfunc_13@BlendFrameController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066A2D0
// what: A blend controller's length in frames: its top layer's animation's, or 0.
// how: twin
// unit: same source as xb 0x00273700 (xb_00273700): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        char m_pad00[0x18];
        float m_Weight;          // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        int m_Field24;           // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

float BlendFrameController::vfunc_13()
{
    if (m_Count > 0)
        return m_Layers[m_Count - 1].m_Animation->m_NumFrames;
    return 0.0f;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_15 (0x0066A2F0, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the float at the start of the last active blend entry when the entry count at +0x1C is positive, or the default float at DAT_0039D584.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A2F0.cpp --va 0x0066A2F0 --bin pc --match 'vfunc_15@BlendFrameController@pure3d@@|vfunc_15@BlendFrameController@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066A2F0
// what: Returns the float at the start of the last active blend entry when the entry count at +0x1C is positive, or the default float at DAT_0039D584.
// how: twin
// unit: same source as xb 0x00273720 (pure3d::BlendFrameController::vfunc_15): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Gemini 4 Neon (the xb match), carried over by port_twins.py

extern "C" const float DAT_0072F994;

namespace pure3d {

struct BlendEntry_0066A2F0
{
    float m_Field00;
    char m_pad04[0x28];
};

class BlendFrameController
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
    virtual float vfunc_15();
    char m_pad04[0x18];
    unsigned int m_Count; // +0x1C
    BlendEntry_0066A2F0 m_Entries[4]; // +0x20
};

float BlendFrameController::vfunc_15()
{
    if (m_Count > 0)
        return m_Entries[m_Count - 1].m_Field00;
    return DAT_0072F994;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_17 (0x0066A310, 66 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the two values of the last entry in the array, or zeros when the array is empty.
// ============================================================================
// bin: pc
// va: 0x0066A310
// what: Returns the two values of the last entry in the array, or zeros when the array is empty.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// Same machine code as sub_00244F30 (Proto 0x00244F30), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Returns the last entry's two values from the object's array, or zeroes both when the array is empty.
// origin-how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __fastcall sub_0066A310(char* value, int unused, int obj, int obj2)
{
    int value2;
    int value3;
    int value4;
    int value5;
    int result = *(unsigned int*)((char*)(int)value + 0x1c);
    if ((unsigned int)result > 0) {
        value2 = result + -1;
        value3 = value2 + (value2 << 1);
        value4 = (value3 << 1) << 1;
        value5 = value4 - value2;
        result = (int)value + value5 * 4;
        *(int*)obj = *(int*)((char*)result + 0x24);
        result = *(int*)((char*)result + 0x28);
        *(int*)obj2 = result;
        return result;
    }
    *(int*)obj = 0;
    result = obj2;
    *(int*)result = 0;
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_18 (0x0066A360, 121 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets a new state, updates the last entry's value and flag from it, and resets a counter when the value is at its default.
// ============================================================================
// bin: pc
// va: 0x0066A360
// what: Sets a new state, updates the last entry's value and flag from it, and resets a counter when the value is at its default.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066A360.cpp --va 0x0066A360 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_18@BlendFrameController@pure3d@@|vfunc_18@BlendFrameController@pure3d@' --size 121

extern "C" float DAT_00768D7C;

struct Unk_0066A360_2 {
    char pad_00[0x38];   /* off 0x0 */
    float unk38;         /* off 0x38 */
    char pad_3C[0x4];    /* off 0x3c */
    int unk40;           /* off 0x40 */
    unsigned char unk44; /* off 0x44 */
};

class Class_0066A360 {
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
    virtual float vfunc_22();

    void sub_0066A360(int arg0);

    char pad_04[0x10];  /* off 0x4 */
    int unk14;          /* off 0x14 */
    int unk18;          /* off 0x18 */
    unsigned int unk1C; /* off 0x1c */
};

void Class_0066A360::sub_0066A360(int arg0) {
    if (unk14 == arg0) {
        return;
    }
    unk14 = arg0;
    unsigned int count = unk1C;
    if (count <= 0) {
        return;
    }
    int index = (int)count - 1;
    int stride = index + index * 2;
    stride = stride + stride;
    stride = stride + stride;
    stride = stride - index;
    Unk_0066A360_2 *elem = (Unk_0066A360_2 *)((char *)this + stride * 4);
    elem->unk40 = arg0;
    float value = vfunc_22();
    elem->unk38 = value;
    if (elem->unk40 == 0 && value == DAT_00768D7C) {
        unk18 = 0;
    }
    int state = elem->unk40;
    elem->unk44 = (state == 3 || state == 5) ? 0 : 1;
}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_20 (0x0066A3E0, 103 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets a new state and updates the last entry's value, flag, and reset counter to match.
// ============================================================================
// bin: pc
// va: 0x0066A3E0
// what: Sets a new state and updates the last entry's value, flag, and reset counter to match.
// tool: claude-haiku
struct Self {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual float f22();
    char pad04[0x14];
    int m18;
    unsigned int m1c;
    void sub_0066A3E0(int a1);
};

struct Unk_0066A3E0_Entry {
    char pad_00[0x38]; /* off 0x0 */
    union {
        float unk38;   /* off 0x38 */
        int unk38_int; /* off 0x38 */
    };
    int unk3C;           /* off 0x3C */
    int unk40;           /* off 0x40 */
    unsigned char unk44; /* off 0x44 */
};

void Self::sub_0066A3E0(int a1) {
    unsigned int count;
    unsigned int index;
    unsigned int value;
    Unk_0066A3E0_Entry *entry;

    if (m18 == a1) {
        return;
    }
    count = m1c;
    m18 = a1;
    if (count <= 0) {
        return;
    }
    index = count - 1;
    value = index * 3;
    value = value * 2;
    value = value * 2;
    value = value - index;
    entry = (Unk_0066A3E0_Entry *)((int)this + value * 4);
    entry->unk3C = a1;
    if (entry->unk40 == 0 && entry->unk38_int == 0x7f7fffff) {
        m18 = 0;
    }
    entry->unk38 = f22();
    value = entry->unk40;
    entry->unk44 = (value != 3 && value != 5) ? 1 : 0;
}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_21 (0x0066A450, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: A blend controller's slot 21: from its top layer (its own value, else whether its animation is not cyclic), or the controller's own value.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A450.cpp --va 0x0066A450 --bin pc --match 'vfunc_21@BlendFrameController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066A450
// what: A blend controller's slot 21: from its top layer (its own value, else whether its animation is not cyclic), or the controller's own value.
// how: twin
// unit: same source as xb 0x00273870 (xb_00273870): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        char m_pad00[0x18];
        float m_Weight;          // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        int m_Field24;           // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

int BlendFrameController::vfunc_21()
{
    if (m_Count > 0)
    {
        unsigned int i = m_Count - 1;
        if (m_Layers[i].m_Field20 == 0)
        {
            if (m_Layers[i].m_Animation)
                return !m_Layers[i].m_Animation->m_Cyclic;
        }
        else
            return m_Layers[i].m_Field1C;
    }
    return m_Field18;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_23 (0x0066A490, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: A blend controller's top layer's weight, or 0 when it has no layers.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A490.cpp --va 0x0066A490 --bin pc --match 'vfunc_23@BlendFrameController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066A490
// what: A blend controller's top layer's weight, or 0 when it has no layers.
// how: twin
// unit: same source as xb 0x002738B0 (xb_002738B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        char m_pad00[0x18];
        float m_Weight;          // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        int m_Field24;           // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

float BlendFrameController::vfunc_23()
{
    if (m_Count > 0)
        return m_Layers[m_Count - 1].m_Weight;
    return 0.0f;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_24 (0x0066A4B0, 34 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Says whether a one-layer blend controller's layer has (almost) no weight.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A4B0.cpp --va 0x0066A4B0 --bin pc --match 'vfunc_24@BlendFrameController'
// bin: pc
// va: 0x0066A4B0
// what: Says whether a one-layer blend controller's layer has (almost) no weight.
// how: twin
// unit: byte twin of xb 0x002738D0 (xb_002738D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        char m_pad00[0x18];
        float m_Weight;          // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        int m_Field24;           // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

bool BlendFrameController::vfunc_24()
{
    if (m_Count == 1)
        return m_Layers[0].m_Weight <= 1e-6f;
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_09 (0x0066A4E0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: A blend controller's slot 9: slot 30 when it has one layer, else slot 31.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A4E0.cpp --va 0x0066A4E0 --bin pc --match 'vfunc_09@BlendFrameController'
// bin: pc
// va: 0x0066A4E0
// what: A blend controller's slot 9: slot 30 when it has one layer, else slot 31.
// how: twin
// unit: byte twin of xb 0x00273900 (xb_00273900): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        char m_pad00[0x18];
        float m_Weight;          // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        int m_Field24;           // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

void BlendFrameController::vfunc_09()
{
    if (m_Count == 1)
        vfunc_30();
    else
        vfunc_31();
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_16 (0x0066B070, 171 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates the last entry's scalar bounds, clamps its current value and refreshes cached value and status fields when either bound changes.
// ============================================================================
// bin: pc
// va: 0x0066B070
// what: Updates the last entry's scalar bounds, clamps its current value and refreshes cached value and status fields when either bound changes.
// tool: gpt-6.1-sol
// how: read

struct Elem {char pad00[0x20];volatile float f20,f24,f28;char pad2c[0xc];float f38;char pad3c[4];int f40;unsigned char f44;char tail[7];};
class Class_0066B070 {public:virtual void v00();virtual void v01();virtual void v02();virtual void v03();virtual void v04();virtual void v05();virtual void v06();virtual void v07();virtual void v08();virtual void v09();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual float v22();void sub_0066B070(float a1,float a2);char pad04[0x18];unsigned m1c;Elem m20[1];};
void Class_0066B070::sub_0066B070(float a1,float a2){if(m1c<=0)return;unsigned i=m1c-1;unsigned triple=i+i*2;unsigned offset=triple*4-i;Elem*e=(Elem*)((char*)this+offset*4);
if(a1!=e->f24||a2!=e->f28){e->f24=a1;e->f28=a2;
float f;if(e->f20>=e->f24&&e->f20<=e->f28)f=e->f20;else if(e->f20>e->f28)f=e->f28;else f=e->f24;e->f20=f;
e->f38=v22();e->f44=(e->f40==3||e->f40==5)?0:1;}}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_25 (0x0066B120, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets a blend controller: slot 32 when it has several layers, the one layer when it has one; then no mode and rate 1.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066B120.cpp --va 0x0066B120 --bin pc --match 'vfunc_25@BlendFrameController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066B120
// what: Resets a blend controller: slot 32 when it has several layers, the one layer when it has one; then no mode and rate 1.
// how: twin
// unit: same source as xb 0x002744D0 (xb_002744D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController();   // 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17(int* a, float* b);       // +0x44
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        void sub_0066A9B0();     // resets it
        int m_Field00;           // +0x00
        int m_Field04;           // +0x04
        float m_End;             // +0x08
        int m_Field0C;           // +0x0C
        float m_Start;           // +0x10
        float m_Rate;            // +0x14
        float m_Frame;           // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        bool m_Field24;          // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual void vfunc_17(int* a, float* b);
    virtual void vfunc_25();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    virtual void vfunc_32();       // +0x80
    bool sub_00273920(int state);
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20 (three: the destructor 0x274170 runs three member destructors)
};

void BlendFrameController::vfunc_25()
{
    while (m_Count > 1)
        vfunc_32();
    if (m_Count == 1)
        m_Layers[0].sub_0066A9B0();
    m_Field14 = 0;
    m_Field18 = 0;
    m_Field10 = 1.0f;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_32 (0x0066B290, 255 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Removes the first entry by shifting later entries down, manages object references, decrements the count, and resets the vacated entry.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066B290.cpp --va 0x0066B290 --bin pc --match sub_0066B290@Owner
// bin: pc
// what: Removes the first entry by shifting later entries down, manages object references, decrements the count, and resets the vacated entry.
// va: 0x0066B290
// tool: claude-opus
// how: read

struct Obj { virtual void v0(); virtual void v1(); char pad[8]; float f0c; };
struct Ref {
    Obj* p;
    void Release() { if (p) p->v1(); p = 0; }
};
struct Ent {
    unsigned long a0, a1;
    float f8;
    unsigned long a3, a4;
    float f14, f18;
    unsigned long a7, a8;
    unsigned char b24;
    Ref r;
};
extern "C" float DAT_00763FFC;
extern "C" float DAT_0072F994;
struct Owner {
    unsigned char pad[0x1c];
    unsigned count;
    Ent ents[16];
    void sub_0066B290();
};

void Owner::sub_0066B290() {
    for (unsigned i = 1; i < count; ++i) {
        Ent* cur = &ents[i - 1];
        Ent* nxt = &ents[i];
        Obj* np = nxt->r.p;
        if (np) np->v0();
        if (cur->r.p) cur->r.p->v1();
        cur->r.p = np;
        cur->a0 = nxt->a0; cur->a1 = nxt->a1; cur->f8 = nxt->f8;
        cur->a3 = nxt->a3; cur->a4 = nxt->a4; cur->f14 = nxt->f14; cur->f18 = nxt->f18;
        cur->a7 = nxt->a7; cur->a8 = nxt->a8; cur->b24 = nxt->b24;
    }
    if (count > 0) {
        --count;
        ents[count].r.Release();
        Ent* e = &ents[count];
        e->a0 = 0;
        e->a1 = 0;
        float v;
        if (e->r.p) {
            float d = e->r.p->f0c - DAT_00763FFC;
            v = (d < DAT_0072F994) ? DAT_0072F994 : d;
        } else {
            v = DAT_0072F994;
        }
        e->f8 = v;
        e->a3 = 0;
        e->a4 = 0;
        e->f14 = 1.0f;
        e->f18 = 3.402823466e+38F;
        e->a7 = 0;
        e->a8 = 0;
        e->b24 = 1;
    }
}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_03 (0x0066B470, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BlendFrameController::vfunc_03 (0x0066B470, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0066AD80(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class BlendFrameController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual BlendFrameController* vfunc_03(int a1);
};

BlendFrameController* BlendFrameController::vfunc_03(int a1)
{
    sub_0066AD80();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::BlendFrameController::vfunc_29 (0x0066B490, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls 0x274510 again and again while a layer in use plays an animation whose mode byte is neither 0 nor 1.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066B490.cpp --va 0x0066B490 --bin pc --match 'vfunc_29@BlendFrameController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0066B490
// what: Calls 0x274510 again and again while a layer in use plays an animation whose mode byte is neither 0 nor 1.
// how: twin
// unit: same source as xb 0x002748A0 (xb_002748A0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600
extern "C" void* __cdecl OperatorNew(unsigned int size);   // 0x27590
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);   // 0x23F760
extern "C" void __cdecl OperatorDelete_Lib(void* p);           // 0x23F7A0

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_04();
    virtual LoadObject* vfunc_05();            // +0x14: a copy
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    Entity();   // 0x242DA0
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class FrameController : public Entity
{
public:
    FrameController() : m_Field0C(false), m_Field0D(true) {}   // also out of line at 0x2731A0
    virtual ~FrameController() {}   // also out of line at 0x2731F0
    virtual void vfunc_07();
    virtual void vfunc_08(float delta, bool a);   // +0x20
    virtual void vfunc_09();                      // +0x24: advances
    virtual void vfunc_10(); virtual void vfunc_11();
    virtual float vfunc_12();                     // +0x30: its length
    virtual float vfunc_13();                     // +0x34
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17(int* a, float* b);       // +0x44
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual float vfunc_23();                     // +0x5C
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class Animation : public Entity
{
public:
    float m_NumFrames;           // +0x0C
    float m_FrameRate;           // +0x10
    bool m_Cyclic;               // +0x14
    char m_pad15[0x1B];
    char m_Field30;              // +0x30
};

class AnimationFrameController : public FrameController
{
public:
    float m_Field10;      // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

class BlendFrameController : public AnimationFrameController
{
public:
    // One layer of the blend (no type information; named by its first use).
    struct Struct_00273560
    {
        ~Struct_00273560()
        {
            if (m_Animation)
            {
                m_Animation->vfunc_01();
                m_Animation = 0;
            }
        }
        void sub_00273DD0();     // resets it
        int m_Field00;           // +0x00
        int m_Field04;           // +0x04
        float m_End;             // +0x08
        int m_Field0C;           // +0x0C
        float m_Start;           // +0x10
        float m_Rate;            // +0x14
        float m_Frame;           // +0x18
        int m_Field1C;           // +0x1C
        int m_Field20;           // +0x20
        bool m_Field24;          // +0x24
        Animation* m_Animation;  // +0x28
    };

    virtual ~BlendFrameController();
    virtual void vfunc_09();
    virtual float vfunc_12();
    virtual void vfunc_17(int* a, float* b);
    virtual void vfunc_25();
    virtual float vfunc_13();
    virtual int vfunc_21();
    virtual float vfunc_23();
    virtual bool vfunc_24();
    virtual void vfunc_26();
    virtual Animation* vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29();
    virtual void vfunc_30() = 0;   // +0x78
    virtual void vfunc_31() = 0;   // +0x7C
    virtual void vfunc_32();       // +0x80
    void sub_0066B160();
    bool HasBlendingLayer();
    bool sub_00273920(int state);
    bool sub_00273960();

    unsigned int m_Count;        // +0x1C
    Struct_00273560 m_Layers[3]; // +0x20
};

// True when a layer in use plays an animation whose mode byte is neither 0 nor 1 (inline at its caller).
inline bool BlendFrameController::HasBlendingLayer()
{
    for (unsigned int i = 0; i < m_Count; i++)
    {
        Animation* animation = m_Layers[i].m_Animation;
        if (animation && animation->m_Field30 != 1 && animation->m_Field30 != 0)
            return true;
    }
    return false;
}

void BlendFrameController::vfunc_29()
{
    while (HasBlendingLayer())
        sub_0066B160();
}

}

