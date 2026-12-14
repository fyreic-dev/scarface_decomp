// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CharacterVehicleBodyBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterVehicleBodyBroker::vfunc_00 (0x00428470, 168 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes two linked values and the object's bounds, or default empty bounds, to a handler and returns false.
// ============================================================================
// bin: pc
// va: 0x00428470
// what: Passes two linked values and the object's bounds, or default empty bounds, to a handler and returns false.
// tool: gpt-6.1-sol
// how: read

struct Unk_00428470_3 {
    float unk00; /* off 0x0 */
    float unk04; /* off 0x4 */
    float unk08; /* off 0x8 */
    float unk0C; /* off 0xC */
    float unk10; /* off 0x10 */
    float unk14; /* off 0x14 */
};

struct Unk_00428470_2 {
    char pad_00[0x4];     /* off 0x0 */
    Unk_00428470_3 unk04; /* off 0x4 */
};

struct Unk_00428470 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
};

struct Object {
    Unk_00428470 *sub_00673C00();
    Unk_00428470 *sub_004979A0();
    Unk_00428470_2 *sub_00426B80();
};

extern "C" void __cdecl sub_004283C0(int,int,Object*,Unk_00428470_3*);
extern "C" bool __stdcall sub_00428470(int arg0) {
    Object *obj = (Object *)arg0;
    Unk_00428470 *ptr0 = obj->sub_00673C00();
    int value0 = (int)ptr0->unk14;
    Unk_00428470 *ptr1 = obj->sub_004979A0();
    int value1 = (int)ptr1->unk14;
    Unk_00428470_3 value2;
    value2.unk00 = 1.0e12f;
    value2.unk04 = 1.0e12f;
    value2.unk08 = 1.0e12f;
    value2.unk0C = -1.0e12f;
    value2.unk10 = -1.0e12f;
    value2.unk14 = -1.0e12f;
    if (obj->sub_00426B80()) {
        Unk_00428470_2 *ptr2 = obj->sub_00426B80();
        Unk_00428470_3 *ptr3 = &ptr2->unk04;
        value2.unk00 = ptr3->unk00;
        value2.unk04 = ptr3->unk04;
        value2.unk08 = ptr3->unk08;
        value2.unk0C = ptr3->unk0C;
        value2.unk10 = ptr3->unk10;
        value2.unk14 = ptr3->unk14;
    }
    sub_004283C0(value0,value1,obj,&value2);
    return false;
}

