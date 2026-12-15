// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/StateProp.cpp (13 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 13 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_13 (0x0069CF50, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the call on to slot 13 of the object at +0x98 and returns its answer; 0 when there is none.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069CF50.cpp --va 0x0069CF50 --bin pc --match 'vfunc_13@StateProp@prop@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0069CF50
// what: Passes the call on to slot 13 of the object at +0x98 and returns its answer; 0 when there is none.
// how: twin
// unit: same source as xb 0x00280A10 (xb_00280A10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

namespace pure3d {
namespace prop {

class Class_0069CF50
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual int vfunc_13();      // +0x34
};

class StateProp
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual int vfunc_13();
    char m_pad04[0x94];
    Class_0069CF50* m_Field98;   // +0x98
};

int StateProp::vfunc_13()
{
    if (m_Field98) {
        return m_Field98->vfunc_13();
    }
    return 0;
}

}
}

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_12 (0x0069CF70, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the pose on to the object at +0x98, when there is one.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069CF70.cpp --va 0x0069CF70 --bin pc --match '?SetPose@'
// bin: pc
// va: 0x0069CF70
// what: Passes the pose on to the object at +0x98, when there is one.
// tool: the portal's starter code, named by claude-fable-5-2

// pure3d::prop::StateProp::SetPose (PC 0x0069CF70, 23 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void SetPose(pure3d::Pose*)`). The argument and member types below are stand-ins read from
// this function's own instructions, not that declaration's.

struct Field98
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void SetPose(int);
};

namespace pure3d { namespace prop {

class StateProp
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void SetPose(int a1);
    char m_pad04[0x94];
    Field98* m_Field98; // +0x98
};

void StateProp::SetPose(int a1)
{
    if (m_Field98) {
        m_Field98->SetPose(a1);
        return;
    }
}

} }

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_10 (0x0069CF90, 219 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Processes display records and draws the linked object with a temporary transform.
// ============================================================================
// bin: pc
// va: 0x0069CF90
// what: Processes display records and draws the linked object with a temporary transform.
// how: read
// tool: gpt-6.1-sol
struct IA {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7(); virtual void m8(); virtual void m9();
    virtual void m10(void* a, void* b);
    virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17();
    virtual void m18(int a);
    virtual void m19(); virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24();
    virtual void m25(int a, void* b);
};
struct Rec { IA* o; int x; unsigned char f; unsigned char pad[3]; };
struct Rec2 { void* p0; void* p1; };
struct Blk { int d[16]; };
struct Manager{Blk*sub_0067E7E0();};
extern "C" Manager* DAT_00831690;
extern "C" IA** DAT_00831688;

struct Work;
extern "C" Work* __cdecl sub_0067BA30(void);
struct Work{void sub_0067C110(void*,void*,Blk*);};

struct S{void sub_0069CF90(void*,void*);};
void S::sub_0069CF90(void* a1, void* a2) {
char*self=(char*)this;
    for (int i = 0; i < *(short*)(self + 0x12a); ++i) {
        Rec* r = (Rec*)(self + 0x9c) + i;
        if (r->f & 2) r->o->m10(a1, a2);
    }
    Blk loc = *DAT_00831690->sub_0067E7E0();
    Work* b = sub_0067BA30();
    for (int j = 0; j < *(short*)(self + 0x128); ++j) {
        Rec2* q = (Rec2*)(self + 0xa8) + j;
        b->sub_0067C110(q->p0,q->p1,&loc);
    }
    (*DAT_00831688)->m25(0, self + 0x44);
    ((IA*)*(void**)(self + 0x98))->m10(a1, a2);
    (*DAT_00831688)->m18(0);
}

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_16 (0x0069D140, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069D140.cpp --va 0x0069D140 --bin pc --match 'vfunc_16@StateProp@prop@pure3d@@|vfunc_16@StateProp@prop@pure3d@'
// bin: pc
// va: 0x0069D140
// unit: byte twin of xb 0x00280C00 (pure3d::prop::StateProp::vfunc_16): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::prop::StateProp::vfunc_16 (Proto 0x0023C200), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::prop::StateProp::vfunc_16 (Proto 0x00280C00, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field98
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
};

namespace pure3d { namespace prop {

class StateProp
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    void sub_006ACFA0();
    char m_pad04[0x94];
    Field98* m_Field98; // +0x98
};

void StateProp::vfunc_16()
{
    m_Field98->vfunc_16();
    sub_006ACFA0();
}

} }

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_17 (0x0069D7C0, 11 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::prop::StateProp::vfunc_17 (Proto 0x0023C530), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::prop::StateProp::vfunc_17 (Proto 0x0069D7C0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field98
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
};

namespace pure3d { namespace prop {

class StateProp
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    char m_pad04[0x94];
    Field98* m_Field98; // +0x98
};

void StateProp::vfunc_17()
{
    m_Field98->vfunc_17();
}

} }

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_18 (0x0069D7D0, 11 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::prop::StateProp::vfunc_18 (Proto 0x0023C540), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::prop::StateProp::vfunc_18 (Proto 0x0069D7D0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field98
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
};

namespace pure3d { namespace prop {

class StateProp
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    char m_pad04[0x94];
    Field98* m_Field98; // +0x98
};

void StateProp::vfunc_18()
{
    m_Field98->vfunc_18();
}

} }

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_09 (0x0069D7E0, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069D7E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069D7E0.cpp --va 0x0069D7E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@StateProp@prop@pure3d@@|vfunc_09@StateProp@prop@pure3d@' --size 34

// unit: byte twin of xb 0x00281250 (pure3d::prop::StateProp::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::prop::StateProp::vfunc_09 (Proto 0x0023C550), which was matched first;
// its addresses and names were swapped for this function's.

// pure3d::prop::StateProp::vfunc_09 (Proto 0x00281250, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field98
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual bool vfunc_09();
};

