// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/CompositeDrawable.cpp (13 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 13 of 16 functions matched (81.25%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_13 (0x006936A0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CompositeDrawable::vfunc_13 (Proto 0x002A56A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CompositeDrawable::vfunc_13 (Proto 0x006936A0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class CompositeDrawable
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
    char m_pad04[0x3C];
    int m_Field40; // +0x40
};

int CompositeDrawable::vfunc_13()
{
    return m_Field40;
}

}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_09 (0x00693920, 105 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether the composite is ready: every active element's slot 9 when it has elements, else both its controllers' slot 24.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00693920.cpp --va 0x00693920 --bin pc --match 'vfunc_09@CompositeDrawable' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00693920
// what: Says whether the composite is ready: every active element's slot 9 when it has elements, else both its controllers' slot 24.
// how: twin
// unit: same source as xb 0x00276520 (xb_00276520): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
};
}

namespace pure3d {

class Pose;

// What a composite's elements are (pure3d::DrawableContainer and its kinds; slots as used here).
class DrawableContainer : public core::IRefCount
{
public:
    virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05();
    virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08();
    virtual bool vfunc_09();                 // +0x24
    virtual void vfunc_10();
    virtual void vfunc_11();                 // +0x2C
    virtual void vfunc_12(Pose* pose);       // +0x30
    virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(void* a);          // +0x3C
    virtual void vfunc_16();                 // +0x40
    virtual void vfunc_17(void* a);          // +0x44
    virtual void vfunc_18(void* a);          // +0x48
    virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(void* a);          // +0x58
    virtual void vfunc_23(void* a);          // +0x5C
    char m_pad04[0x34];
    unsigned char m_Flag0 : 1;               // +0x38
};

// A controller a composite keeps (the pose and visibility ones; slots as used here).
class FrameController : public core::IRefCount
{
public:
    virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05();
    virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09();
    virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13();
    virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17();
    virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(); virtual void vfunc_23();
    virtual bool vfunc_24();                 // +0x60
    virtual void vfunc_25();                 // +0x64
};

class PoseAnimationController : public FrameController
{
public:
    void sub_00286CF0(Pose* pose);
};

class CompositeDrawable
{
public:
    // One element: the drawable and what is read after it (no type information).
    struct Struct_002776F0
    {
        DrawableContainer* m_Drawable;   // +0x00
        unsigned short m_Field04;        // +0x04
        unsigned char m_Visible : 1;     // +0x06
    };
    // The element list as the composite draws it (pure3d::CompositeDrawable::ActivePrimitiveList).
    class ActivePrimitiveList : public core::IRefCount
    {
    public:
        void sub_00276310();
        // Its elements (no type information).
        struct Struct_00277330
        {
            unsigned short Count() const { return m_End - m_Begin; }
            Struct_002776F0* m_Begin;
            Struct_002776F0* m_End;
        };
        char m_pad04[0x04];
        unsigned char m_ActiveCount;      // +0x08
        char m_pad09[0x0F];
        unsigned char* m_Active;          // +0x18: the active elements, by index
        char m_pad1C[0x08];
        Struct_00277330 m_Array;          // +0x24
    };
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08();
    virtual bool vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12(Pose* pose);
    virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(core::IRefCount* a);
    virtual void vfunc_16();
    virtual void vfunc_17(void* a);
    virtual void vfunc_18(void* a);
    virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(void* a);
    virtual void vfunc_23(void* a);
    virtual void vfunc_24(void* a);
    int m_Field04;                        // +0x04
    int m_Field08;                        // +0x08
    core::IRefCount* m_Field0C;           // +0x0C
    char m_pad10[0x28];
    unsigned char m_Flag0 : 1;            // +0x38
    char m_pad39[0x07];
    Pose* m_Pose;                         // +0x40
    ActivePrimitiveList* m_Elements;      // +0x44
    int m_Field48;                        // +0x48
    PoseAnimationController* m_PoseController;   // +0x4C
    FrameController* m_VisibilityController;     // +0x50
};

bool CompositeDrawable::vfunc_09()
{
    if (m_Elements)
    {
        unsigned int count = m_Elements->m_ActiveCount;
        for (unsigned int i = 0; i < count; i++)
        {
            if (!m_Elements->m_Array.m_Begin[m_Elements->m_Active[(unsigned short)i]].m_Drawable->vfunc_09())
                return false;
        }
    }
    else
    {
        if (m_PoseController && !m_PoseController->vfunc_24())
            return false;
        if (m_VisibilityController && !m_VisibilityController->vfunc_24())
            return false;
    }
    return true;
}

}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_10 (0x00693990, 283 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes missing state and draws entries with optional changes to the rendering context.
// ============================================================================
// bin: pc
// va: 0x00693990
// what: Initializes missing state and draws entries with optional changes to the rendering context.
// how: read
// tool: gpt-6.1-sol
struct Obj {
virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void reset(int);
virtual void f7();
virtual void init(int,int);
virtual void f9();
virtual void draw(int,int);
virtual void f11();
virtual void f12();
virtual void f13();
virtual void f14();
virtual void f15();
virtual void f16();
virtual void f17();
virtual void f18();
virtual void f19();
virtual void f20();
virtual void f21();
virtual void f22();
virtual void f23();
virtual void f24();
virtual int kind();
 bool sub_004DCDB0();
};
struct Matrix { float data[16]; };
struct State: Obj { char pad4[8]; int count; Matrix* matrices; };
struct Render {
virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11();
virtual void f12();
virtual void f13();
virtual void f14();
virtual void f15();
virtual void f16();
virtual void f17();
virtual void pop(int);
virtual void f19();
virtual void f20();
virtual void f21();
virtual void f22();
virtual void f23();
virtual void f24();
virtual void push(int,Matrix*);
};
extern "C" Render** DAT_00831688;
struct Entry { Obj* obj; unsigned short index; unsigned char flags,pad; };
struct Meta { char pad0[8]; unsigned char count; char pad9[15]; unsigned char* order; char pad1C[8]; Entry* entries; };
struct Self { char pad0[60]; int count; State* state; Meta* meta; int pad48; Obj* a; Obj* b; void sub_00693990(int,int); };
void Self::sub_00693990(int x,int y) {
 if(!state)return;
 count=state->count;
 if(a && !a->sub_004DCDB0()) { a->init(0,1); state->reset(0); }
 if(b && !b->sub_004DCDB0()) b->init(0,1);
 unsigned short n=meta->count;
 if(n>0) {
  int i=0;
  int remaining=n;
  do {
   Entry* e=&meta->entries[meta->order[i]];
   if(e->flags&1) {
    Obj* o=e->obj;
    if(o->kind()!=2 && o->kind()!=64) {
     (*DAT_00831688)->push(0,&state->matrices[e->index]);
     o->draw(x,y);
     (*DAT_00831688)->pop(0);
    } else o->draw(x,y);
   }
   ++i;
  } while(--remaining);
 }
}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_23 (0x00693AB0, 102 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: If enabled and given a nonzero value, passes it to each active linked object in the list.
// ============================================================================
// bin: pc
// va: 0x00693AB0
// what: If enabled and given a nonzero value, passes it to each active linked object in the list.
// tool: claude-haiku
class Obj {
public:
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {}
    virtual void vf(int) {}
};

class Class_00693AB0
{
public:
    void sub_00693AB0(int arg);
};

void Class_00693AB0::sub_00693AB0(int arg)
{
    char* self = (char*)this;
    if (arg == 0)
        return;
    if (self[0x38] & 1) {
        unsigned short n = *(unsigned char*)(*(char**)(self + 0x44) + 8);
        for (unsigned short i = 0; i < n; i++) {
            char* p = *(char**)(self + 0x44);
            unsigned int idx = ((unsigned char*)*(char**)(p + 0x18))[i];
            char* e = (char*)*(char**)(p + 0x24) + idx * 8;
            if (e[6] & 1) {
                char* o = *(char**)e;
                if (o[0x38] & 1) {
                    ((Obj*)o)->vf(arg);
                }
            }
        }
    }
}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_24 (0x00693B20, 134 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sends the given value to every item in each linked group held by this object's list.
// ============================================================================
// bin: pc
// va: 0x00693B20
// what: Sends the given value to every item in each linked group held by this object's list.
// tool: claude-haiku
struct sub_00693B20_I
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(int a1);
};

class sub_00693B20_Obj
{
public:
    void sub_00693B20(int a1);
    char pad[0x44];
    char* m44;
};

void sub_00693B20_Obj::sub_00693B20(int a1)
{
    unsigned short n = *(unsigned char*)(*(char**)((char*)this + 0x44) + 8);
    if (n == 0)
        return;
    for (unsigned short j = 0; j < n; j++)
    {
        char* a = *(char**)((char*)this + 0x44);
        unsigned int idx = ((unsigned char*)*(char**)(a + 0x18))[j];
        char* E = *(char**)(*(char**)(a + 0x24) + idx * 8);
        int cnt = (*(int*)(E + 0x48) - *(int*)(E + 0x44)) >> 4;
        for (int k = 0; k < cnt; k++)
        {
            sub_00693B20_I* x = *(sub_00693B20_I**)(*(char**)(E + 0x44) + k * 16);
            x->v10(a1);
        }
    }
}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_11 (0x00693BB0, 97 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes the composite's active element list and calls slot 11 of each active element, then slot 25 of its pose and visibility controllers.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00693BB0.cpp --va 0x00693BB0 --bin pc --match 'vfunc_11@CompositeDrawable' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00693BB0
// what: Refreshes the composite's active element list and calls slot 11 of each active element, then slot 25 of its pose and visibility controllers.
// how: twin
// unit: same source as xb 0x002767B0 (xb_002767B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
};
}

namespace pure3d {

class Pose;

// What a composite's elements are (pure3d::DrawableContainer and its kinds; slots as used here).
class DrawableContainer : public core::IRefCount
{
public:
    virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05();
    virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08();
    virtual bool vfunc_09();                 // +0x24
    virtual void vfunc_10();
    virtual void vfunc_11();                 // +0x2C
    virtual void vfunc_12(Pose* pose);       // +0x30
    virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(void* a);          // +0x3C
    virtual void vfunc_16();                 // +0x40
    virtual void vfunc_17(void* a);          // +0x44
    virtual void vfunc_18(void* a);          // +0x48
    virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(void* a);          // +0x58
    virtual void vfunc_23(void* a);          // +0x5C
    char m_pad04[0x34];
    unsigned char m_Flag0 : 1;               // +0x38
};

// A controller a composite keeps (the pose and visibility ones; slots as used here).
class FrameController : public core::IRefCount
{
public:
    virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05();
    virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09();
    virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13();
    virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17();
    virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(); virtual void vfunc_23();
    virtual bool vfunc_24();                 // +0x60
    virtual void vfunc_25();                 // +0x64
};

class PoseAnimationController : public FrameController
{
public:
    void sub_00286CF0(Pose* pose);
};

class CompositeDrawable
{
public:
    // One element: the drawable and what is read after it (no type information).
    struct Struct_002776F0
    {
        DrawableContainer* m_Drawable;   // +0x00
        unsigned short m_Field04;        // +0x04
        unsigned char m_Visible : 1;     // +0x06
    };
    // The element list as the composite draws it (pure3d::CompositeDrawable::ActivePrimitiveList).
    class ActivePrimitiveList : public core::IRefCount
    {
    public:
        void sub_00693700();
        // Its elements (no type information).
        struct Struct_00277330
        {
            unsigned short Count() const { return m_End - m_Begin; }
            Struct_002776F0* m_Begin;
            Struct_002776F0* m_End;
        };
        char m_pad04[0x04];
        unsigned char m_ActiveCount;      // +0x08
        char m_pad09[0x0F];
        unsigned char* m_Active;          // +0x18: the active elements, by index
        char m_pad1C[0x08];
        Struct_00277330 m_Array;          // +0x24
    };
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08();
    virtual bool vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12(Pose* pose);
    virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(core::IRefCount* a);
    virtual void vfunc_16();
    virtual void vfunc_17(void* a);
    virtual void vfunc_18(void* a);
    virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(void* a);
    virtual void vfunc_23(void* a);
    virtual void vfunc_24(void* a);
    int m_Field04;                        // +0x04
    int m_Field08;                        // +0x08
    core::IRefCount* m_Field0C;           // +0x0C
    char m_pad10[0x28];
    unsigned char m_Flag0 : 1;            // +0x38
    char m_pad39[0x07];
    Pose* m_Pose;                         // +0x40
    ActivePrimitiveList* m_Elements;      // +0x44
    int m_Field48;                        // +0x48
    PoseAnimationController* m_PoseController;   // +0x4C
    FrameController* m_VisibilityController;     // +0x50
};

void CompositeDrawable::vfunc_11()
{
    if (m_Elements)
    {
        m_Elements->sub_00693700();
        unsigned short count = m_Elements->m_ActiveCount;
        for (unsigned short i = 0; i < count; i++)
            m_Elements->m_Array.m_Begin[m_Elements->m_Active[i]].m_Drawable->vfunc_11();
    }
    if (m_PoseController)
        m_PoseController->vfunc_25();
    if (m_VisibilityController)
        m_VisibilityController->vfunc_25();
}

}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_15 (0x00693D80, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Replaces a retained object reference and notifies each listed entry of the new pointer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00693D80.cpp --va 0x00693D80 --bin pc --match sub_00693D80@Obj_00693D80
// bin: pc
// what: Replaces a retained object reference and notifies each listed entry of the new pointer.
// va: 0x00693D80
// tool: gpt-6.1-sol
// how: read

class IElem_00693D80
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(void* p);
};

struct Entry { IElem_00693D80* ptr; int data; };
struct Vec {
 Entry *begin,*end;
 unsigned short size() { return (unsigned short)(end-begin); }
};
struct List_00693D80 {
 char pad[0x24];
 Vec vec;
};

class Obj_00693D80
{
public:
    char m_pad00[0x0C];
    IElem_00693D80* m_0c;
    char m_pad10[0x44 - 0x10];
    List_00693D80* m_44;
    void sub_00693D80(void* p);
};

void Obj_00693D80::sub_00693D80(void* p)
{
    if (p != 0)
        ((IElem_00693D80*)p)->v00();
    if (m_0c != 0)
        m_0c->v01();
    m_0c = (IElem_00693D80*)p;
    List_00693D80** pl = &m_44;
    unsigned short count = (*pl)->vec.size();
    for (unsigned short i = 0; i < count; i++)
    {
        IElem_00693D80* e = (*pl)->vec.begin[i].ptr;
        e->v15(p);
    }
}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_16 (0x00693DE0, 74 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Drops what the composite keeps at +0x0C, then calls slot 16 of each of its elements.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00693DE0.cpp --va 0x00693DE0 --bin pc --match 'vfunc_16@CompositeDrawable' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00693DE0
// what: Drops what the composite keeps at +0x0C, then calls slot 16 of each of its elements.
// how: twin
// unit: same source as xb 0x002769E0 (xb_002769E0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
};
}

