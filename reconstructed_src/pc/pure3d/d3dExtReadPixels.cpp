// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtReadPixels.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtReadPixels::vfunc_01 (0x00649D20, 53 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00649D20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00649D20.cpp --va 0x00649D20 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@d3dExtReadPixels@pure3d@@|vfunc_01@d3dExtReadPixels@pure3d@' --size 53

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

struct Object {
    void sub_006532D0(int, int, int, int);
};

struct Unk_00649D20 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
    int unk0C; /* off 0xC */
};

struct Unk_00649D20_2 {
    char pad_00[0x21C]; /* off 0x0 */
    void *unk21C;       /* off 0x21C */
};

namespace pure3d {

class d3dExtReadPixels {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, int a2, int a3);
    int m_Field04; // +0x04
};

void d3dExtReadPixels::vfunc_01(int arg0, int arg1, int arg2) {
    Unk_00649D20_2 *owner;
    Object *obj;
    Unk_00649D20 *rect;
    int width;
    int height;
    int area;
    int total;

    owner = (Unk_00649D20_2 *)m_Field04;
    obj = (Object *)owner->unk21C;
    rect = (Unk_00649D20 *)arg1;
    width = rect->unk0C - rect->unk04;
    height = rect->unk08 - rect->unk00;
    area = width * height;
    total = area + area + area + area;
    obj->sub_006532D0(arg2, total, arg1, arg0);
}

} // namespace pure3d

