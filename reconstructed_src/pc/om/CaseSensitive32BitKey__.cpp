// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, om/CaseSensitive32BitKey__.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::TRbTree<audio::SeqTrack, 0>::Comp<audio::SeqTrack, 0, om::Name<om::CaseSensitive32BitKey>>::vfunc_00 (0x006ED660, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns -1, 0, or 1 when the stored unsigned counter is less than, equal to, or greater than the argument field at offset 0x2C.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006ED660.cpp --va 0x006ED660 --bin pc --match sub_006ED660@Obj
// bin: pc
// what: Returns -1, 0, or 1 when the stored unsigned counter is less than, equal to, or greater than the argument field at offset 0x2C.
// va: 0x006ED660
// tool: gpt-6.3-astra
// how: read

struct Arg{char pad[0x2c];unsigned f2c;};
struct Counter{unsigned value;__forceinline int compare(Arg*arg){unsigned a=value;unsigned b=arg->f2c;if(b>a)return -1;return b<a;}};
struct Obj{char pad[8];Counter*volatile c8;int sub_006ED660(Arg*volatile arg);};
int Obj::sub_006ED660(Arg*volatile arg){Counter*p=c8;Arg*q=arg;return p->compare(q);}

// ============================================================================
// [VERIFIED] om::TRbTree<audio::SeqBuss, 0>::Comp<audio::SeqBuss, 0, om::Name<om::CaseSensitive32BitKey>>::vfunc_00 (0x006ED680, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns -1, 0, or 1 when the stored unsigned key is less than, equal to, or greater than the argument field at offset 0x10.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006ED680.cpp --va 0x006ED680 --bin pc --match sub_006ED680@Cmp680
// bin: pc
// what: Returns -1, 0, or 1 when the stored unsigned key is less than, equal to, or greater than the argument field at offset 0x10.
// va: 0x006ED680
// tool: gpt-6.2-sol
// how: read

struct Other680{char pad[16];unsigned m_10;};
struct Key680{unsigned value;__forceinline int cmp(Other680*o){if(value<o->m_10)return -1;return value>o->m_10;}};
struct Cmp680{char pad[8];Key680*m_8;int sub_006ED680(Other680* volatile o);};
int Cmp680::sub_006ED680(Other680* volatile o){Key680*k=m_8;return k->cmp(o);}

// ============================================================================
// [VERIFIED] om::TRbTree<audio::MixerBuss, 0>::Comp<audio::MixerBuss, 0, om::Name<om::CaseSensitive32BitKey>>::vfunc_00 (0x006EE420, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns -1, 0, or 1 when the stored unsigned key is less than, equal to, or greater than the argument field at offset 0x24.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006EE420.cpp --va 0x006EE420 --bin pc --match sub_006EE420@Cmp420
// bin: pc
// what: Returns -1, 0, or 1 when the stored unsigned key is less than, equal to, or greater than the argument field at offset 0x24.
// va: 0x006EE420
// tool: claude-haiku
// how: read

struct Other420{char pad[0x24];unsigned m_24;};
struct Key420{unsigned value;__forceinline int cmp(Other420*o){if(value<o->m_24)return -1;return value>o->m_24;}};
struct Cmp420{char pad[8];Key420*m_8;int sub_006EE420(Other420* volatile o);};
int Cmp420::sub_006EE420(Other420* volatile o){Key420*k=m_8;return k->cmp(o);}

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
// [VERIFIED] om::TRbTree<audio::SeqPlayerLayer, 0>::Comp<audio::SeqPlayerLayer, 0, om::Name<om::CaseSensitive32BitKey>>::vfunc_00 (0x006F0E10, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns -1, 0, or 1 according to whether the stored unsigned key is less than, equal to, or greater than the other object’s value.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006F0E10.cpp --va 0x006F0E10 --bin pc --match sub_006F0E10@Cmp0E10
// bin: pc
// what: Returns -1, 0, or 1 according to whether the stored unsigned key is less than, equal to, or greater than the other object’s value.
// va: 0x006F0E10
// tool: claude-haiku
// how: read

struct Other0E10{char pad[0x18];unsigned m_18;};
struct Key0E10{unsigned value;__forceinline int cmp(Other0E10*o){if(value<o->m_18)return -1;return value>o->m_18;}};
struct Cmp0E10{char pad[8];Key0E10*m_8;int sub_006F0E10(Other0E10* volatile o);};
int Cmp0E10::sub_006F0E10(Other0E10* volatile o){Key0E10*k=m_8;return k->cmp(o);}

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