namespace pure3d {

class Pose;

// What a composite's elements are (pure3d::DrawableContainer and its kinds; slots as used here).
class DrawableContainer : public core::IRefCount
{
public:
    virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05();
    virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08();
    virtual bool vfunc_09();                 // +0x24
    virtual void vfunc_10();
    virtual void vfunc_11();                 // +0x2C
    virtual void vfunc_12(Pose* pose);       // +0x30
    virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(void* a);          // +0x3C
    virtual void vfunc_16();                 // +0x40
    virtual void vfunc_17(void* a);          // +0x44
    virtual void vfunc_18(void* a);          // +0x48
    virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(void* a);          // +0x58
    virtual void vfunc_23(void* a);          // +0x5C
    char m_pad04[0x34];
    unsigned char m_Flag0 : 1;               // +0x38
};

// A controller a composite keeps (the pose and visibility ones; slots as used here).
class FrameController : public core::IRefCount
{
public:
    virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05();
    virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09();
    virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13();
    virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17();
    virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(); virtual void vfunc_23();
    virtual bool vfunc_24();                 // +0x60
    virtual void vfunc_25();                 // +0x64
};

class PoseAnimationController : public FrameController
{
public:
    void sub_00286CF0(Pose* pose);
};

class CompositeDrawable
{
public:
    // One element: the drawable and what is read after it (no type information).
    struct Struct_002776F0
    {
        DrawableContainer* m_Drawable;   // +0x00
        unsigned short m_Field04;        // +0x04
        unsigned char m_Visible : 1;     // +0x06
    };
    // The element list as the composite draws it (pure3d::CompositeDrawable::ActivePrimitiveList).
    class ActivePrimitiveList : public core::IRefCount
    {
    public:
        void sub_00276310();
        // Its elements (no type information).
        struct Struct_00277330
        {
            unsigned short Count() const { return m_End - m_Begin; }
            Struct_002776F0* m_Begin;
            Struct_002776F0* m_End;
        };
        char m_pad04[0x04];
        unsigned char m_ActiveCount;      // +0x08
        char m_pad09[0x0F];
        unsigned char* m_Active;          // +0x18: the active elements, by index
        char m_pad1C[0x08];
        Struct_00277330 m_Array;          // +0x24
    };
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08();
    virtual bool vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12(Pose* pose);
    virtual void vfunc_13(); virtual void vfunc_14();
    virtual void vfunc_15(core::IRefCount* a);
    virtual void vfunc_16();
    virtual void vfunc_17(void* a);
    virtual void vfunc_18(void* a);
    virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21();
    virtual void vfunc_22(void* a);
    virtual void vfunc_23(void* a);
    virtual void vfunc_24(void* a);
    int m_Field04;                        // +0x04
    int m_Field08;                        // +0x08
    core::IRefCount* m_Field0C;           // +0x0C
    char m_pad10[0x28];
    unsigned char m_Flag0 : 1;            // +0x38
    char m_pad39[0x07];
    Pose* m_Pose;                         // +0x40
    ActivePrimitiveList* m_Elements;      // +0x44
    int m_Field48;                        // +0x48
    PoseAnimationController* m_PoseController;   // +0x4C
    FrameController* m_VisibilityController;     // +0x50
};

void CompositeDrawable::vfunc_16()
{
    if (m_Field0C)
    {
        m_Field0C->vfunc_01();
        m_Field0C = 0;
    }
    unsigned short count = m_Elements->m_Array.Count();
    for (unsigned short i = 0; i < count; i++)
        m_Elements->m_Array.m_Begin[i].m_Drawable->vfunc_16();
}

}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_17 (0x00693E30, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00693E30
// tool: the portal's starter code (no AI), from the starter fixes in #280

// sub_00693E30 (PC 0x00693E30, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_17(int);
};

