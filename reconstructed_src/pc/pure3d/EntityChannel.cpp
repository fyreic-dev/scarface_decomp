// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/EntityChannel.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::EntityChannel::vfunc_02 (0x0066FDB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::EntityChannel::vfunc_02 (0x0066FDB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00544E45[];

namespace pure3d {

class EntityChannel
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void* vfunc_02();
};

void* EntityChannel::vfunc_02()
{
    return DAT_00544E45;
}

}

// ============================================================================
// [VERIFIED] pure3d::EntityChannel::vfunc_01 (0x00670580, 111 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Releases the stored objects and clears either an allocated table or a single reference.
// ============================================================================
// bin: pc
// va: 0x00670580
// what: Releases the stored objects and clears either an allocated table or a single reference.
// how: read
// tool: claude-haiku
struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" void __cdecl OperatorDelete(int);

class Class_00670580 {
  public:
    void sub_00670580();
    char m_pad00[0xC];      /* off 0x0 */
    volatile int m_Field0C; /* off 0xC */
    int m_Field10;          /* off 0x10 */
    int m_Field14;          /* off 0x14 */
    int m_Field18;          /* off 0x18 */
};

void Class_00670580::sub_00670580() {
    unsigned int i = 0;
    if ((unsigned int)m_Field10 > 0) {
        do {
            Object **p = (Object **)m_Field18 + i;
            if (*p) {
                (*p)->vfunc_01();
                *p = 0;
            }
            i++;
        } while (i < (unsigned int)m_Field10);
    }
    if (m_Field0C == 0) {
        OperatorDelete(m_Field18);
    }
    m_Field18 = 0;
    if (m_Field0C == 0) {
        OperatorDelete(m_Field14);
        m_Field14 = 0;
    } else {
        Object *q = (Object *)m_Field0C;
        if (q) {
            q->vfunc_01();
            m_Field0C = 0;
        }
        m_Field14 = 0;
    }
}

// ============================================================================
// [VERIFIED] pure3d::EntityChannel::vfunc_00 (0x00672940, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::EntityChannel::vfunc_00 (0x00672940, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00670FB0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class EntityChannel
{
public:
    virtual EntityChannel* vfunc_00(int a1);
};

EntityChannel* EntityChannel::vfunc_00(int a1)
{
    sub_00670FB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

