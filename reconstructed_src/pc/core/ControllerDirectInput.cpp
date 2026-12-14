// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ControllerDirectInput.cpp (20 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 20 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_06 (0x006DCC90, 76 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a name string for the object's type code, with a default string for unlisted codes.
// ============================================================================
// bin: pc
// va: 0x006DCC90
// what: Returns a name string for the object's type code, with a default string for unlisted codes.
// how: read
// tool: gemini-4 (high effort)
extern "C" char DAT_007333CC[];
extern "C" char DAT_007333D8[];
extern "C" char DAT_00771628[];
extern "C" char DAT_00771620[];

class Class_006DCC90
{
public:
    const char* sub_006DCC90();
    char m_pad00[0x3C];
    int m_Field3C; // +0x3C
};

const char* Class_006DCC90::sub_006DCC90()
{
    switch (m_Field3C & 0xFF)
    {
    case 18:
        return DAT_007333CC;
    case 20:
    case 21:
    case 23:
    case 24:
        return DAT_007333D8;
    case 19:
        return DAT_00771628;
    default:
        return DAT_00771620;
    }
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_18 (0x006DCDD0, 97 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the controller's input buffer time to 1023 after releasing the device, when the feature flag is on.
// ============================================================================
// bin: pc
// va: 0x006DCDD0
// what: Sets the controller's input buffer time to 1023 after releasing the device, when the feature flag is on.
// how: read
// tool: gemini-4 (high effort)
// verify: python portal/verify.py x --match 'iSetBufferTime@ControllerDirectInput@core@' --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
struct DIPROPHEADER {
    unsigned long dwSize;
    unsigned long dwHeaderSize;
    unsigned long dwObj;
    unsigned long dwHow;
};

struct DIPROPDWORD {
    DIPROPHEADER diph;
    unsigned long dwData;
};

struct IDirectInputDevice8 {
    virtual long __stdcall v0();
    virtual long __stdcall v1();
    virtual long __stdcall v2();
    virtual long __stdcall v3();
    virtual long __stdcall v4();
    virtual long __stdcall v5();
    virtual long __stdcall SetProperty(const void* rguidProp, const DIPROPHEADER* pdiph);
    virtual long __stdcall v7();
    virtual long __stdcall Unacquire();
};

namespace core {

class ControllerDirectInput {
public:
    void iSetBufferTime(int a1, int a2);
    char m_pad00[0x260];
    IDirectInputDevice8* m_Field260; // +0x260
    int m_Field264;                  // +0x264
};

void ControllerDirectInput::iSetBufferTime(int a1, int a2)
{
    if (m_Field264) {
        IDirectInputDevice8* dev = m_Field260;
        if (dev) {
            dev->Unacquire();
            DIPROPDWORD dipdw;
            dipdw.diph.dwSize = sizeof(DIPROPDWORD);
            dipdw.diph.dwHeaderSize = sizeof(DIPROPHEADER);
            dipdw.diph.dwObj = 0;
            dipdw.diph.dwHow = 0;
            dipdw.dwData = 0x3ff;
            m_Field260->SetProperty((const void*)1, &dipdw.diph);
        }
    }
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_05 (0x006DDC80, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the address of the block at +0x144 inside the controller.
// ============================================================================
// bin: pc
// va: 0x006DDC80
// what: Returns the address of the block at +0x144 inside the controller.
// tool: Claude Opus 5.5 (transplanted from pc:0x006E4260, nearest by portal/tools/similar.py)
// core::ControllerDirectInput::vfunc_05
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


namespace core {
class ControllerDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void* vfunc_05();
    char m_pad04[0x140];
    int m_Field144; // +0x144
};

void* ControllerDirectInput::vfunc_05()
{
    return &m_Field144;
}
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_09 (0x006DDC90, 117 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Counts how many nodes in the linked list have a name matching the given string.
// ============================================================================
// bin: pc
// va: 0x006DDC90
// what: Counts how many nodes in the linked list have a name matching the given string.
// how: read
// tool: glm
extern "C" int __cdecl strcmp(const char*, const char*);

struct Node
{
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0;
    virtual void v3()=0; virtual void v4()=0;
    virtual const char* name()=0;
    char pad[0x170];
    Node* next;
};

class Obj
{
public:
    int sub_006DDC90(char* s);
    char pad[0x264];
    Node* head;
};

int Obj::sub_006DDC90(char* s)
{
    int count = 0;
    if (s) {
        for (Node* n = head; n; n = n->next) {
            if (strcmp(s, n->name()) == 0)
                count++;
        }
    }
    return count;
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_14 (0x006DDD10, 115 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDD10
// what: How many of the controller's output points are of the named type (all of them count as 0 without a name).
// tool: Claude Fable 5.2

// core::ControllerDirectInput::vfunc_14 (PC 0x006DDD10, 115 bytes)
#include <string.h>

// The DirectInput controller keeps two linked lists: its input points (buttons and axes) from +0x264,
// linked through +0x174, and its output points (rumble) from +0x270, linked through +0x19C.
namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10: the point's name
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x198];
    ControllerOutputPointDirectInput* m_Next;   // +0x19C
};

class ControllerDirectInput
{
public:
    ControllerInputPointDirectInput* vfunc_12(int index);
    ControllerOutputPointDirectInput* vfunc_17(int index);
    ControllerInputPointDirectInput* vfunc_11(const char* name);
    int vfunc_14(const char* type);
    int vfunc_10(const char* type, int a2);
    int vfunc_15(const char* type, int a2);
    char m_pad00[0x264];
    ControllerInputPointDirectInput* m_InputPoints;     // +0x264
    char m_pad268[0x8];
    ControllerOutputPointDirectInput* m_OutputPoints;   // +0x270
};

int ControllerDirectInput::vfunc_14(const char* type)
{
    int count = 0;
    if (type) {
        for (ControllerOutputPointDirectInput* point = m_OutputPoints; point; point = point->m_Next) {
            if (strcmp(point->vfunc_05(), type) == 0) {
                count++;
            }
        }
    }
    return count;
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_11 (0x006DDD90, 67 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDD90
// what: The controller's input point with the given name (letter case aside); 0 when it has none by that name.
// tool: Claude Fable 5.2

// core::ControllerDirectInput::vfunc_11 (PC 0x006DDD90, 67 bytes)
extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char* a, const char* b);

// The DirectInput controller keeps two linked lists: its input points (buttons and axes) from +0x264,
// linked through +0x174, and its output points (rumble) from +0x270, linked through +0x19C.
namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10: the point's name
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x198];
    ControllerOutputPointDirectInput* m_Next;   // +0x19C
};

class ControllerDirectInput
{
public:
    ControllerInputPointDirectInput* vfunc_12(int index);
    ControllerOutputPointDirectInput* vfunc_17(int index);
    ControllerInputPointDirectInput* vfunc_11(const char* name);
    int vfunc_14(const char* type);
    int vfunc_10(const char* type, int a2);
    int vfunc_15(const char* type, int a2);
    char m_pad00[0x264];
    ControllerInputPointDirectInput* m_InputPoints;     // +0x264
    char m_pad268[0x8];
    ControllerOutputPointDirectInput* m_OutputPoints;   // +0x270
};

ControllerInputPointDirectInput* ControllerDirectInput::vfunc_11(const char* name)
{
    for (ControllerInputPointDirectInput* point = m_InputPoints; point; point = point->m_Next) {
        const char* own = point->vfunc_04();
        if (_strcmpi(own, name) == 0) {
            return point;
        }
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_16 (0x006DDDE0, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDDE0
// what: The controller's output point with exactly the given name; 0 when it has none by that name.
// tool: Claude Fable 5.2

// core::ControllerDirectInput::vfunc_16 (PC 0x006DDDE0, 103 bytes)
#include <string.h>

// The DirectInput controller keeps two linked lists: its input points (buttons and axes) from +0x264,
// linked through +0x174, and its output points (rumble) from +0x270, linked through +0x19C.
namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10: the point's name
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x198];
    ControllerOutputPointDirectInput* m_Next;   // +0x19C
};

class ControllerDirectInput
{
public:
    ControllerInputPointDirectInput* vfunc_12(int index);
    ControllerOutputPointDirectInput* vfunc_17(int index);
    ControllerInputPointDirectInput* vfunc_11(const char* name);
    int vfunc_14(const char* type);
    ControllerOutputPointDirectInput* vfunc_16(const char* name);
    char m_pad00[0x264];
    ControllerInputPointDirectInput* m_InputPoints;     // +0x264
    char m_pad268[0x8];
    ControllerOutputPointDirectInput* m_OutputPoints;   // +0x270
};

ControllerOutputPointDirectInput* ControllerDirectInput::vfunc_16(const char* name)
{
    for (ControllerOutputPointDirectInput* point = m_OutputPoints; point; point = point->m_Next) {
        if (strcmp(name, point->vfunc_04()) == 0) {
            return point;
        }
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_10 (0x006DDE50, 115 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDE50
// what: The controller's n-th input point of the named type (counting only points of that type); 0 without a
// what: name or when there are not that many.
// tool: Claude Fable 5.2

// core::ControllerDirectInput::vfunc_10 (PC 0x006DDE50, 115 bytes)
#include <string.h>

// The DirectInput controller keeps two linked lists: its input points (buttons and axes) from +0x264,
// linked through +0x174, and its output points (rumble) from +0x270, linked through +0x19C.
namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10: the point's name
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x198];
    ControllerOutputPointDirectInput* m_Next;   // +0x19C
};

class ControllerDirectInput
{
public:
    ControllerInputPointDirectInput* vfunc_12(int index);
    ControllerOutputPointDirectInput* vfunc_17(int index);
    ControllerInputPointDirectInput* vfunc_11(const char* name);
    int vfunc_14(const char* type);
    ControllerInputPointDirectInput* vfunc_10(const char* type, int index);
    ControllerOutputPointDirectInput* vfunc_15(const char* type, int index);
    char m_pad00[0x264];
    ControllerInputPointDirectInput* m_InputPoints;     // +0x264
    char m_pad268[0x8];
    ControllerOutputPointDirectInput* m_OutputPoints;   // +0x270
};

ControllerInputPointDirectInput* ControllerDirectInput::vfunc_10(const char* type, int index)
{
    if (type) {
        int found = 0;
        for (ControllerInputPointDirectInput* point = m_InputPoints; point; point = point->m_Next) {
            if (strcmp(point->vfunc_05(), type) == 0) {
                if (found == index) {
                    return point;
                }
                found++;
            }
        }
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_15 (0x006DDED0, 115 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDED0
// what: The controller's n-th output point of the named type (counting only points of that type); 0 without a
// what: name or when there are not that many.
// tool: Claude Fable 5.2

// core::ControllerDirectInput::vfunc_15 (PC 0x006DDED0, 115 bytes)
#include <string.h>

// The DirectInput controller keeps two linked lists: its input points (buttons and axes) from +0x264,
// linked through +0x174, and its output points (rumble) from +0x270, linked through +0x19C.
namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10: the point's name
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x198];
    ControllerOutputPointDirectInput* m_Next;   // +0x19C
};

class ControllerDirectInput
{
public:
    ControllerInputPointDirectInput* vfunc_12(int index);
    ControllerOutputPointDirectInput* vfunc_17(int index);
    ControllerInputPointDirectInput* vfunc_11(const char* name);
    int vfunc_14(const char* type);
    ControllerInputPointDirectInput* vfunc_10(const char* type, int index);
    ControllerOutputPointDirectInput* vfunc_15(const char* type, int index);
    char m_pad00[0x264];
    ControllerInputPointDirectInput* m_InputPoints;     // +0x264
    char m_pad268[0x8];
    ControllerOutputPointDirectInput* m_OutputPoints;   // +0x270
};

ControllerOutputPointDirectInput* ControllerDirectInput::vfunc_15(const char* type, int index)
{
    if (type) {
        int found = 0;
        for (ControllerOutputPointDirectInput* point = m_OutputPoints; point; point = point->m_Next) {
            if (strcmp(point->vfunc_05(), type) == 0) {
                if (found == index) {
                    return point;
                }
                found++;
            }
        }
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_08 (0x006DDF50, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the number stored at +0x26C in the controller.
// ============================================================================
// bin: pc
// va: 0x006DDF50
// what: Returns the number stored at +0x26C in the controller.
// tool: Claude Opus 5.5 (transplanted from pc:0x006E1CF0, nearest by portal/tools/similar.py)
// core::ControllerDirectInput::vfunc_08
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


namespace core {
class ControllerDirectInput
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
    virtual int vfunc_08();
    char m_pad04[0x268];
    int m_Field26C; // +0x26C
};

int ControllerDirectInput::vfunc_08()
{
    return m_Field26C;
}
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_12 (0x006DDF60, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDF60
// what: The controller's input point (button or axis) with the given number, counting along its list; 0 when
// what: there are not that many.
// tool: Claude Fable 5.2

// core::ControllerDirectInput::vfunc_12 (PC 0x006DDF60, 38 bytes)
// The DirectInput controller keeps two linked lists: its input points (buttons and axes) from +0x264,
// linked through +0x174, and its output points (rumble) from +0x270, linked through +0x19C.
namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10: the point's name
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x198];
    ControllerOutputPointDirectInput* m_Next;   // +0x19C
};

class ControllerDirectInput
{
public:
    ControllerInputPointDirectInput* vfunc_12(int index);
    ControllerOutputPointDirectInput* vfunc_17(int index);
    ControllerInputPointDirectInput* vfunc_11(const char* name);
    int vfunc_14(const char* type);
    int vfunc_10(const char* type, int a2);
    int vfunc_15(const char* type, int a2);
    char m_pad00[0x264];
    ControllerInputPointDirectInput* m_InputPoints;     // +0x264
    char m_pad268[0x8];
    ControllerOutputPointDirectInput* m_OutputPoints;   // +0x270
};

ControllerInputPointDirectInput* ControllerDirectInput::vfunc_12(int index)
{
    int i = 0;
    for (ControllerInputPointDirectInput* point = m_InputPoints; point; point = point->m_Next) {
        if (i == index) {
            return point;
        }
        i++;
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_13 (0x006DDF90, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the number stored at +0x278 in the controller.
// ============================================================================
// bin: pc
// va: 0x006DDF90
// what: Returns the number stored at +0x278 in the controller.
// tool: Claude Opus 5.5 (transplanted from pc:0x006E1CF0, nearest by portal/tools/similar.py)
// core::ControllerDirectInput::vfunc_13
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


namespace core {
class ControllerDirectInput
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
    virtual int vfunc_13();
    char m_pad04[0x274];
    int m_Field278; // +0x278
};

int ControllerDirectInput::vfunc_13()
{
    return m_Field278;
}
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_17 (0x006DDFA0, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDFA0
// what: The controller's output point (rumble motor) with the given number, counting along its list; 0 when
// what: there are not that many.
// tool: Claude Fable 5.2

// core::ControllerDirectInput::vfunc_17 (PC 0x006DDFA0, 38 bytes)
// The DirectInput controller keeps two linked lists: its input points (buttons and axes) from +0x264,
// linked through +0x174, and its output points (rumble) from +0x270, linked through +0x19C.
namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10: the point's name
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual const char* vfunc_04();   // +0x10
    virtual const char* vfunc_05();   // +0x14: its type name
    char m_pad04[0x198];
    ControllerOutputPointDirectInput* m_Next;   // +0x19C
};

class ControllerDirectInput
{
public:
    ControllerInputPointDirectInput* vfunc_12(int index);
    ControllerOutputPointDirectInput* vfunc_17(int index);
    ControllerInputPointDirectInput* vfunc_11(const char* name);
    int vfunc_14(const char* type);
    int vfunc_10(const char* type, int a2);
    int vfunc_15(const char* type, int a2);
    char m_pad00[0x264];
    ControllerInputPointDirectInput* m_InputPoints;     // +0x264
    char m_pad268[0x8];
    ControllerOutputPointDirectInput* m_OutputPoints;   // +0x270
};

ControllerOutputPointDirectInput* ControllerDirectInput::vfunc_17(int index)
{
    int i = 0;
    for (ControllerOutputPointDirectInput* point = m_OutputPoints; point; point = point->m_Next) {
        if (i == index) {
            return point;
        }
        i++;
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_00 (0x006DDFD0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerDirectInput::vfunc_00 (0x006DDFD0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006DE1D0. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006DE1D0(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006DE1D0(); };

class ControllerDirectInput : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    ControllerDirectInput();
    virtual void sub_006DE1D0();          // the real function; the thunk jumps here
};

ControllerDirectInput::ControllerDirectInput() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_04 (0x006DDFE0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: DirectInput controller: asks its device (slot 5 of the COM interface at +0x25C) about the buffer at +0x1C; connected when it returns 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006DDFE0.cpp --va 0x006DDFE0 --bin pc
// bin: pc
// va: 0x006DDFE0
// what: DirectInput controller: asks its device (slot 5 of the COM interface at +0x25C) about the buffer at +0x1C; connected when it returns 0.
// unit: the 2003 engine's radcore library; /G7 (the /G6 row gives other bytes)
// how: written from the PC disassembly; name and declaration from the 2003 Hit & Run reference pack (hnr-src-2003), checked here by the compiler
// tool: claude-opus-5-5

// hnr-src-2003: the 2003 engine declares this function as `virtual bool __thiscall radControllerDirectInput::IsConnected(void)`.

namespace core {
struct Class_006DDFE0_Device
{
    virtual long __stdcall vfunc_00() = 0;
    virtual long __stdcall vfunc_01() = 0;
    virtual long __stdcall vfunc_02() = 0;
    virtual long __stdcall vfunc_03() = 0;
    virtual long __stdcall vfunc_04() = 0;
    virtual long __stdcall vfunc_05(void* state) = 0;
};

class ControllerDirectInput
{
public:
    virtual bool IsConnected();
    char m_pad04[0x18];
    char m_Field1C[0x240];          // +0x1C
    Class_006DDFE0_Device* m_Device; // +0x25C
};

bool ControllerDirectInput::IsConnected()
{
    if (m_Device->vfunc_05(m_Field1C) == 0)
    {
        return true;
    }
    return false;
}
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_07 (0x006DE000, 21 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DE000
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DE000.cpp --va 0x006DE000 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@ControllerDirectInput@core@@|vfunc_07@ControllerDirectInput@core@' --size 21

// origin-what:
// origin-tool: the portal's starter code (no AI)

// core::ControllerDirectInput::vfunc_07 (PC 0x006DE000, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
};

extern "C" char DAT_00771830[];

namespace core {

class ControllerDirectInput {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    char m_pad04[0x278];
    int m_Field27C; // +0x27C
};

int ControllerDirectInput::vfunc_07() {
    int value;

    value = m_Field27C;
    if (m_Field27C) {
        return ((Object *)value)->vfunc_08();
    }
    return (int)DAT_00771830;
}

} // namespace core

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_21 (0x006DE020, 74 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DE020
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DE020.cpp --va 0x006DE020 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_21@ControllerDirectInput@core@@|vfunc_21@ControllerDirectInput@core@' --size 74

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_006DE020 (PC 0x006DE020, 74 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_006DE020 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int __stdcall vfunc_07();
    virtual void vfunc_08();
    virtual int vfunc_09();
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
    virtual int __stdcall vfunc_25();
};

struct Unk_006DE020_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int __stdcall vfunc_07();
    virtual void vfunc_08();
    virtual int vfunc_09();
    char pad_04[0x198];   /* off 0x4 */
    Unk_006DE020_2 *next; /* off 0x19C */
};

class Class_006DE020 {
  public:
    int sub_006DE020();
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    char pad_04[0x25C];     /* off 0x4 */
    Unk_006DE020 *unk260;   /* off 0x260 */
    char pad_264[0xC];      /* off 0x264 */
    Unk_006DE020_2 *unk270; /* off 0x270 */
};

int Class_006DE020::sub_006DE020() {
    int result;
    int ptr = (int)this;

    result = ((Class_006DE020 *)ptr)->vfunc_02();
    if (result > 1) {
        result = (int)((Class_006DE020 *)ptr)->unk260;
        if (result) {
            result = ((Unk_006DE020 *)result)->vfunc_07();
            if (result >= 0) {
                result = (int)((Class_006DE020 *)ptr)->unk260;
                result = ((Unk_006DE020 *)result)->vfunc_25();
            }
        }
        ptr = (int)((Class_006DE020 *)ptr)->unk270;
        if (ptr) {
            do {
                result = ((Unk_006DE020_2 *)ptr)->vfunc_09();
                ptr = (int)((Unk_006DE020_2 *)ptr)->next;
            } while (ptr);
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_19 (0x006DE070, 256 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DE070
// what: Reads the controller's waiting input: while the DirectInput device has buffered events it takes
// what: them one at a time and offers each to the input points until one takes it; then every input
// what: point is given the time to settle its value. Nothing is done unless the controller is in use.
// tool: Claude Fable 5.2

// core::ControllerDirectInput::GetData (PC 0x006DE070, 256 bytes)
// One buffered event, as DirectInput 8 hands it out (DIDEVICEOBJECTDATA, 0x14 bytes).
struct DeviceObjectData
{
    unsigned int m_Offset;      // +0x00: which object of the device
    unsigned int m_Data;        // +0x04: its reading
    unsigned int m_TimeStamp;   // +0x08
    unsigned int m_Sequence;    // +0x0C
    unsigned int m_AppData;     // +0x10
};

// The part of IDirectInputDevice8 this uses.
struct IDirectInputDevice8
{
    virtual long __stdcall vfunc_00();
    virtual long __stdcall vfunc_01();
    virtual long __stdcall vfunc_02();
    virtual long __stdcall vfunc_03();
    virtual long __stdcall vfunc_04();
    virtual long __stdcall vfunc_05();
    virtual long __stdcall vfunc_06();
    virtual long __stdcall Acquire();                                                                    // +0x1C
    virtual long __stdcall vfunc_08();
    virtual long __stdcall vfunc_09();
    virtual long __stdcall GetDeviceData(unsigned int size, DeviceObjectData* data, unsigned int* count, unsigned int flags);   // +0x28
};

namespace core {

class ControllerInputPointDirectInput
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
    virtual bool vfunc_15(unsigned int id, unsigned int raw, int time);   // +0x3C: ApplyInput
    virtual void vfunc_16(int time);                                      // +0x40
    char m_pad04[0x170];
    ControllerInputPointDirectInput* m_Next;   // +0x174
};

class ControllerDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();   // +0x08
    void GetData(unsigned int a1, int a2);
    char m_pad04[0x25C];
    IDirectInputDevice8* m_Device;                    // +0x260
    ControllerInputPointDirectInput* m_InputPoints;   // +0x264
};

void ControllerDirectInput::GetData(unsigned int a1, int a2)
{
    if (vfunc_02() > 1) {
        int time = a1;   // the first argument is the time; its slot then holds the event count
        if (m_Device && m_InputPoints) {
            do {
                a1 = 1;
                if (m_Device->Acquire() < 0) {
                    break;
                }
                DeviceObjectData data;
                if (m_Device->GetDeviceData(sizeof(DeviceObjectData), &data, &a1, 1) < 0 || a1 == 0) {
                    break;
                }
                a1 = 1;
                if (m_Device->GetDeviceData(sizeof(DeviceObjectData), &data, &a1, 0) < 0 || a1 == 0) {
                    break;
                }
                for (ControllerInputPointDirectInput* point = m_InputPoints; point; point = point->m_Next) {
                    if (point->vfunc_15(data.m_Offset, data.m_Data, time)) {
                        break;
                    }
                }
            } while (a1 == 1);
        }
        for (ControllerInputPointDirectInput* point = m_InputPoints; point; point = point->m_Next) {
            point->vfunc_16(time);
        }
    }
}

}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_20 (0x006DE170, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably notifies a handler object, then passes the argument to each entry in a linked list.
// ============================================================================
// bin: pc
// va: 0x006DE170
// what: Probably notifies a handler object, then passes the argument to each entry in a linked list.
// tool: claude-haiku
typedef int (__stdcall *F7)(void*);
typedef int (__stdcall *F10)(void*, int, int, int*, int);

struct Obj2 {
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
  virtual void v17(int a);
};

struct Holder {
  char pad0[0x260];
  void* f260;
  void* f264;
  void sub_006DE170(int a1);
};

void Holder::sub_006DE170(int a1) {
  if (f260) {
    int L = -1;
    int r = ((F7)(*(void***)f260)[7])(f260);
    if (r >= 0) {
      ((F10)(*(void***)f260)[10])(f260, 0x14, 0, &L, 0);
    }
  }
  Obj2* p = (Obj2*)f264;
  while (p) {
    p->v17(a1);
    p = *(Obj2**)((char*)p + 0x174);
  }
}

// ============================================================================
// [VERIFIED] core::ControllerDirectInput::vfunc_03 (0x006DE1D0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerDirectInput::vfunc_03 (0x006DE1D0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006DE200(void);

namespace core {

class ControllerDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ControllerDirectInput* vfunc_03(int a1);
};

ControllerDirectInput* ControllerDirectInput::vfunc_03(int a1)
{
    sub_006DE200();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

