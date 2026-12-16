// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/FrameControllerLoader.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::FrameControllerLoader::vfunc_06 (0x0066A600, 254 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads a type, name, and ID, invokes every matching handler, and outputs the last result and name hash while updating failure status.
// ============================================================================
// bin: pc
// va: 0x0066A600
// what: Reads a type, name, and ID, invokes every matching handler, and outputs the last result and name hash while updating failure status.
// tool: claude-opus
// how: read

struct Stream { void sub_006EB050(void*, unsigned, unsigned, unsigned); };
struct Reader { char pad[0x284]; Stream* stream; };
struct Face {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual unsigned char f4(unsigned);
    virtual int f5(const char*, unsigned, unsigned, Reader*, int);
};
extern "C" unsigned __cdecl sub_006DC230(const char*, int);
struct Obj {
    char pad[12];
    int failed;
    int unknown;
    unsigned count;
    Face* items[1];
    void sub_0066A600(int*, unsigned*, Reader*, int);
};

void Obj::sub_0066A600(int* out, unsigned* hash, Reader* reader, int arg)
{
    unsigned char length;
    unsigned id;
    unsigned kind;
    char name[256];

    reader->stream->sub_006EB050(&kind, 1, 4, 1);
    reader->stream->sub_006EB050(&length, 1, 1, 1);
    unsigned len = length;
    reader->stream->sub_006EB050(name, len, 1, 1);
    name[len] = 0;
    reader->stream->sub_006EB050(&id, 1, 4, 1);
    int result = 0;
    for (unsigned i = 0; i < count; i++) {
        if (items[i]->f4(id) == 1) {
            result = items[i]->f5(name, id, kind, reader, arg);
            failed = result == 0;
        }
    }
    *out = result;
    *hash = sub_006DC230(name, 0);
}

// ============================================================================
// [VERIFIED] pure3d::FrameControllerLoader::vfunc_03 (0x0066B550, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::FrameControllerLoader::vfunc_03 (0x0066B550, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0066B390(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class FrameControllerLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual FrameControllerLoader* vfunc_03(int a1);
};

FrameControllerLoader* FrameControllerLoader::vfunc_03(int a1)
{
    sub_0066B390();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

