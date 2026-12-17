// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/SimpleFrameController.cpp (15 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 15 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_27 (0x0050C1F0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SimpleFrameController::vfunc_27 (0x00061970), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SimpleFrameController::vfunc_27 (0x0050C1F0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SimpleFrameController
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
    virtual int vfunc_27();
    char m_pad04[0x2C];
    int m_Field30; // +0x30
};

int SimpleFrameController::vfunc_27()
{
    return m_Field30;
}

}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_08 (0x00669F70, 91 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When active and an owner is set, asks the owner to compute a new value and notifies when the mode requires it.
// ============================================================================
// bin: pc
// va: 0x00669F70
// what: When active and an owner is set, asks the owner to compute a new value and notifies when the mode requires it.
// tool: claude-haiku
class Owner {
public:
    float sub_0066EF40(int* a, int* b, int c, float d, int e, int f, bool g, int h);
};

class Self {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();

    char m_pad04[0x0C - 4];
    unsigned char m_0C;
    unsigned char m_0D;
    char m_pad0E[0x10 - 0x0E];
    float m_10;
    int m_14;
    int m_18;
    int m_1C;
    int m_20;
    int m_24;
    float m_28;
    int m_2C;
    Owner* m_30;

    void sub_00669F70(float a, bool b);
};

void Self::sub_00669F70(float a, bool b) {
    if (m_30 != 0) {
        if (m_0D != 0) {
            m_28 = m_30->sub_0066EF40((int*)&m_1C, (int*)&m_2C, *(int*)&m_28, a * m_10, m_20, m_24, m_18 == 0, m_14);
            if (m_0C == 1 || b == true) {
                this->v09();
            }
        }
    }
}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_12 (0x00669FD0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SimpleFrameController::vfunc_12 (0x00273400), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00669FD0
// what: Returns the number at +0x10 of the object pointed to at +0x30, or the constant at 0x00737760 when there is none.
// tool: Claude Opus 5.5 (generated from the shape 'float through a pointer or a default', checked on decomp.me preset 266 by example)
extern "C" const float DAT_00737760;

struct Obj_00669FD0
{
    char m_pad00[0x10];
    float m_Field10; // +0x10
};

class Class_00669FD0
{
public:
    float sub_00669FD0();
    char m_pad00[0x30];
    Obj_00669FD0* m_Field30; // +0x30
};

float Class_00669FD0::sub_00669FD0()
{
    if (m_Field30)
        return m_Field30->m_Field10;
    return DAT_00737760;
}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_13 (0x00669FF0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SimpleFrameController::vfunc_13 (0x00273420), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00669FF0
// what: Returns the number at +0xC of the object pointed to at +0x30, or the constant at 0x0072F994 when there is none.
// tool: Claude Opus 5.5 (generated from the shape 'float through a pointer or a default', checked on decomp.me preset 266 by example)
extern "C" const float DAT_0072F994;

struct Obj_00669FF0
{
    char m_pad00[0xC];
    float m_FieldC; // +0xC
};

class Class_00669FF0
{
public:
    float sub_00669FF0();
    char m_pad00[0x30];
    Obj_00669FF0* m_Field30; // +0x30
};

float Class_00669FF0::sub_00669FF0()
{
    if (m_Field30)
        return m_Field30->m_FieldC;
    return DAT_0072F994;
}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_17 (0x0066A010, 21 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0066A010
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066A010.cpp --va 0x0066A010 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_17@SimpleFrameController@pure3d@@|vfunc_17@SimpleFrameController@pure3d@' --size 21

// Same machine code as pure3d::SimpleFrameController::vfunc_17 (Proto 0x002251C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SimpleFrameController::vfunc_17 (Proto 0x0066A010, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SimpleFrameController {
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
    virtual int vfunc_17(int a1, int a2);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    int m_Field24; // +0x24
};

int SimpleFrameController::vfunc_17(int a1, int a2) {
    int value;

    *(int *)a1 = m_Field20;
    value = m_Field24;
    *(int *)a2 = m_Field24;
    return value;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_18 (0x0066A030, 85 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the frame controller's play mode and, when it changes, refreshes its frame and whether it is playing.
// ============================================================================
// bin: pc
// va: 0x0066A030
// what: Sets the frame controller's play mode and, when it changes, refreshes its frame and whether it is playing.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066A030.cpp --va 0x0066A030 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_18@SimpleFrameController@pure3d@@|vfunc_18@SimpleFrameController@pure3d@' --size 85

// origin-what: Sets the frame controller's play mode and, when it changes, refreshes its frame and whether it is playing.
// origin-how: twin
// unit: same source as proto 0x002251E0 (pure3d::SimpleFrameController::vfunc_18): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the proto match), carried over by port_twins.py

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
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual double Unk_16();
};

struct Unk_0066A030 {
    char pad_00[0x14];   /* off 0x0 */
    int unk14;           /* off 0x14 */
    int unk18;           /* off 0x18 */
    float unk1C;         /* off 0x1C */
    char pad_20[0xC];    /* off 0x20 */
    unsigned char unk2C; /* off 0x2C */
};

extern "C" unsigned char DAT_00768D7C[];

extern "C" int __fastcall sub_0066A030(char *arg0, int arg1, int arg2) {
    Unk_0066A030 *self = (Unk_0066A030 *)arg0;
    int result;
    double f;
    int value3;
    int result2;
    result = arg2;
    if (result != self->unk14) {
        self->unk14 = result;
        f = ((VObject *)self)->Unk_16();
        self->unk1C = (float)f;
        value3 = self->unk14;
        if (value3 == 0) {
            if (!(f != *(float *)DAT_00768D7C)) {
                self->unk18 = value3;
            }
        }
        if (value3 != 3) {
            if (value3 != 5) {
                result2 = 1;
                self->unk2C = (unsigned char)result2;
                return result2;
            }
        }
        result = 0;
        self->unk2C = (unsigned char)result;
    }
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_20 (0x0066A090, 85 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the frame controller's second mode value and, when it changes, refreshes its frame and whether it is playing.
// ============================================================================
// bin: pc
// va: 0x0066A090
// what: Sets the frame controller's second mode value and, when it changes, refreshes its frame and whether it is playing.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066A090.cpp --va 0x0066A090 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@SimpleFrameController@pure3d@@|vfunc_20@SimpleFrameController@pure3d@' --size 85

// origin-what: Sets the frame controller's second mode value and, when it changes, refreshes its frame and whether it is playing.
// origin-how: twin
// unit: same source as proto 0x00225240 (pure3d::SimpleFrameController::vfunc_20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the proto match), carried over by port_twins.py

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
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual double Unk_16();
};

struct Unk_0066A090 {
    char pad_00[0x14];   /* off 0x0 */
    int unk14;           /* off 0x14 */
    int unk18;           /* off 0x18 */
    float unk1C;         /* off 0x1C */
    char pad_20[0xC];    /* off 0x20 */
    unsigned char unk2C; /* off 0x2C */
};

extern "C" unsigned char DAT_00768D7C[];

extern "C" int __fastcall sub_0066A090(char *arg0, int arg1, int arg2) {
    Unk_0066A090 *self = (Unk_0066A090 *)arg0;
    int result;
    double f;
    int value3;
    int result2;
    result = arg2;
    if (self->unk18 != result) {
        self->unk18 = result;
        f = ((VObject *)self)->Unk_16();
        self->unk1C = (float)f;
        value3 = self->unk14;
        if (value3 == 0) {
            if (!(f != *(float *)DAT_00768D7C)) {
                self->unk18 = value3;
            }
        }
        if (value3 != 3) {
            if (value3 != 5) {
                result2 = 1;
                self->unk2C = (unsigned char)result2;
                return result2;
            }
        }
        result = 0;
        self->unk2C = (unsigned char)result;
    }
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_21 (0x0066A0F0, 28 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0066A0F0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066A0F0.cpp --va 0x0066A0F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_21@SimpleFrameController@pure3d@@|vfunc_21@SimpleFrameController@pure3d@' --size 28

// unit: same source as xb 0x00273520 (pure3d::SimpleFrameController::vfunc_21): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::SimpleFrameController::vfunc_21 (Proto 0x002252A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SimpleFrameController::vfunc_21 (Proto 0x00273520, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0066A0F0_2 {
    char pad_00[0x14]; /* off 0x0 */
    bool unk14;        /* off 0x14 */
};

struct Unk_0066A0F0 {
    char pad_00[0x14];     /* off 0x0 */
    int unk14;             /* off 0x14 */
    int unk18;             /* off 0x18 */
    char pad_1C[0x14];     /* off 0x1C */
    Unk_0066A0F0_2 *unk30; /* off 0x30 */
};

namespace pure3d {

class SimpleFrameController {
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
    virtual int vfunc_21();
};

int SimpleFrameController::vfunc_21() {
    Unk_0066A0F0 *self = (Unk_0066A0F0 *)this;
    if (!self->unk14 && self->unk30) {
        return !self->unk30->unk14;
    }
    return self->unk18;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_24 (0x0066A110, 25 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SimpleFrameController::vfunc_24 (Proto 0x002252C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SimpleFrameController::vfunc_24 (Proto 0x0066A110, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00768D80;

namespace pure3d {

class SimpleFrameController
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
    virtual int vfunc_24();
    char m_pad04[0x18];
    float m_Field1C; // +0x1C
};

int SimpleFrameController::vfunc_24()
{
    if (m_Field1C <= DAT_00768D80) {
        return 1;
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_26 (0x0066A7F0, 104 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Gives a simple frame controller a new animation: keeps it, sets its range to its frames and goes to the given frame.
// ============================================================================
// bin: pc
// va: 0x0066A7F0
// what: Gives a simple frame controller a new animation: keeps it, sets its range to its frames and goes to the given frame.
// tool: GPT-6.3 Astra

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    char m_pad04[8];
    float m_Field0C; // +0x0C
};

template <class T> inline void Assign(T*& slot, T* value)
{
    if (value)
        value->vfunc_00();
    if (slot)
        slot->vfunc_01();
    slot = value;
}

extern "C" float DAT_0072F994;
extern "C" float DAT_00763FFC;

namespace pure3d {

class SimpleFrameController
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
    virtual void vfunc_14(float);
    virtual void vfunc_15();
    virtual void vfunc_16(float, float);
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26(Object* a1, float a2, int a3);
    char m_pad04[0x2C];
    Object* m_Field30; // +0x30
};

void SimpleFrameController::vfunc_26(Object* a1, float a2, int a3)
{
    Assign(m_Field30, a1);
    float v = m_Field30->m_Field0C - 1.0f;
    float r;
    if (v < DAT_0072F994) {
        r = 0.0f;
    } else {
        r = v;
    }
    vfunc_16(0.0f, r);
    vfunc_14(a2);
}

}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_14 (0x0066A860, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clamps the input to a stored range, refreshes a cached value from a virtual getter, and sets a flag unless mode is 3 or 5.
// ============================================================================
// bin: pc
// va: 0x0066A860
// what: Clamps the input to a stored range, refreshes a cached value from a virtual getter, and sets a flag unless mode is 3 or 5.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
class Class_0066A860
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
    virtual float vfunc_22();
    void sub_0066A860(float a1);
    char m_pad04[0x10];
    int m_Field14; // +0x14
    char m_pad18[0x4];
    float m_Field1C; // +0x1C
    float m_Field20; // +0x20
    float m_Field24; // +0x24
    float m_Field28; // +0x28
    unsigned char m_Field2C; // +0x2C
};

void Class_0066A860::sub_0066A860(float a1)
{
    float v;
    if (a1 >= m_Field20 && a1 <= m_Field24) {
        v = a1;
    } else if (a1 > m_Field24) {
        v = m_Field24;
    } else {
        v = m_Field20;
    }
    m_Field28 = v;
    m_Field1C = vfunc_22();
    m_Field2C = (m_Field14 == 3 || m_Field14 == 5) ? 0 : 1;
}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_16 (0x0066A8C0, 148 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Changes the stored range, clamps the current value into it, refreshes a derived value, and sets direction from the playback mode.
// ============================================================================
// bin: pc
// va: 0x0066A8C0
// what: Changes the stored range, clamps the current value into it, refreshes a derived value, and sets direction from the playback mode.
// tool: gpt-6.1-sol
// how: read

__forceinline float clamp(float v,float lo,float hi){if(v>=lo&&v<=hi)return v;return v>hi?hi:lo;}
struct Unk_0066A8C0 {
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
    char pad_04[0x10];             /* off 0x4 */
    int unk14;                     /* off 0x14 */
    char pad_18[4];                /* off 0x18 */
    float unk1C;                   /* off 0x1C */
    union {
        volatile float unk20;      /* off 0x20 */
        volatile int field_20;     /* off 0x20 */
    };
    union {
        volatile float unk24;      /* off 0x24 */
        volatile int field_24;     /* off 0x24 */
    };
    volatile float unk28;          /* off 0x28 */
    unsigned char unk2C;           /* off 0x2C */
    void sub_0066A8C0(float arg0, float arg1);
};

void Unk_0066A8C0::sub_0066A8C0(float arg0, float arg1) {
    if (arg0 != unk20 || arg1 != unk24) {
        field_20 = *(int*)&arg0;
        field_24 = *(int*)&arg1;
        float result;
        if (unk28 >= unk20 && unk28 <= unk24) {
            result = unk28;
        } else if (unk28 > unk24) {
            result = unk24;
        } else {
            result = unk20;
        }
        unk28 = result;
        unk1C = vfunc_22();
        int d;
        if (unk14 == 3 || unk14 == 5) {
            d = 0;
        } else {
            d = 1;
        }
        unk2C = (unsigned char)d;
    }
}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_25 (0x0066A960, 73 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resets a simple frame controller: no mode, its range from 0 to its animation's last frame (at least 0), the frame at the largest float, looping, rate 1.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066A960.cpp --va 0x0066A960 --bin pc --match 'vfunc_25@SimpleFrameController'
// bin: pc
// va: 0x0066A960
// what: Resets a simple frame controller: no mode, its range from 0 to its animation's last frame (at least 0), the frame at the largest float, looping, rate 1.
// how: twin
// unit: byte twin of xb 0x00273D80 (xb_00273D80): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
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

class Animation
{
public:
    char m_pad00[0x0C];
    float m_NumFrames;           // +0x0C
};

class AnimationFrameController : public FrameController
{
public:
    AnimationFrameController() : m_Field10(1.0f) {}
    float m_Field10;      // +0x10
};

class SimpleFrameController : public AnimationFrameController
{
public:
    SimpleFrameController();
    virtual void vfunc_25();
    int m_Mode;           // +0x14
    int m_Field18;        // +0x18
    float m_Frame;        // +0x1C
    float m_Start;        // +0x20
    float m_End;          // +0x24
    float m_Field28;      // +0x28
    bool m_Field2C;       // +0x2C
    Animation* m_Animation;   // +0x30
};

void SimpleFrameController::vfunc_25()
{
    m_Mode = 0;
    m_Field18 = 0;
    m_Start = 0;
    float end = m_Animation ? m_Animation->m_NumFrames - 1.0f : 0.0f;
    m_End = end < 0.0f ? 0.0f : end;
    m_Field28 = 0;
    m_Frame = 3.402823466e+38f;
    m_Field2C = true;
    m_Field10 = 1.0f;
}

}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_03 (0x0066B430, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Destroys a frame controller: lets go of the object it holds, runs the base cleanup, and frees its memory when asked.
// ============================================================================
// bin: pc
// va: 0x0066B430
// what: Destroys a frame controller: lets go of the object it holds, runs the base cleanup, and frees its memory when asked.
// tool: Claude Opus 5.5

// pure3d::SimpleFrameController::vfunc_03 (PC 0x0066B430, 63 bytes)
// Scalar deleting destructor: releases the ref-counted object at +0x30, puts back the base
// class's vtable, runs the base destructor, and frees the memory when bit 0 of the flags is set.

// Interface of the object held at +0x30: slot 1 drops a reference (as in
// VertexAnimController::vfunc_03).
struct RefCounted
{
    virtual void AddRef();
    virtual void Release();
};

// Releases a ref-counted pointer and clears it.
template <class T>
inline void ReleaseAndClear(T*& ptr)
{
    if (ptr) {
        ptr->Release();
        ptr = 0;
    }
}

// Vtable of SimpleFrameController, then of its base class. Names kept (address-checked).
extern "C" char DAT_00768E74[];
extern "C" char DAT_00768D8C[];

// Frees the object's memory; called only when the delete flag is set. Name kept (address-checked).
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class SimpleFrameController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SimpleFrameController* vfunc_03(int flags);

    // Base-class teardown. Name kept (address-checked).
    void sub_0043D6E0();

    char m_pad04[0x2C];
    RefCounted* m_OwnedRef; // +0x30: Release()d and cleared when the controller is destroyed
};

SimpleFrameController* SimpleFrameController::vfunc_03(int flags)
{
    *(int*)this = (int)DAT_00768E74;   // this class's vtable
    ReleaseAndClear(m_OwnedRef);
    *(int*)this = (int)DAT_00768D8C;   // the base class's vtable, for its destructor
    sub_0043D6E0();
    if (flags & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::SimpleFrameController::vfunc_15 (0x00692850, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::MultiController::vfunc_13 (Proto 0x000D58F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SimpleFrameController::vfunc_15 (Proto 0x00692850, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SimpleFrameController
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
    char m_pad04[0x24];
    float m_Field28; // +0x28
};

float SimpleFrameController::vfunc_15()
{
    return m_Field28;
}

}

