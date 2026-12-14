// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/StringChannel.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::StringChannel::vfunc_02 (0x0066FDA0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::StringChannel::vfunc_02 (0x0066FDA0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00525453[];

namespace pure3d {

class StringChannel
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void* vfunc_02();
};

void* StringChannel::vfunc_02()
{
    return DAT_00525453;
}

}

// ============================================================================
// [VERIFIED] pure3d::StringChannel::vfunc_01 (0x00670510, 112 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Destroys and frees owned array storage or releases the external allocator, clears buffer pointers, and resets ownership state.
// ============================================================================
// bin: pc
// va: 0x00670510
// what: Destroys and frees owned array storage or releases the external allocator, clears buffer pointers, and resets ownership state.
// tool: gpt-6.1-sol
// how: read

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    void sub_005E1BB0();
};
extern "C" void __cdecl OperatorDelete(int);
class Class_00670510 {
  public:
    void sub_00670510();
    char pad00[0xC];
    int m_Field0C;
    char pad10[4];
    int m_Field14;
    int m_Field18;
};
void Class_00670510::sub_00670510() {
    int count;
    int cursor;
    int value = 0;
    int value2;
    if (!m_Field0C) {
        value2 = m_Field18;
        if (value2) {
            count = *(int *)(value2 - 4);
            cursor = value2 - 4;
            value2 = value2 + count * 4;
            count -= 1;
            if (0 <= count) {
                value = count + 1;
                do {
                    value2 -= 4;
                    ((Object *)value2)->sub_005E1BB0();
                    value -= 1;
                } while (value);
                value = 0;
            }
            OperatorDelete(cursor);
        }
    }
    m_Field18 = 0;
    int *field = (int *)&m_Field0C;
    if (m_Field0C == 0) {
        OperatorDelete(m_Field14);
        m_Field14 = 0;
        return;
    }
    value2 = *field;
    if (value2) {
        ((Object *)value2)->vfunc_01();
        *field = 0;
    }
    m_Field14 = 0;
}

// ============================================================================
// [VERIFIED] pure3d::StringChannel::vfunc_00 (0x00672920, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::StringChannel::vfunc_00 (0x00672920, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00670EF0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class StringChannel
{
public:
    virtual StringChannel* vfunc_00(int a1);
};

StringChannel* StringChannel::vfunc_00(int a1)
{
    sub_00670EF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

