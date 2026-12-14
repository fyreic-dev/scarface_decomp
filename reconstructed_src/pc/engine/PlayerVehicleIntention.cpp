// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PlayerVehicleIntention.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PlayerVehicleIntention::vfunc_00 (0x004CB120, 44 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004CB120
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004CB120.cpp --va 0x004CB120 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@PlayerVehicleIntention@@|vfunc_00@PlayerVehicleIntention@' --size 44

// Same machine code as PlayerVehicleIntention::vfunc_00 (0x000A5860), which was matched first;
// its addresses and names were swapped for this function's.
// PlayerVehicleIntention::vfunc_00 (0x004CB120, 44 bytes)

struct Field04
{
    bool sub_004D2190(int);
};

class PlayerVehicleIntention
{
public:
    virtual void vfunc_00(int a1);
    virtual bool vfunc_01(int);
    Field04* m_Field04; // +0x04
    unsigned char m_Field08; // +0x08
};

void PlayerVehicleIntention::vfunc_00(int a1)
{
    m_Field08 = 0;
    if (m_Field04) {
        if (m_Field04->sub_004D2190(0)) {
            m_Field08 = vfunc_01(a1);
        }
    }
}

