// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Wait_FacingObject.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_FacingObject::vfunc_01 (0x00547960, 225 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves an actor and checks the alignment of its direction against a threshold.
// ============================================================================
// bin: pc
// va: 0x00547960
// what: Resolves an actor and checks the alignment of its direction against a threshold.
// how: read
// tool: gpt-6.1-sol
extern "C" void _ReadWriteBarrier();
struct V {float x,y,z;float sub_006605D0();};
struct Actor {char p0[0x64];V pos;V* sub_00574A50();};
extern "C" char DAT_007B8C70[],DAT_007B8C8C[];
extern "C" void* sub_00443A30(int,int);
extern "C" Actor* sub_007027CC(void*,int,void*,void*,int);
struct Self {char p0[0xc];int id;float threshold;bool sub_00547960(int,Actor*);};
bool Self::sub_00547960(int arg0, Actor* arg1) {
    bool result = false;
    void* ptr0 = sub_00443A30(id, 0);
    Actor* ptr1 = sub_007027CC(ptr0, 0, DAT_007B8C70, DAT_007B8C8C, 0);
    if (ptr1) {
        V value0 = ptr1->pos;
        V value1;
        value1.x = value0.x - arg1->pos.x;
        value1.y = 0;
        value1.z = value0.z - arg1->pos.z;
        value1.sub_006605D0();
        value0 = *arg1->sub_00574A50();
        value0.y = 0;
        value0.sub_006605D0();
        volatile V* ptr = &value0;
        float value2 = ptr->x * value1.x + ptr->z * value1.z;
        value2 += ptr->y * value1.y;
        if (value2 >= threshold) result = true;
    } else {
        result = true;
    }
    return result;
}