class Class_00693E30
{
public:
    void sub_00693E30(int a1);
    char m_pad00[0x44];
    int m_Field44; // +0x44
};

void Class_00693E30::sub_00693E30(int a1)
{
    int r_ebx, r_edi, r_esi, t2;

    r_esi = m_Field44;
    r_edi = 0;
    if ((unsigned int)((unsigned short)((*(int*)(r_esi + 40) - *(int*)(r_esi + 36)) >> 3)) > (unsigned int)0) {
        r_ebx = a1;
        do {
            ((Object*)*(int*)(*(int*)(r_esi + 36) + (((unsigned short)((unsigned short)r_edi)) * 8)))->vfunc_17(r_ebx);
            t2 = *(int*)(r_esi + 40) - *(int*)(r_esi + 36);
            r_edi += 1;
        } while (r_edi < ((unsigned short)((unsigned short)(t2 >> 3))));
    }
}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_18 (0x00693E80, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00693E80
// tool: the portal's starter code (no AI), from the starter fixes in #280

// sub_00693E80 (PC 0x00693E80, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_18(int);
};

class Class_00693E80
{
public:
    void sub_00693E80(int a1);
    char m_pad00[0x44];
    int m_Field44; // +0x44
};

void Class_00693E80::sub_00693E80(int a1)
{
    int r_ebx, r_edi, r_esi, t2;

    r_esi = m_Field44;
    r_edi = 0;
    if ((unsigned int)((unsigned short)((*(int*)(r_esi + 40) - *(int*)(r_esi + 36)) >> 3)) > (unsigned int)0) {
        r_ebx = a1;
        do {
            ((Object*)*(int*)(*(int*)(r_esi + 36) + (((unsigned short)((unsigned short)r_edi)) * 8)))->vfunc_18(r_ebx);
            t2 = *(int*)(r_esi + 40) - *(int*)(r_esi + 36);
            r_edi += 1;
        } while (r_edi < ((unsigned short)((unsigned short)(t2 >> 3))));
    }
}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_22 (0x00693ED0, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00693ED0
// tool: the portal's starter code (no AI), from the starter fixes in #280

// sub_00693ED0 (PC 0x00693ED0, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22(int);
};

