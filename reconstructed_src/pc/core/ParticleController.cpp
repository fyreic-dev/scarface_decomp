// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ParticleController.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 9 of 10 functions matched (90.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_13 (0x0041C180, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ParticleController::vfunc_13 (Proto 0x000CF320), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleController::vfunc_13 (Proto 0x0041C180, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleController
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
    virtual float vfunc_13();
    char m_pad04[0x34];
    float m_Field38; // +0x38
};

float ParticleController::vfunc_13()
{
    return m_Field38;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_08 (0x006A11E0, 16 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ParticleController::vfunc_08 (Proto 0x0024E660), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleController::vfunc_08 (Proto 0x006A11E0, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleController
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
    virtual void vfunc_08(float a1, int a2);
    char m_pad04[0xC];
    float m_Field10; // +0x10
    char m_pad14[0x2C];
    float m_Field40; // +0x40
};

void ParticleController::vfunc_08(float a1, int a2)
{
    m_Field40 = (a1 * m_Field10) + m_Field40;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_12 (0x006A11F0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ParticleController::vfunc_12 (Proto 0x0024E670), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleController::vfunc_12 (Proto 0x006A11F0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleController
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
    virtual float vfunc_12();
    char m_pad04[0x38];
    float m_Field3C; // +0x3C
};

float ParticleController::vfunc_12()
{
    return m_Field3C;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_22 (0x006A1200, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 1 external relocation(s) unchecked
// What it does: A particle controller's length: the base answer when it has a mode, the largest float when it runs forever, else end minus start.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A1200.cpp --va 0x006A1200 --bin pc --match 'vfunc_22@ParticleController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x006A1200
// what: A particle controller's length: the base answer when it has a mode, the largest float when it runs forever, else end minus start.
// how: twin
// unit: same source as xb 0x00291D10 (xb_00291D10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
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
    virtual void vfunc_13();
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual void vfunc_23();
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class AnimationFrameController : public FrameController
{
public:
    AnimationFrameController() : m_Field10(1.0f) {}
    virtual float vfunc_22();   // 0x273210
    float m_Field10;      // +0x10
};

class SimpleFrameController : public AnimationFrameController
{
public:
    SimpleFrameController();
    virtual bool vfunc_24();    // 0x273540
    int m_Mode;           // +0x14
    int m_Field18;        // +0x18
    float m_Frame;        // +0x1C
    float m_Start;        // +0x20
    float m_End;          // +0x24
    float m_Field28;      // +0x28
    bool m_Field2C;       // +0x2C
    int m_Field30;        // +0x30
};

// What a particle controller drives (no type information here).
class Class_00291DC0
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18();
    virtual unsigned int vfunc_19();   // +0x4C: how many are still alive
    virtual void vfunc_20();
    virtual void vfunc_21();           // +0x54: resets
};

class ParticleController : public SimpleFrameController
{
public:
    ParticleController();
    virtual float vfunc_22();
    virtual bool vfunc_24();
    virtual void vfunc_25();
    unsigned int Count() const { return m_SystemsEnd - m_Systems; }

    bool m_Field34;              // +0x34
    float m_Field38;             // +0x38
    float m_Field3C;             // +0x3C
    int m_Field40;               // +0x40
    Class_00291DC0** m_Systems;      // +0x44
    Class_00291DC0** m_SystemsEnd;   // +0x48
};

float ParticleController::vfunc_22()
{
    if (m_Mode == 0)
    {
        if (m_Field34 == 1)
            return 3.402823466e+38f;
        return m_End - m_Start;
    }
    return SimpleFrameController::vfunc_22();
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_09 (0x006A1220, 154 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a time-dependent value, notifies listeners of the change and clears accumulated time.
// ============================================================================
// bin: pc
// va: 0x006A1220
// what: Advances a time-dependent value, notifies listeners of the change and clears accumulated time.
// how: read
// tool: gpt-6.1-sol
extern "C" float DAT_0073cb48;
extern "C" float __cdecl sub_0066EB90(void*, void*, float, float, float, float, bool, int);

class Obj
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(float, float, float);
};

class Cls_006A1220
{
public:
    void sub_006A1220();
    char m_pad00[0x14];
    int m_14;
    int m_18;
    float m_1c;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
    char m_pad30[0x0c];
    float m_3c;
    float m_40;
    Obj** m_44;
    Obj** m_48;
};

void Cls_006A1220::sub_006A1220()
{
    float t = m_3c * m_40 * 0.001f;
    float old = m_28;
    m_28 = sub_0066EB90(&m_1c, &m_2c, m_28, t, m_20, m_24, m_18 == 0, m_14);
    for (unsigned int i = 0; i < (unsigned int)(m_48-m_44); i++) {
        Obj* o = m_44[i];
        o->v18(m_28, old, t);
    }
    m_40 = 0.0f;
}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_24 (0x006A12C0, 77 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 1 external relocation(s) unchecked
// What it does: Says whether a particle controller is done: the base says so and none of its systems still has anything alive.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A12C0.cpp --va 0x006A12C0 --bin pc --match 'vfunc_24@ParticleController' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x006A12C0
// what: Says whether a particle controller is done: the base says so and none of its systems still has anything alive.
// how: twin
// unit: same source as xb 0x00291DC0 (xb_00291DC0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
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
    virtual void vfunc_13();
    virtual void vfunc_14(float frame);           // +0x38: sets the frame
    virtual void vfunc_15();
    virtual void vfunc_16(float start, float end);   // +0x40
    virtual void vfunc_17();
    virtual void vfunc_18(unsigned int cycle);   // +0x48
    virtual void vfunc_19();
    virtual void vfunc_20(unsigned int frames);  // +0x50
    virtual int vfunc_21();                      // +0x54
    virtual float vfunc_22();                    // +0x58
    virtual void vfunc_23();
    virtual bool vfunc_24();                     // +0x60
    virtual void vfunc_25();                     // +0x64: resets
    bool m_Field0C;       // +0x0C
    bool m_Field0D;       // +0x0D
};

class AnimationFrameController : public FrameController
{
public:
    AnimationFrameController() : m_Field10(1.0f) {}
    virtual float vfunc_22();   // 0x273210
    float m_Field10;      // +0x10
};

class SimpleFrameController : public AnimationFrameController
{
public:
    SimpleFrameController();
    virtual bool vfunc_24();    // 0x273540
    int m_Mode;           // +0x14
    int m_Field18;        // +0x18
    float m_Frame;        // +0x1C
    float m_Start;        // +0x20
    float m_End;          // +0x24
    float m_Field28;      // +0x28
    bool m_Field2C;       // +0x2C
    int m_Field30;        // +0x30
};

// What a particle controller drives (no type information here).
class Class_006A12C0
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18();
    virtual unsigned int vfunc_19();   // +0x4C: how many are still alive
    virtual void vfunc_20();
    virtual void vfunc_21();           // +0x54: resets
};

class ParticleController : public SimpleFrameController
{
public:
    ParticleController();
    virtual float vfunc_22();
    virtual bool vfunc_24();
    virtual void vfunc_25();
    unsigned int Count() const { return m_SystemsEnd - m_Systems; }

    bool m_Field34;              // +0x34
    float m_Field38;             // +0x38
    float m_Field3C;             // +0x3C
    int m_Field40;               // +0x40
    Class_006A12C0** m_Systems;      // +0x44
    Class_006A12C0** m_SystemsEnd;   // +0x48
};

bool ParticleController::vfunc_24()
{
    if (SimpleFrameController::vfunc_24() == 1)
    {
        for (unsigned int i = 0; i < Count(); i++)
        {
            if (m_Systems[i]->vfunc_19() > 0)
                return false;
        }
        return true;
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_05 (0x006A1520, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A1520.cpp --va 0x006A1520 --bin pc --match 'vfunc_05@ParticleController@pure3d@@|vfunc_05@ParticleController@pure3d@'
// bin: pc
// va: 0x006A1520
// unit: byte twin of xb 0x00292030 (pure3d::ParticleController::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ParticleController::vfunc_05 (Proto 0x0024E9A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleController::vfunc_05 (Proto 0x00292030, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_006A13C0(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ParticleController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ParticleController::vfunc_05()
{
    int t1;

    t1 = sub_006E97D0(80);
    if (t1) {
        return ((Object*)t1)->sub_006A13C0((int)this);
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_03 (0x006A1540, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleController::vfunc_03 (0x006A1540, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006A14C0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ParticleController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ParticleController* vfunc_03(int a1);
};

ParticleController* ParticleController::vfunc_03(int a1)
{
    sub_006A14C0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleController::vfunc_07 (0x006A1680, 42 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CameraAnimationController::vfunc_07 (Proto 0x00248B20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleController::vfunc_07 (Proto 0x006A1680, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B9190[];
extern "C" char DAT_007BF9A8[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class ParticleController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    void sub_006A1560(int);
};

void ParticleController::vfunc_07(int a1)
{
    sub_006A1560(sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007BF9A8, 0));
}

}

