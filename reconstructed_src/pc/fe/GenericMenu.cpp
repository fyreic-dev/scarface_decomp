// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/GenericMenu.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericMenu::vfunc_00 (0x005C4A30, 66 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C4A30
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C4A30.cpp --va 0x005C4A30 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@GenericMenu@@|vfunc_00@GenericMenu@' --size 66

// unit: same source as xb 0x001973F0 (GenericMenu::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_005C4A30_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
};

struct Unk_005C4A30_3 {
    virtual void vfunc_00(int);
};

struct Unk_005C4A30 {
    char pad_00[0x04];      /* off 0x00 */
    Unk_005C4A30_2 **unk04; /* off 0x04 */
    Unk_005C4A30_2 **unk08; /* off 0x08 */
    char pad_0C[0x0C];      /* off 0x0C */
    Unk_005C4A30_3 *unk18;  /* off 0x18 */
    char pad_1C[0x04];      /* off 0x1C */
    bool unk20;             /* off 0x20 */
};

class GenericMenu {
  public:
    virtual void vfunc_00(int a1);
};

void GenericMenu::vfunc_00(int arg0) {
    Unk_005C4A30 *self = (Unk_005C4A30 *)this;
    Unk_005C4A30_2 **ptr = self->unk04;
    Unk_005C4A30_2 **end = self->unk08;

    for (; ptr != end; ++ptr) {
        Unk_005C4A30_2 *cur = *ptr;
        if (cur) {
            cur->vfunc_04(arg0);
        }
    }
    if (self->unk20) {
        Unk_005C4A30_3 *obj = self->unk18;
        if (obj) {
            obj->vfunc_00(arg0);
        }
    }
}

// ============================================================================
// [VERIFIED] GenericMenu::vfunc_05 (0x005C4A80, 10 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericMenu::vfunc_05 (Proto 0x0016FC80), which was matched first;
// its addresses and names were swapped for this function's.
// GenericMenu::vfunc_05 (Proto 0x005C4A80, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericMenu
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    int m_Field04; // +0x04
    char m_pad08[0xC];
    int m_Field14; // +0x14
};

int GenericMenu::vfunc_05()
{
    return *(int*)(m_Field04 + (m_Field14 * 4));
}

// ============================================================================
// [VERIFIED] GenericMenu::vfunc_06 (0x005C5020, 140 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets an enable flag, activates the selected item or deactivates all items and updates a linked object's color and optional callback.
// ============================================================================
// bin: pc
// va: 0x005C5020
// what: Sets an enable flag, activates the selected item or deactivates all items and updates a linked object's color and optional callback.
// tool: gpt-6.1-sol
// how: read

extern "C" void _ReadWriteBarrier();
extern "C" int DAT_007D5988;
extern "C" int DAT_007D5990;
struct Elem {virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;};
struct Obj2 {
virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void v18()=0;
virtual void v19()=0;
virtual void v20()=0;
virtual void v21()=0;
virtual void v22()=0;
virtual void v23()=0;
virtual void v24()=0;
virtual void v25()=0;
virtual void v26()=0;
virtual void v27()=0;
virtual void v28()=0;
virtual void v29()=0;
virtual void v30()=0;
virtual void v31(unsigned,unsigned,unsigned)=0;
};
struct Sub18 {virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void v3()=0;};
struct Ctl {
char p0[4];Elem**begin;Elem**end;char p1[0x14-0xc];int idx;Sub18*p18;Obj2* volatile p1c;bool flag;
void sub_005C5020(bool);
};
void Ctl::sub_005C5020(bool b) {
flag=b;
if(b)begin[idx]->v1();
else for(int i=0;i<end-begin;++i)begin[i]->v2();
if(p1c!=0) {
int* color=b?&DAT_007D5988:&DAT_007D5990;
unsigned x=*color;
if(p1c) {
p1c->v31(x>>16,x>>8,x);
if(p18)p18->v3();
}
}
}

// ============================================================================
// [VERIFIED] GenericMenu::vfunc_01 (0x005C5DF0, 98 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Deactivates the current menu item, steps back to the previous flagged item (wrapping around) and activates it.
// ============================================================================
// bin: pc
// va: 0x005C5DF0
// what: Deactivates the current menu item, steps back to the previous flagged item (wrapping around) and activates it.
// tool: Claude Opus 5.5 (compiler study cs3, alias)
// verify: --match 'vfunc_01@GenericMenu@@'
// The search is the inline sub_005C4BB0 (also out of line at 0x005C4BB0), its result assigned straight to m_Current:
// cl 13.10 then reads m_Current from memory at each test inside it (cmp edx,[esi+14h]). Assigned to a local first,
// m_Current is kept in a register instead.

class MenuItem
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();        // +0x04 activate
    virtual void vfunc_02();        // +0x08 deactivate
    bool m_Field04;                 // +0x04
    bool m_Field05;                 // +0x05
};

template <class T>
struct Vector_005C4BB0
{
    T* m_First;
    T* m_Last;
    T* m_End;
    T& operator[](int i) { return m_First[i]; }
    int size() const { return m_Last - m_First; }
};

static inline void Step(int& index, bool forward, int count)
{
    if (forward)
        index++;
    else
        index--;
    if (index < 0)
        index = count - 1;
    index %= count;
}

class GenericMenu
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    int sub_005C4BB0(bool forward)
    {
        int count = m_Items.size();
        int index = m_Current;
        Step(index, forward, count);
        if (index != m_Current) {
            do {
                MenuItem* item = m_Items[index];
                if (item->m_Field05 || item->m_Field04)
                    break;
                Step(index, forward, count);
            } while (index != m_Current);
        }
        return index;
    }
    Vector_005C4BB0<MenuItem*> m_Items;   // +0x04
    char m_pad10[0x4];
    int m_Current;                  // +0x14
};

void GenericMenu::vfunc_01()
{
    m_Items[m_Current]->vfunc_02();
    m_Current = sub_005C4BB0(false);
    m_Items[m_Current]->vfunc_01();
}

// ============================================================================
// [VERIFIED] GenericMenu::vfunc_02 (0x005C5E60, 98 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Deactivates the current item, cycles to the next flagged item or back to the current one and activates the selected item.
// ============================================================================
// bin: pc
// va: 0x005C5E60
// what: Deactivates the current item, cycles to the next flagged item or back to the current one and activates the selected item.
// tool: gpt-6.1-sol
// how: read

class Item_005C5E60 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char b4;
    char b5;
};

class Ring_005C5E60 {
public:
    char pad00[4];
    Item_005C5E60** m_4;
    Item_005C5E60** m_8;
    char pad0C[8];
    volatile int m_14;
    void sub_005C5E60();
};

void Ring_005C5E60::sub_005C5E60()
{
    m_4[m_14]->v2();
    int count = (int)(m_8 - m_4);
    int index = m_14 + 1;
    if (index < 0) {
        index = count - 1;
    }
    index = index % count;
    if (index != m_14) {
        Item_005C5E60** ptr = *(Item_005C5E60** volatile*)&m_4;
        do {
            Item_005C5E60* value = ptr[index];
            if (value->b5 != 0) {
                break;
            }
            if (value->b4 != 0) {
                break;
            }
            index = index + 1;
            if (index < 0) {
                index = count - 1;
            }
            index = index % count;
        } while (index != m_14);
    }
    const_cast<int&>(m_14) = index;
    (*(Item_005C5E60** volatile*)&m_4)[index]->v1();
}

