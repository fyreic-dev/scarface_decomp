// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AIFullStimulusMonitor.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIFullStimulusMonitor::vfunc_02 (0x005292B0, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005292B0.cpp --va 0x005292B0 --bin pc --match 'vfunc_02@AIFullStimulusMonitor@@|vfunc_02@AIFullStimulusMonitor@'
// bin: pc
// va: 0x005292B0
// unit: byte twin of xb 0x0011DF50 (AIFullStimulusMonitor::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AIFullStimulusMonitor::vfunc_02 (Proto 0x00102D80), which was matched first;
// its addresses and names were swapped for this function's.
// AIFullStimulusMonitor::vfunc_02 (Proto 0x0011DF50, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field04
{
    bool sub_0050C1E0();
    void sub_0050C220();
};

class AIFullStimulusMonitor
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    Field04 m_Field04; // +0x04
    char m_pad05[0x4F];
    int m_Field54; // +0x54
};

void AIFullStimulusMonitor::vfunc_02()
{
    if (!m_Field04.sub_0050C1E0()) {
        m_Field04.sub_0050C220();
    }
    m_Field54 = 0;
}

// ============================================================================
// [VERIFIED] AIFullStimulusMonitor::vfunc_00 (0x005293E0, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameMemorySegmentCollection::vfunc_00 (Proto 0x00024980), which was matched first;
// its addresses and names were swapped for this function's.
// AIFullStimulusMonitor::vfunc_00 (Proto 0x005293E0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x00529470. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

class GameMemorySegmentCollection_Base0 { public: virtual void sub_00529470(); };
class GameMemorySegmentCollection_Base1 { public: virtual void sub_00529470(); };

class AIFullStimulusMonitor : public GameMemorySegmentCollection_Base0, public GameMemorySegmentCollection_Base1
{
public:
    AIFullStimulusMonitor();
    virtual void sub_00529470();          // the real function; the thunk jumps here
};

AIFullStimulusMonitor::AIFullStimulusMonitor() {}                  // building one is what makes the compiler write its tables and the thunk

// ============================================================================
// [VERIFIED] AIFullStimulusMonitor::vfunc_00 (0x00529490, 98 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00529490
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00529490.cpp --va 0x00529490 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@AIFullStimulusMonitor@@|vfunc_00@AIFullStimulusMonitor@' --size 98

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_00529490 (PC 0x00529490, 98 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00529490 {
    bool sub_0050C1E0();
    int sub_0051EBA0();
    void sub_004FAB70(int);
};

struct Unk_00529490_2 {
    char pad_00[3]; /* off 0x0 */
    bool unk03;     /* off 0x3 */
};

extern "C" int __cdecl sub_0050C530(int, int);

class Class_00529490 {
  public:
    void sub_00529490(int arg0);
    char m_pad00[0x8];      /* off 0x0 */
    Unk_00529490 m_Field08; // +0x08
    char m_pad09[0x4F];     /* off 0x9 */
    int m_Field58;          // +0x58
};

void Class_00529490::sub_00529490(int arg0) {
    char value_3[80];
    int ptr, ptr_2, ptr_3, value;
    bool value_2;

    if (m_Field58 == 2)
        return;
    ptr_2 = (int)(&m_Field08);
    value_2 = m_Field08.sub_0050C1E0();
    ptr = arg0;
    if (!value_2) {
        ptr_3 = m_Field08.sub_0051EBA0();
        value = ((Unk_00529490_2 *)ptr_3)->unk03 & 15;
        if (((unsigned char)(((Unk_00529490_2 *)ptr_3)->unk03 & 15)) == 10) {
            if (((unsigned char)((*(Unk_00529490_2 **)ptr)->unk03 & 15)) != ((unsigned char)value))
                return;
        }
    }
    ((Unk_00529490 *)ptr_2)->sub_004FAB70(sub_0050C530((int)(&value_3), ptr));
    m_Field58 = 0;
}