namespace pure3d { namespace prop {

class StateProp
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
    virtual void vfunc_08();
    virtual int vfunc_09();
    char m_pad04[0x94];
    Field98* m_Field98; // +0x98
    char m_pad9C[0x8C];
    unsigned short m_Field128; // +0x128
};

int StateProp::vfunc_09()
{
    if (!m_Field128 && m_Field98->vfunc_09()) {
        return 1;
    }
    return 0;
}

} }

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_05 (0x0069D8C0, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069D8C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069D8C0.cpp --va 0x0069D8C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@StateProp@prop@pure3d@@|vfunc_05@StateProp@prop@pure3d@' --size 34

// unit: byte twin of xb 0x00281330 (pure3d::prop::StateProp::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// pure3d::prop::StateProp::vfunc_05 (0x00281330, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0069D660(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {
namespace prop {

class StateProp {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int StateProp::vfunc_05() {
    int value;

    value = sub_006E97D0(304);
    if (value) {
        return ((Object *)value)->sub_0069D660((int)this);
    }
    return 0;
}

} // namespace prop
} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_14 (0x0069D8F0, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Refreshes the supplied object and caches two of its fields.
// ============================================================================
// bin: pc
// va: 0x0069D8F0
// what: Refreshes the supplied object and caches two of its fields.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0069D8F0.cpp --va 0x0069D8F0 --bin pc --match sub_0069D8F0@Obj
struct V{int x,y,z;void operator=(const V&o){x=o.x;y=o.y;z=o.z;}};struct Data{V a,b;void operator=(const Data&o){a=o.a;b=o.b;}};struct Q{int x,y,z,w;void operator=(const Q&o){x=o.x;y=o.y;z=o.z;w=o.w;}};
struct Source{virtual void vf0();virtual void vf1();virtual void vf2();virtual void vf3();virtual void vf4();virtual void vf5();virtual void vf6();virtual void vf7();virtual void vf8();virtual void vf9();virtual void vf10();virtual void vf11();virtual void vf12();virtual void vf13();virtual void vf14();char pad[12];Data data;Q q;};
struct Obj{char pad[0x10];Data data;Q q;char gap[0x60];Source*p;void sub_0069D8F0();};
void Obj::sub_0069D8F0(){p->vf14();data=p->data;q=p->q;}

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_15 (0x0069D950, 50 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Swaps in a new held object, releasing the old one, and notifies a sub-object of the change.
// ============================================================================
// bin: pc
// va: 0x0069D950
// what: Swaps in a new held object, releasing the old one, and notifies a sub-object of the change.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069D950.cpp --va 0x0069D950 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@StateProp@prop@pure3d@@|vfunc_15@StateProp@prop@pure3d@' --size 50

extern "C" void _ReadWriteBarrier(void);

struct Field98_0069D950 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15(int);
};

struct Object_0069D950 {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_0069D950 {
  public:
    void sub_0069D950(int arg0);
    char m_pad00[0xC];           /* off 0x0 */
    int m_Field0C;               /* off 0xC */
    char m_pad10[0x88];          /* off 0x10 */
    Field98_0069D950 *m_Field98; /* off 0x98 */
};

void Class_0069D950::sub_0069D950(int arg0) {
    int value;

    if (arg0) {
        ((Object_0069D950 *)arg0)->vfunc_00();
    }
    value = m_Field0C;
    if (value) {
        ((Object_0069D950 *)value)->vfunc_01();
    }
    m_Field0C = arg0;
    _ReadWriteBarrier();
    m_Field98->vfunc_15(arg0);
}

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_03 (0x0069DEE0, 30 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::frontend::Text::vfunc_03 (Proto 0x00206FC0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::prop::StateProp::vfunc_03 (Proto 0x0069DEE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_0069D810(void);

namespace pure3d { namespace prop {

class StateProp
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual StateProp* vfunc_03(int a1);
};

StateProp* StateProp::vfunc_03(int a1)
{
    sub_0069D810();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

} }

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_08 (0x0069DF00, 697 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates active entries, removes finished pairs, advances timed frame transitions, and updates or removes completed child animations.
// ============================================================================
// bin: pc
// va: 0x0069DF00
// what: Updates active entries, removes finished pairs, advances timed frame transitions, and updates or removes completed child animations.
// tool: gpt-6-astra
// how: read

struct Queue;
struct Obj { virtual void vf0();virtual void release();virtual void vf2();virtual void vf3();virtual void vf4();virtual void vf5();virtual void vf6();virtual void vf7();virtual void update(float,unsigned char);virtual void vf9();virtual void vf10();virtual void vf11();virtual void vf12();virtual void vf13();virtual void vf14();virtual void vf15();virtual void vf16();virtual void vf17();virtual void vf18();virtual void vf19();virtual void vf20();virtual void vf21();virtual void vf22();virtual void vf23();virtual unsigned char finished(); char pad[0x44];Queue* queue; };
struct Queue {char pad[8];unsigned char count;char pad1[15];unsigned char* indices;char pad2[8];Obj** objects;void sub_00693FE0(unsigned char);};
struct Entry {Obj* obj;int id;unsigned char flags;char pad[3];};
struct Pair {int a,b;};
struct Event {unsigned char type;char pad[3];int next;float time;};
struct Frame {char pad[12];Event* event;};
struct Frames {char pad[20];Frame** items;};
struct Manager {unsigned char sub_0067C290(int,int);};
extern "C" {Manager* sub_0067BA30();extern float DAT_0076B4B4,DAT_0076B4A0,DAT_0076B4C0;}
struct Root {
 char pad[0x3c];int state;float time;char pad1[0x40];Obj* obj;unsigned char enabled;char pad2[11];Frames* frames;Obj* child;
 union {Entry entries[11];struct {char paddingPairs[12];Pair pairs[16];};};
 short countPairs,countEntries;
 void sub_0069DF00(float,unsigned char);void sub_0069D550(Obj*,int);void sub_0069D990();void sub_0069DC30();void sub_0069D160(Frame*,float,float);void sub_0069DCB0(Frame*,float,float);
};
void Root::sub_0069DF00(float arg0, unsigned char arg1) {
    for (int i = 0; i < countEntries; ++i) {
        Entry& value = entries[i];
        if (value.flags & 4)
            sub_0069D550(value.obj, value.id);
        if (value.flags & 1)
            value.obj->update(arg0, arg1);
    }

    Manager* ptr = sub_0067BA30();
    int count = 0;
    for (int i = 0; i < countPairs; ++i) {
        Pair& value = pairs[i];
        if (!ptr->sub_0067C290(value.a, value.b))
            ++count;
        else if (count > 0)
            pairs[i - count] = value;
    }
    if (count)
        countPairs -= count;

    // Preserve the required volatile load without a pointer cast.
    volatile float& value = arg0;
    float value0 = time;
    time += value * DAT_0076B4B4;
    if (state == -1) {
        obj->update(arg0, arg1);
        if (arg1 == 1 && obj->finished() == 1) {
            if (obj) {
                obj->release();
                obj = 0;
            }
            state = 0;
            time = 0;
            sub_0069D990();
            if (enabled == 1)
                sub_0069DC30();
        }
    } else {
        Frame* value1 = frames->items[state];
        Event* value2 = value1->event;
        unsigned char value3 = 0;
        while (value2->type == 1) {
            if (!(value2->time >= value0 && value2->time < time))
                break;
            if (enabled == 1)
                sub_0069D160(value1, value0, value2->time);
            if (state == value2->next) {
                union {float f;unsigned u;} value;
                value.f = value2->time;
                value.u &= 0x7fffffff;
                if (value.f <= DAT_0076B4A0)
                    break;
            }
            state = value2->next;
            value1 = frames->items[state];
            time -= value2->time;
            value3 = 1;
            value0 = 0;
            arg0 = time * DAT_0076B4C0;
            if (enabled == 1)
                sub_0069DC30();
        }
        if (value3 == 1)
            sub_0069D990();
        if (enabled == 1)
            sub_0069D160(value1, value0, time);
        sub_0069DCB0(value1, value0, time);

        Obj* value4 = child;
        Queue* value5 = value4->queue;
        if (value5->count || arg1)
            value4->update(arg0, arg1);
        unsigned count = value5->count;
        while (count) {
            --count;
            unsigned char index = (unsigned char)count;
            if (value5->objects[value5->indices[index]]->finished())
                value5->sub_00693FE0(value5->indices[index]);
        }
    }
}

// ============================================================================
// [VERIFIED] pure3d::prop::StateProp::vfunc_11 (0x0069E220, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069E220.cpp --va 0x0069E220 --bin pc --match 'vfunc_11@StateProp@prop@pure3d@@|vfunc_11@StateProp@prop@pure3d@'
// bin: pc
// va: 0x0069E220
// unit: byte twin of xb 0x00281C60 (pure3d::prop::StateProp::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::prop::StateProp::vfunc_11 (Proto 0x0023D260), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::prop::StateProp::vfunc_11 (Proto 0x00281C60, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0069E1C0(int);

namespace pure3d { namespace prop {

class StateProp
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
    virtual void vfunc_08(int, int);
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
};

void StateProp::vfunc_11()
{
    sub_0069E1C0(0);
    vfunc_08(0, 0);
}

} }

