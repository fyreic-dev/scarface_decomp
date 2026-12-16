// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericScroller.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericScroller::vfunc_00 (0x005C55B0, 71 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C55B0
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// GenericScroller::vfunc_00 (PC 0x005C55B0, 71 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007352C0[];
extern "C" char DAT_0073BB10[];
extern "C" char DAT_00753B60[];
extern "C" char DAT_00753B80[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_00491A70(int, int, int, int);

class GenericScroller
{
public:
    virtual GenericScroller* vfunc_00(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x2C];
    bool m_Field3C; // +0x3C
    bool m_Field3D; // +0x3D
};

GenericScroller* GenericScroller::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00753B60;
    sub_00491A70((int)DAT_00753B80, (int)DAT_007352C0, (int)DAT_0073BB10, (int)DAT_007352C0);
    m_Field0C = 0;
    m_Field3C = true;
    m_Field3D = false;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericScroller::vfunc_01 (0x005C5600, 1872 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates input timers and dispatches five actions through callbacks and object methods, supporting held inputs and analog repeat speed.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C5600.cpp --va 0x005C5600 --bin pc --match sub_005C5600@Class_005C5600
// bin: pc
// what: Updates input timers and dispatches five actions through callbacks and object methods, supporting held inputs and analog repeat speed.
// va: 0x005C5600
// tool: floor-recovery
// how: read

unsigned int __cdecl sub_006DC190(const char* text, unsigned int start);

extern "C" const float DAT_007D59F4;
extern "C" const float DAT_007D59F0;
extern "C" const float DAT_007495EC;
extern "C" const float DAT_00765278;

extern "C" char DAT_00753C8C[];
extern "C" char DAT_00753C7C[];
extern "C" char DAT_00753C6C[];
extern "C" char DAT_00753C5C[];
extern "C" char DAT_00753C50[];
extern "C" char DAT_00753C44[];
extern "C" char DAT_00753C30[];

extern "C" float DAT_008288B8;

class Class_0042C740 {
public:
    int sub_0042C740(unsigned int hash);
    float sub_0042C690(unsigned int hash);
};

class VObj {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
};

struct Ctx {
    char pad00[0x18];
    float dt;
};

static inline float FloatAbs(float v) {
    *(unsigned int*)&v &= 0x7FFFFFFF;
    return v;
}

class Class_005C5600 {
public:
    void sub_005C5600(const Ctx* ctx, bool flag);

    int m_Field00;
    float m_Timer;              // +0x04
    float m_Duration;           // +0x08
    Class_0042C740* m_ActionMap;// +0x0C
    void (*m_Callbacks[5])(void*); // +0x10..+0x20
    float m_T0;                 // +0x24
    float m_T1;                 // +0x28
    float m_T2;                 // +0x2C
    float m_T3;                 // +0x30
    float m_T4;                 // +0x34
    void* m_UserData;           // +0x38
    bool m_Flag3C;              // +0x3C
    char m_Pad3D;               // +0x3D
    bool m_Flag3E;              // +0x3E
    char m_Pad3F;               // +0x3F
    float m_Threshold;          // +0x40
    int m_State;                // +0x44
    VObj* m_Object;             // +0x48
};

void Class_005C5600::sub_005C5600(const Ctx* ctx, bool flag) {
    m_Timer += ctx->dt;
    if (m_State != -1) {
        if (m_Timer >= DAT_007D59F4 - (DAT_007D59F4 - DAT_007D59F0) * m_Duration) {
            if (m_Callbacks[m_State]) {
                m_Callbacks[m_State](m_UserData);
            }
            if (m_Object) {
                switch (m_State) {
                case 0: m_Object->V0(); break;
                case 1: m_Object->V1(); break;
                case 2: m_Object->V2(); break;
                case 3: m_Object->V3(); break;
                case 4: m_Object->V4(); break;
                }
            }
            m_State = -1;
            m_Timer = 0.0f;
            return;
        }
    }

    if (!m_ActionMap) {
        return;
    }

    static unsigned int h0 = sub_006DC190(DAT_00753C8C, 0);
    static unsigned int h1 = sub_006DC190(DAT_00753C7C, 0);
    static unsigned int h2 = sub_006DC190(DAT_00753C6C, 0);
    static unsigned int h3 = sub_006DC190(DAT_00753C5C, 0);
    static unsigned int h4 = sub_006DC190(DAT_00753C50, 0);
    static unsigned int h5 = sub_006DC190(DAT_00753C44, 0);
    static unsigned int h6 = sub_006DC190(DAT_00753C30, 0);

    int v0 = m_ActionMap->sub_0042C740(h0);
    int v1 = m_ActionMap->sub_0042C740(h1);
    int v2 = m_ActionMap->sub_0042C740(h2);
    int v3 = m_ActionMap->sub_0042C740(h3);
    int v4 = m_ActionMap->sub_0042C740(h6);
    float a4 = m_ActionMap->sub_0042C690(h4);
    float a5 = m_ActionMap->sub_0042C690(h5);

    if (v0 == 0 && v1 == 0 && v2 == 0 && v3 == 0 && v4 == 0 && m_State == -1) {
        m_T0 = 0.0f;
        m_T1 = 0.0f;
        m_T2 = 0.0f;
        m_T3 = 0.0f;
        m_T4 = 0.0f;
        DAT_008288B8 = 0.0f;
        if (flag || !m_Flag3C || (FloatAbs(a4) < DAT_007495EC && FloatAbs(a5) < DAT_007495EC)) {
            return;
        }
    }

    if (m_Timer >= m_Threshold && m_State == -1) {
        if (m_Object) {
            if (v0 == 2 || v0 == 3) {
                if (m_T0 < DAT_00765278) {
                    if (m_T0 <= 0.0f) {
                        m_Object->V0();
                    }
                } else {
                    m_State = 0;
                }
                m_T0 = *(const volatile float*)&m_T0 + ctx->dt;
            } else if (v1 == 2 || v1 == 3) {
                if (m_T1 < DAT_00765278) {
                    if (m_T1 <= 0.0f) {
                        m_Object->V1();
                    }
                } else {
                    m_State = 1;
                }
                m_T1 += ctx->dt;
            } else if (v2 == 2 || v2 == 3) {
                if (m_T2 < DAT_00765278) {
                    if (m_T2 <= 0.0f) {
                        m_Object->V2();
                    }
                } else {
                    m_State = 2;
                }
                m_T2 = *(const volatile float*)&m_T2 + ctx->dt;
            } else if (v3 == 2 || v3 == 3) {
                if (m_T3 < DAT_00765278) {
                    if (m_T3 <= 0.0f) {
                        m_Object->V3();
                    }
                } else {
                    m_State = 3;
                }
                m_T3 += ctx->dt;
            } else if (v4 == 2 || v4 == 3) {
                if (m_Flag3E && m_T4 < DAT_00765278) {
                    if (m_T4 <= 0.0f) {
                        m_Object->V4();
                    }
                } else if (m_Flag3E) {
                    m_State = 4;
                } else if (m_T4 == 0.0f) {
                    m_Object->V4();
                }
                m_T4 = *(const volatile float*)&m_T4 + ctx->dt;
            }

            DAT_008288B8 += 0.1f;
            if (!(DAT_008288B8 < 1.0f)) {
                DAT_008288B8 = 1.0f;
            }
            m_Duration = DAT_008288B8;
        }

        if (m_Flag3C && !flag) {
            float maxVal = (FloatAbs(a5) >= FloatAbs(a4)) ? a5 : a4;
            if (m_State == -1) {
                if (FloatAbs(maxVal) > DAT_007495EC && FloatAbs(maxVal) <= 1.0f) {
                    if (maxVal == a4) {
                        m_State = (maxVal > 0.0f) ? 3 : 2;
                    } else if (maxVal == a5) {
                        m_State = (maxVal > 0.0f) ? 0 : 1;
                    }
                }
            }
            if (FloatAbs(maxVal) > DAT_007495EC) {
                m_Duration = FloatAbs(maxVal);
            }
        }
    }
}

