// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DisplayListPrimitive.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::DisplayListPrimitive::vfunc_03 (0x004715C0, 84 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Destroys one object or an array, optionally frees the allocation according to the flags and returns its allocation pointer.
// ============================================================================
// bin: pc
// va: 0x004715C0
// what: Destroys one object or an array, optionally frees the allocation according to the flags and returns its allocation pointer.
// tool: gpt-6.1-sol
// how: read

// FUNCTION: scarface-pc sub_004715C0
extern "C" void __stdcall sub_0070290D(void* p, unsigned int size, int count, void* dtor);
extern "C" void __cdecl OperatorDelete(void* p);
extern "C" void __cdecl sub_00458CC0(void* p);

struct Callee {
    void sub_00458CC0();
};

struct Elt {
    int a;
    void* sub_004715C0(unsigned char flags);
};

void* Elt::sub_004715C0(unsigned char flags) {
    if (flags & 2) {
        int count = ((int*)this)[-1];
        Elt* base = (Elt*)((char*)this - 4);
        ::sub_0070290D(this, 0x20, count, (void*)::sub_00458CC0);
        if (flags & 1) OperatorDelete(base);
        return base;
    }
    ((Callee*)this)->sub_00458CC0();
    if (flags & 1) OperatorDelete(this);
    return this;
}

