// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/GameSegmentAllocatorCreator.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MemoryManager::GameSegmentAllocatorCreator::vfunc_00 (0x0043C940, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0043C940.cpp --va 0x0043C940 --bin pc --match 'vfunc_00@GameSegmentAllocatorCreator@MemoryManager@@|vfunc_00@GameSegmentAllocatorCreator@MemoryManager@'
// bin: pc
// va: 0x0043C940
// unit: byte twin of xb 0x00027110 (MemoryManager::GameSegmentAllocatorCreator::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// MemoryManager::GameSegmentAllocatorCreator::vfunc_00 (0x00027110, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace MemoryManager {

class GameSegmentAllocatorCreator
{
public:
    virtual int vfunc_00();
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

int GameSegmentAllocatorCreator::vfunc_00()
{
    return m_Field08 * m_Field04;
}

}

// ============================================================================
// [VERIFIED] MemoryManager::GameSegmentAllocatorCreator::vfunc_01 (0x0043C950, 144 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0043C950
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0043C950.cpp --va 0x0043C950 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@GameSegmentAllocatorCreator@MemoryManager@@|vfunc_01@GameSegmentAllocatorCreator@MemoryManager@' --size 144

// MemoryManager::GameSegmentAllocatorCreator::vfunc_01 (PC 0x0043C950, 144 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Object {
    int sub_0043C520();
    void sub_0043C620(int, int, int, int);
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730 {
  public:
    Class_0043C730(int a1) {
        sub_0043C710(a1);
    }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

extern "C" int DAT_007F5A70;
int __cdecl sub_006DC390(int, int);

namespace MemoryManager {

class GameSegmentAllocatorCreator {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1, int a2, int a3);
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

int GameSegmentAllocatorCreator::vfunc_01(int arg0, int arg1, int arg2) {
    int result;
    Class_0043C730 scope(arg1);
    DAT_007F5A70 = arg1;
    int ptr = sub_006DC390(arg1, 44);
    if (ptr) {
        result = ((Object *)ptr)->sub_0043C520();
    } else {
        result = 0;
    }
    ((Object *)result)->sub_0043C620(arg0, m_Field04, m_Field08, arg2);
    return result;
}

} // namespace MemoryManager

