// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/RawImageHandler.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::RawImageHandler::vfunc_07 (0x0068B5D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::RawImageHandler::vfunc_07 (0x0068B5D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076A5C0[];

namespace pure3d {

class RawImageHandler
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_07();
};

void* RawImageHandler::vfunc_07()
{
    return DAT_0076A5C0;
}

}

// ============================================================================
// [VERIFIED] pure3d::RawImageHandler::vfunc_09 (0x006A8A80, 60 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::RawImageHandler::vfunc_09 (Proto 0x00254320), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006A8A80
// what: Returns true when the given image format code is one the raw image handler supports.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" bool __stdcall sub_006A8A80(int value)
{
    bool result;
    switch ((unsigned int)(value + -11)) {
      case 10:
      case 11:
      case 12:
      case 14:
        result = false;
        return result;
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 13:
      case 15:
        return (bool)true;
      default:
        result = false;
        return result;
    }
}

// ============================================================================
// [VERIFIED] pure3d::RawImageHandler::vfunc_10 (0x006A8AC0, 149 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads a header, checks its identifier, initializes the destination, loads two optional data blocks and finalizes the object.
// ============================================================================
// bin: pc
// va: 0x006A8AC0
// what: Reads a header, checks its identifier, initializes the destination, loads two optional data blocks and finalizes the object.
// tool: gpt-6.1-sol
// how: read

struct P3DHeader { int tag; char ver[3]; int a, b, c, n, m; };

struct Stream
{
    bool sub_006EB050(int* p, int a, int b, int c);
};

struct ChunkObj
{
    virtual void v0(int, int, int, int, int, int);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
    virtual int v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
};

void __stdcall sub_006A8AC0(Stream* s, ChunkObj* o)
{
    P3DHeader hdr;
    s->sub_006EB050((int*)&hdr, 7, 4, 1);
    if (hdr.tag != 0x49443350)
        return;
    o->v0(hdr.a, hdr.b, hdr.c, 0, 0, hdr.n);
    if ((unsigned)hdr.n > 0) {
        int r = o->v5();
        if (r)
            s->sub_006EB050((int*)r, hdr.n, 1, 1);
    }
    int r2 = o->v4();
    if (r2)
        s->sub_006EB050((int*)r2, hdr.m, 1, 1);
    o->v10();
}

