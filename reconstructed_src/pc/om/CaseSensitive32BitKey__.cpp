// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, om/CaseSensitive32BitKey__.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 6 functions matched (33.33%). NOT COMPLETE YET.
// The 4 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::TRbTree<audio::SeqPlayerTrack, 0>::Comp<audio::SeqPlayerTrack, 0, om::Name<om::CaseSensitive32BitKey>>::vfunc_00 (0x006F0DE0, 34 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Compares the incoming unsigned key with the stored key, returning minus one for greater, one for less, or zero for equal.
// ============================================================================
// bin: pc
// va: 0x006F0DE0
// what: Compares the incoming unsigned key with the stored key, returning minus one for greater, one for less, or zero for equal.
// tool: claude-opus
// how: read

struct Key { unsigned v; };
struct Node { char pad[0x2c]; Key key; };
struct Arg { char pad[0x30]; Node* node; };
struct Self { char pad[8]; Key* key; int sub_006F0DE0(Arg* a); };
template<class T> inline const T* addr(const T& r){return &r;}
int Self::sub_006F0DE0(Arg* arg) {
  const Key* pa = &arg->node->key;
  const Key* pb = key;
  if (pa->v > pb->v) return -1;
  return pa->v < pb->v;
}

// ============================================================================
// [VERIFIED] om::TRbTree<audio::MixStrip, 4>::Comp<audio::MixStrip, 4, om::Name<om::CaseSensitive32BitKey>>::vfunc_00 (0x006F62B0, 40 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Compares a stored value with a value from the argument's record and returns -1, 0, or 1.
// ============================================================================
// bin: pc
// va: 0x006F62B0
// what: Compares a stored value with a value from the argument's record and returns -1, 0, or 1.
// tool: claude-haiku
struct Obj {
    int sub_006F62B0(unsigned int x);
};

int Obj::sub_006F62B0(unsigned int x)
{
    char* q = x ? (char*)(x - 4) : 0;
    unsigned int a = **(unsigned int**)((char*)this + 8);
    unsigned int c = *(unsigned int*)(q + 0x20);
    if (c > a) {
        return -1;
    }
    return (c < a) ? 1 : 0;
}

