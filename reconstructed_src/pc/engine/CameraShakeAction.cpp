// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CameraShakeAction.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CameraShakeAction::vfunc_07 (0x00417E10, 99 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts the camera shake: when there is a camera, hands it the shake's settings and its length (end frame minus start frame, in seconds at 30 frames a second).
// ============================================================================
// bin: pc
// va: 0x00417E10
// what: Starts the camera shake: when there is a camera, hands it the shake's settings and its length (end frame minus start frame, in seconds at 30 frames a second).
// tool: claude-opus-5-5 (swarm2 T7), by hand
// verify: --match vfunc_07@CameraShakeAction

struct ShakeData_00417E10
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19();
    virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22();
    virtual float vfunc_23();
    virtual void vfunc_24();
    virtual float vfunc_25();
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
    float m_Field20; float m_Field24; float m_Field28;
};

class Camera_00417E10
{
public:
    void sub_0055EFE0(int a1, float a2, float a3, float a4, float a5);
};

extern "C" Camera_00417E10* DAT_008251A8;

class CameraShakeAction
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06();
    virtual bool vfunc_07(int a1);
    char m_pad04[0x4];
    ShakeData_00417E10* m_Field08; // +0x08
};

bool CameraShakeAction::vfunc_07(int a1)
{
    Camera_00417E10* camera = DAT_008251A8;
    if (!camera) return false;
    float length = (m_Field08->vfunc_25() - m_Field08->vfunc_23()) / 30.0f;
    camera->sub_0055EFE0(m_Field08->m_Field1C, length, m_Field08->m_Field20, m_Field08->m_Field24, m_Field08->m_Field28);
    return true;
}

// ============================================================================
// [VERIFIED] CameraShakeAction::vfunc_03 (0x00417F50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CameraShakeAction::vfunc_03 (0x00417F50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00417EF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class CameraShakeAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual CameraShakeAction* vfunc_03(int a1);
};

CameraShakeAction* CameraShakeAction::vfunc_03(int a1)
{
    sub_00417EF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

