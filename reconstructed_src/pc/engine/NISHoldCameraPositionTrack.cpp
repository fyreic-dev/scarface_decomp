// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISHoldCameraPositionTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISHoldCameraPositionTrack::vfunc_08 (0x005990C0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// NISHoldCameraPositionTrack::vfunc_08 (0x005990C0, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00827438;

class NISHoldCameraPositionTrack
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
    virtual int vfunc_08(int a1);
};

int NISHoldCameraPositionTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_00827438 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] NISHoldCameraPositionTrack::vfunc_03 (0x00599820, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISHoldCameraPositionTrack::vfunc_03 (0x00599820, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00599100(void);
extern "C" void __cdecl sub_006E9810(int);

class NISHoldCameraPositionTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISHoldCameraPositionTrack* vfunc_03(int a1);
};

NISHoldCameraPositionTrack* NISHoldCameraPositionTrack::vfunc_03(int a1)
{
    sub_00599100();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISHoldCameraPositionTrack::vfunc_20 (0x00599840, 135 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes two stored vectors to the manager, adding a global position offset to the first when the local flag is clear, and returns zero.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00599840.cpp --va 0x00599840 --bin pc --match sub_00599840@Class_00599840
// bin: pc
// what: Passes two stored vectors to the manager, adding a global position offset to the first when the local flag is clear, and returns zero.
// va: 0x00599840
// tool: gpt-6.1-sol
// how: read

struct Vec3f
{
    float x;
    float y;
    float z;
    __forceinline Vec3f& operator+=(const Vec3f& b) { x+=b.x; y+=b.y; z+=b.z; return *this; }
};

struct Pt
{
    char m_pad00[0x34];
    Vec3f m_34;
};

struct Gl
{
    char m_pad00[0xAC];
    Pt* m_AC;
};

extern "C" Gl* DAT_0080ECF4;
class Manager { public: void sub_0055F490(bool, Vec3f*, Vec3f*); };
extern "C" Manager* DAT_008251A8;

class Class_00599840
{
public:
    int sub_00599840(int a1);
    char m_pad00[0x14];
    Vec3f m_14;
    Vec3f m_20;
    unsigned char m_2C;
};

int Class_00599840::sub_00599840(int a1)
{
    Manager* mgr=DAT_008251A8;
    Vec3f A = m_14;
    Vec3f B = m_20;
    if (!m_2C) {
        Pt* P = DAT_0080ECF4->m_AC;
        A += P->m_34;
    }
    mgr->sub_0055F490(true, &A, &B);
    return 0;
}