class Class_00693ED0
{
public:
    void sub_00693ED0(int a1);
    char m_pad00[0x44];
    int m_Field44; // +0x44
};

void Class_00693ED0::sub_00693ED0(int a1)
{
    int r_ebx, r_edi, r_esi, t2;

    r_esi = m_Field44;
    r_edi = 0;
    if ((unsigned int)((unsigned short)((*(int*)(r_esi + 40) - *(int*)(r_esi + 36)) >> 3)) > (unsigned int)0) {
        r_ebx = a1;
        do {
            ((Object*)*(int*)(*(int*)(r_esi + 36) + (((unsigned short)((unsigned short)r_edi)) * 8)))->vfunc_22(r_ebx);
            t2 = *(int*)(r_esi + 40) - *(int*)(r_esi + 36);
            r_edi += 1;
        } while (r_edi < ((unsigned short)((unsigned short)(t2 >> 3))));
    }
}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_03 (0x006943D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CompositeDrawable::vfunc_03 (0x006943D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00694040(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class CompositeDrawable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual CompositeDrawable* vfunc_03(int a1);
};

CompositeDrawable* CompositeDrawable::vfunc_03(int a1)
{
    sub_00694040();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::CompositeDrawable::vfunc_05 (0x00694A50, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CompositeDrawable::vfunc_05 (0x002776D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CompositeDrawable::vfunc_05 (0x00694A50, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00694910(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class CompositeDrawable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int CompositeDrawable::vfunc_05()
{
    int t1;

    t1 = sub_006E97D0(84);
    if (t1) {
        return ((Object*)t1)->sub_00694910((int)this);
    }
    return 0;
}

}

