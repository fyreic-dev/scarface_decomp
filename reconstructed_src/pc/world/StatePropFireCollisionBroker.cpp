// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/StatePropFireCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropFireCollisionBroker::vfunc_00 (0x0042A2B0, 95 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Queries a related object, conditionally links it to a nested source and refreshes that source, always returning false.
// ============================================================================
// bin: pc
// va: 0x0042A2B0
// what: Queries a related object, conditionally links it to a nested source and refreshes that source, always returning false.
// tool: gpt-6.1-sol
// how: read

struct Object {
    int sub_00673C00();
    int sub_004979A0();
    int sub_0060A580(int);
    int sub_00436010();
    char pad[0xc8];
};

extern "C" int __cdecl sub_00609C40(int,int,unsigned char*,int);

bool __stdcall sub_0042A2B0(Object* a1)
{
    unsigned char local;
    local = 0;
    Object* ptr = (Object*)sub_00609C40(a1->sub_00673C00(),1,&local,0x201);
    if (ptr) {
        int value = *(int*)((char*)ptr + 0xc8);
        int ptr2 = a1->sub_004979A0();
        ptr2 = *(int*)(ptr2 + 0x14);
        if (value) {
            if (!ptr2) {
                return false;
            }
            ptr->sub_0060A580(ptr2);
            ((Object*)ptr2)->sub_00436010();
        }
    }
    return false;
}

