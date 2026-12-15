// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BroadPhaseDetectorSweepAndPrune.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 10 of 14 functions matched (71.43%). NOT COMPLETE YET.
// The 4 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_13 (0x006CD3F0, 85 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up an id, calls a virtual method on the range, then clears the matching entries.
// ============================================================================
// bin: pc
// va: 0x006CD3F0
// what: Looks up an id, calls a virtual method on the range, then clears the matching entries.
// tool: claude-haiku
extern "C" int __cdecl sub_006D7D80(int a1, int a2);
extern "C" void __cdecl sub_006D7D60();

class Base_006CD3F0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void vt11(int a, void* b, int c);
};

struct Elem_006CD3F0 {
    int m_00;
    char pad0[0x14];
    int m_18;
    char pad1[0x48 - 0x1c];
};

struct Range_006CD3F0 {
    int m_00;
    Elem_006CD3F0* m_04;
};

class Class_006CD3F0 : public Base_006CD3F0 {
public:
    void sub_006CD3F0(int a1, int a2, Range_006CD3F0* a3, int a4);
};

void Class_006CD3F0::sub_006CD3F0(int a1, int a2, Range_006CD3F0* a3, int a4)
{
    Elem_006CD3F0* esi = a3->m_04;
    int p = sub_006D7D80(a1, a2);
    ((Base_006CD3F0*)this)->vt11(p, a3, a4);
    if (esi != a3->m_04) {
        do {
            if (esi->m_00 == p) {
                esi->m_00 = 0;
            } else {
                esi->m_18 = 0;
            }
            esi++;
        } while (esi != a3->m_04);
    }
    sub_006D7D60();
}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_16 (0x006CD800, 57 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Builds a request from the given text, sends it, and returns a flag from the result.
// ============================================================================
// bin: pc
// va: 0x006CD800
// what: Builds a request from the given text, sends it, and returns a flag from the result.
// tool: claude-haiku
struct Req {
  void sub_006C7050(const char* t);
  char pad[0x88];
};

struct Peer {
  void sub_006CD450(Req* r, int a2);
  bool sub_006CD800(const char* t, int a2);
};

bool Peer::sub_006CD800(const char* t, int a2) {
  Req buf;
  buf.sub_006C7050(t);
  this->sub_006CD450(&buf, a2);
  return *((bool*)((char*)&buf + 0x2C));
}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_15 (0x006CD840, 65 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Builds a temporary table from two values, passes it to a method on another object, and returns one byte from it.
// ============================================================================
// bin: pc
// va: 0x006CD840
// what: Builds a temporary table from two values, passes it to a method on another object, and returns one byte from it.
// how: read
// tool: gpt-6.1-sol
struct C_006c6ce0 { void sub_006C6CE0(unsigned int, unsigned int); };
struct C_006cd450 { int sub_006CD450(unsigned int, unsigned int); };

extern "C" char __fastcall sub_006CD840(char* value, int unused, int value2, int value3, int value4)
{
    int v_l136[34];
    ((C_006c6ce0*)(int)&v_l136)->sub_006C6CE0((unsigned int)value2, (unsigned int)value3);
    ((C_006cd450*)(int)value)->sub_006CD450((unsigned int)&v_l136, (unsigned int)value4);
    return *(unsigned char*)((char*)&v_l136 + 0x2c);
}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_14 (0x006CD890, 89 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the variable volume check passes for the given values, finalizing the local state when it does.
// ============================================================================
// bin: pc
// va: 0x006CD890
// what: Returns true when the variable volume check passes for the given values, finalizing the local state when it does.
// how: read
// tool: gemini-4 (high effort)
// verify: python portal/verify.py x --match 'vfunc_00@SeqEventVarVolume@audio@'
struct LocalObj
{
    void sub_006C6D90(int a1, int a2);
    void sub_006C6E40();
    char pad00[0x2C];
    bool m_Field2C;
    char pad2D[0x5B];
};

namespace audio {

class SeqEventVarVolume
{
public:
    virtual bool vfunc_00(int a1, int a2, int a3);
    void sub_006CD450(LocalObj*, int);
};

bool SeqEventVarVolume::vfunc_00(int a1, int a2, int a3)
{
    LocalObj local;
    local.sub_006C6D90(a1, a2);
    sub_006CD450(&local, a3);
    if (local.m_Field2C) {
        local.sub_006C6E40();
        return true;
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_04 (0x006CD950, 225 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Releases objects in two lists, clears list cursors and auxiliary arrays, and resets two tree structures through a callback.
// ============================================================================
// bin: pc
// va: 0x006CD950
// what: Releases objects in two lists, clears list cursors and auxiliary arrays, and resets two tree structures through a callback.
// tool: gpt-6.1-sol
// how: read

struct Reset9 {int begin,end,pad,count;};
extern "C" void _ReadWriteBarrier();
// origin-what: Clears the object's lists of items and links, resetting its counts and two of its sub-objects.
// origin-how: lifted from the PC machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern "C" char sub_006CD7E0[];
struct Tree9 {void sub_006E90F0(void*,void*);};

struct Unk_6CD950_2 {
    VObject* field_0;    /* off 0x0 */
    char pad_4[0x8];     /* off 0x4 */
};

struct Unk_6CD950_3 {
    VObject2* field_0;   /* off 0x0 */
    char pad_4[0x8];     /* off 0x4 */
};

struct Unk_6CD950 {
    char pad_00[0x8];        /* off 0x0 */
    Unk_6CD950_3* field_8;   /* off 0x8 */
    Unk_6CD950_3* field_c;   /* off 0xc */
    char pad_10[0x8];        /* off 0x10 */
    Unk_6CD950_2* field_18;  /* off 0x18 */
    Unk_6CD950_2* field_1c;  /* off 0x1c */
    char pad_20[0x8];        /* off 0x20 */
    Reset9 field_28[3];      /* off 0x28 */
    int* field_58;           /* off 0x58 */
    char pad_5c[0x8];        /* off 0x5c */
    int field_64;            /* off 0x64 */
    Tree9 field_68;          /* off 0x68 */
    char pad_69[0x1b];       /* off 0x69 */
    Tree9 field_84;          /* off 0x84 */
    char pad_85[0x1b];       /* off 0x85 */
    int field_a0;            /* off 0xa0 */
    int field_a4;            /* off 0xa4 */
    char pad_a8[0x8];        /* off 0xa8 */
    int field_b0;            /* off 0xb0 */
    int field_b4;            /* off 0xb4 */
};

extern "C" void __fastcall sub_006CD950(Unk_6CD950* self, int unused)
{
    Unk_6CD950_2* cursor = self->field_18;
    if (cursor != self->field_1c) {
        do {
            VObject* ptr = cursor->field_0;
            if (ptr != 0) {
                ptr->Unk_01();
            }
            ++cursor;
        } while (cursor != self->field_1c);
    }
    Unk_6CD950_3* cursor3 = self->field_8;
    if (cursor3 != self->field_c) {
        do {
            VObject2* ptr2 = cursor3->field_0;
            if (ptr2 != 0) {
                ptr2->Unk_01();
            }
            ++cursor3;
        } while (cursor3 != self->field_c);
    }
    self->field_c = self->field_8;_ReadWriteBarrier();
    self->field_a4 = self->field_a0;_ReadWriteBarrier();
    self->field_1c = self->field_18;_ReadWriteBarrier();
    self->field_b4 = self->field_b0;
    Reset9* base = &self->field_28[2];Reset9* q = base;int count = 2;
    do {--q;q->end=q->begin;}while(--count);
    int value2 = base->count;
    if(value2){do {--value2;((int*)base->begin)[value2]=0;}while(value2);}
    int value3 = self->field_64;
    if (value3) {
        do {
            value3--;
            self->field_58[value3] = 0;
        } while (value3 != 0);
    }
    Tree9* tree = &self->field_68;
    tree->sub_006E90F0(sub_006CD7E0, tree);
    Tree9* tree2 = &self->field_84;
    tree2->sub_006E90F0(sub_006CD7E0, tree2);
    return;
}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_07 (0x006CE700, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_07 (Proto 0x002B9880), which was matched first;
// its addresses and names were swapped for this function's.
// ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_07 (Proto 0x006CE700, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace ravenphysics {

class BroadPhaseDetectorSweepAndPrune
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
    char m_pad04[0x9C];
    int m_FieldA0; // +0xA0
};

void* BroadPhaseDetectorSweepAndPrune::vfunc_07()
{
    return &m_FieldA0;
}

}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_08 (0x006CE710, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_08 (Proto 0x002B9890), which was matched first;
// its addresses and names were swapped for this function's.
// ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_08 (Proto 0x006CE710, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace ravenphysics {

class BroadPhaseDetectorSweepAndPrune
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void* vfunc_08();
    char m_pad04[0xAC];
    int m_FieldB0; // +0xB0
};

void* BroadPhaseDetectorSweepAndPrune::vfunc_08()
{
    return &m_FieldB0;
}

}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_10 (0x006CF070, 333 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sorts pointers by ascending float value, processes flagged records in two lists, and clears the corresponding state bits.
// ============================================================================
// bin: pc
// va: 0x006CF070
// what: Sorts pointers by ascending float value, processes flagged records in two lists, and clears the corresponding state bits.
// tool: gpt-6-astra
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006CF070.cpp --va 0x006CF070 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_006CF070

// origin-what: Orders its elements by their value from lowest to highest, then runs a second pass over two of its lists and clears their flags.
// origin-how: twin
// unit: same source as xb 0x002C1820 (sub_002C1820): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

struct C_0029d4c0 { int sub_006CDA40(unsigned int, unsigned int); };
struct C_0029d6e0 { int sub_006CDD70(unsigned int, unsigned int); };
struct C_0029dbf0 { int sub_006CE3C0(unsigned int, unsigned int, unsigned int); };

extern "C" void __fastcall sub_006CF070(char* value, int unused)
{
    int ptr3;
    int ptr4;
    int ptr5;
    int ptr6;
    int ptr7;
    int ptr8;
    int ptr = *(int*)((char*)(int)value + 0xb4);
    int value2 = (ptr - *(int*)((char*)(int)value + 0xb0)) >> 2;
    int index = 1;
    if ((unsigned int)value2 > (unsigned int)index) {
        do {
            ptr3 = *(int*)((char*)*(int*)((char*)(int)value + 0xb0) + index * 4);
            ptr4 = *(int*)((char*)ptr3 + 8);
            ptr5 = index;
            if ((unsigned int)index > (unsigned int)0) {
                do {
                    ptr6 = *(int*)((char*)*(int*)((char*)(int)value + 0xb0) + ptr5 * 4 - 4);
                    if (!(*(float*)((char*)ptr6 + 8) > *(float*)&ptr4)) break;
                    {
                        ptr7 = *(int*)((char*)*(int*)((char*)(int)value + 0xb0) + ptr5 * 4 - 4);
                        ptr8 = *(int*)((char*)(int)value + 0xb0) + ptr5 * 4;
                        *(int*)ptr8 = ptr7;
                        --ptr5;
                    }
                } while (ptr5 != 0);
            }
            *(int*)((char*)*(int*)((char*)(int)value + 0xb0) + ptr5 * 4) = ptr3;
            ++index;
        } while ((unsigned int)index < (unsigned int)((*(int*)((char*)(int)value + 0xb4) - *(int*)((char*)(int)value + 0xb0)) >> 2));
    }
    int cursor = *(int*)((char*)(int)value + 0x18);
    if (cursor != *(int*)((char*)(int)value + 0x1c)) {
        do {
            ptr3 = *(int*)cursor;
            if (ptr3 != 0) {
                if ((*(unsigned char*)((char*)ptr3 + 0x34) & 2) != 0) {
                    ((C_0029dbf0*)(int)value)->sub_006CE3C0((unsigned int)cursor, (unsigned int)0, (unsigned int)0);
                    ((C_0029dbf0*)(int)value)->sub_006CE3C0((unsigned int)cursor, (unsigned int)1, (unsigned int)2);
                }
                *(unsigned char*)((char*)*(int*)cursor + 0x34) &= (unsigned char)251;
            }
            cursor += 12;
        } while (cursor != *(int*)((char*)(int)value + 0x1c));
    }
    int cursor2 = *(int*)((char*)(int)value + 0x18);
    unsigned char flag = 247;
    if (cursor2 != *(int*)((char*)(int)value + 0x1c)) {
        do {
            ptr4 = *(int*)cursor2;
            if (ptr4 != 0) {
                if ((*(unsigned char*)((char*)ptr4 + 0x34) & 8) != 0) {
                    ((C_0029d6e0*)(int)value)->sub_006CDD70((unsigned int)cursor2, (unsigned int)((cursor2 - *(int*)((char*)(int)value + 0x18)) / 12));
                    *(unsigned char*)((char*)*(int*)cursor2 + 0x34) &= flag;
                }
            }
            cursor2 += 12;
        } while (cursor2 != *(int*)((char*)(int)value + 0x1c));
    }
    int cursor3 = *(int*)((char*)(int)value + 8);
    if (cursor3 != *(int*)((char*)(int)value + 0xc)) {
        do {
            ptr5 = *(int*)cursor3;
            if (ptr5) {
                if ((*(unsigned char*)((char*)ptr5 + 0x34) & 8) != 0) {
                    ((C_0029d4c0*)(int)value)->sub_006CDA40((unsigned int)cursor3, (unsigned int)((cursor3 - *(int*)((char*)(int)value + 8)) / 12));
                    *(unsigned char*)((char*)*(int*)cursor3 + 0x34) &= flag;
                }
            }
            cursor3 += 12;
        } while (cursor3 != *(int*)((char*)(int)value + 0xc));
    }
    return;
}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_03 (0x006CF1C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_03 (0x006CF1C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006CE720(void);
extern "C" void __cdecl sub_006E9810(int);

namespace ravenphysics {

class BroadPhaseDetectorSweepAndPrune
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual BroadPhaseDetectorSweepAndPrune* vfunc_03(int a1);
};

BroadPhaseDetectorSweepAndPrune* BroadPhaseDetectorSweepAndPrune::vfunc_03(int a1)
{
    sub_006CE720();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] ravenphysics::BroadPhaseDetectorSweepAndPrune::vfunc_12 (0x006CF1E0, 430 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates two object sets, processes candidate pairs with overlapping intervals and changed state, refreshes changed entries, and clears flags.
// ============================================================================
// bin: pc
// va: 0x006CF1E0
// what: Updates two object sets, processes candidate pairs with overlapping intervals and changed state, refreshes changed entries, and clears flags.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006CF1E0.cpp --va 0x006CF1E0 --bin pc --match sub_006CF1E0

struct Obj
{
    char p0[0xc];
    float f0c;
    char p10[8];
    float f18;
    char p1c[0x18];
    unsigned char flags;
};

struct Ent
{
    Obj* p;
    int a4;
    int a8;
};

struct Vec
{
    Ent* b;
    Ent* e;
};

struct Node
{
    char p0[0x10];
    unsigned short i10;
    unsigned short i12;
};

struct List
{
    Node* sub_006F2450(void);
    Node* sub_006F2470(Node*);
};

struct Mgr
{
    char p0[8];
    Vec A;
    char p10[8];
    Vec B;
    char p20[0x68 - 0x20];
    List L1;
    char p69[0x84 - 0x69];
    List L2;

    void sub_006CEEF0(void);
    void sub_006CF070(void);
    void sub_006CCF90(Vec*);
    void sub_006CDA40(Ent*, int);
    void sub_006CDD70(Ent*, int);
    void sub_006CF1E0(int arg);
};

extern "C" void __cdecl sub_006C6150(Obj*, Obj*, int);

void Mgr::sub_006CF1E0(int arg)
{
    Ent* p;
    Node* n;
    Obj* x;
    Obj* y;
    Vec* v;

    sub_006CEEF0();
    sub_006CF070();
    v = &A;
    sub_006CCF90(v);
    for (p = v->b; p != v->e; p++) {
        if (p->p) {
            p->p->flags |= 0x20;
        }
    }
    n = L1.sub_006F2450();
    while (n) {
        x = A.b[n->i12].p;
        y = A.b[n->i10].p;
        if (x && y && ((x->flags & 2) || (y->flags & 2))) {
            if (x->f18 >= y->f0c && x->f0c <= y->f18) {
                sub_006C6150(x, y, arg);
            }
        }
        n = L1.sub_006F2470(n);
    }
    n = L2.sub_006F2450();
    while (n) {
        x = A.b[n->i12].p;
        y = B.b[n->i10].p;
        if (x && y && (x->flags & 2)) {
            if (x->f18 >= y->f0c && x->f0c <= y->f18) {
                sub_006C6150(x, y, arg);
            }
        }
        n = L2.sub_006F2470(n);
    }
    for (p = v->b; p != A.e; p++) {
        if (p->p && (p->p->flags & 2)) {
            sub_006CDA40(p, (int)(p - v->b));
            p->p->flags &= 0xfd;
        }
    }
    for (p = B.b; p != B.e; p++) {
        if (p->p && (p->p->flags & 2)) {
            sub_006CDD70(p, (int)(p - B.b));
            p->p->flags &= 0xfd;
        }
    }
}

