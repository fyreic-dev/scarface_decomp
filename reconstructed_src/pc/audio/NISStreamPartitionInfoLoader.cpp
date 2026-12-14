// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/NISStreamPartitionInfoLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISStreamPartitionInfoLoader::vfunc_06 (0x00440BA0, 248 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Allocates and initializes a 32-byte record, stores it in the output, and reads six values from the manager's stream into it.
// ============================================================================
// bin: pc
// va: 0x00440BA0
// what: Allocates and initializes a 32-byte record, stores it in the output, and reads six values from the manager's stream into it.
// tool: gpt-6.1-sol
// how: read

extern "C" void* __cdecl OperatorNew(unsigned int size);
extern "C" char DAT_007365E0;
extern "C" volatile int DAT_0080ED14;

struct Made
{
    int m_Field00;
    int m_Field04;
    int m_Field08;
    int m_Field0C;
    int m_Field10;
    int m_Field14;
    int m_Field18;
    int m_Field1C;
};

struct Unk_00440BA0
{
    Made* unk00; /* off 0x0 */
};

struct Unk_00440BA0_2
{
    int unk00; /* off 0x0 */
};

struct ListObj
{
    void sub_006EB050(int* p, int a, int b, int c);
};

struct Mgr
{
    char m_pad00[0x284];
    ListObj* m_Field284;
};

void __stdcall sub_00440BA0(int arg0, int arg1, int arg2, int arg3)
{
    Made* ptr0 = (Made*)OperatorNew(32);
    Made* obj0 = 0;
    if (ptr0 != 0) {
        ptr0->m_Field04 = 0;
        ptr0->m_Field08 = 0;
        ptr0->m_Field0C = 0;
        ptr0->m_Field10 = 0;
        ptr0->m_Field14 = 0;
        ptr0->m_Field18 = 0;
        ptr0->m_Field1C = 0;
        ptr0->m_Field00 = (int)&DAT_007365E0;
        obj0 = ptr0;
    }
    Unk_00440BA0_2* out = (Unk_00440BA0_2*)*(volatile int*)&arg1;
    out->unk00 = DAT_0080ED14;
    ((Unk_00440BA0*)arg0)->unk00 = obj0;
    ((Mgr*)arg2)->m_Field284->sub_006EB050((int*)&arg1, 1, 4, 1);
    obj0->m_Field08 = arg1;
    ((Mgr*)arg2)->m_Field284->sub_006EB050((int*)&arg1, 1, 4, 1);
    obj0->m_Field0C = arg1;
    ((Mgr*)arg2)->m_Field284->sub_006EB050((int*)&arg1, 1, 4, 1);
    obj0->m_Field10 = arg1;
    ((Mgr*)arg2)->m_Field284->sub_006EB050((int*)&arg1, 1, 4, 1);
    obj0->m_Field14 = arg1;
    ((Mgr*)arg2)->m_Field284->sub_006EB050((int*)&arg1, 1, 4, 1);
    obj0->m_Field18 = arg1;
    ((Mgr*)arg2)->m_Field284->sub_006EB050((int*)&arg1, 1, 4, 1);
    obj0->m_Field1C = arg1;
}

