// bin: pc
// va: 0x005E5760
// verify: --match '?vfunc_63@PauseMenuPageSerialize@@'
// PARKED at 80/155 bytes (/G7; 54 of 57 instructions in place; 150 bytes built), research swarm study "calls and
// jumps (T5)", 15 December 2026, re-checked for this archive the same day. PauseMenuPageSerialize::vfunc_63 (--match
// 'vfunc_63').
// Left: the entry test kept as a value in the game (`cmp [edx+ecx*4],1; sete al; test al,al; je`), folded into `jne`
// here: 5 bytes shorter, so everything after +0x50 shifts.
// Exact difference (jumps whose targets only shift left out):
//   +0x50 game: sete al; test al,al; je 0x6c
//         ours: jne 0x67
//   (9 jump(s) whose targets only shift)
// Tried, do not repeat: an inline member returning `== 1`, if/return true/false, `?:`, a bool local inside the
// helper, `== true`, `!= 0`, `(bool)` casts, an IsSet() on the entry struct through a reference getter, a nested
// inline CanSave (not expanded: 13); probe p16: none of six helper spellings keeps the `sete`; self = this (this
// pass): no change.
// what: Unless 0x4F06B0 or 0x5E14B0's +0xA0 flag says not now, asks the menu item list at +0x68 for its current item and, when the item says yes (0x401260) and the game is in mode 11 with that item's entry set and neither 0x40 flag of 0x80AC04's +0x44/+0x48 on, calls 0x4F0D30 and hands the item's index to the menu (0x485790 with 4).
// tool: claude (T5 swarm thread)

// PauseMenuPageSerialize::vfunc_63 (PC 0x005E5760, 155 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Item_005E5760
{
    bool sub_00401260();
    char m_pad00[8];
    int m_Field08; // +0x08
};

struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual Item_005E5760* vfunc_07();
};

struct Menu_00485790
{
    void sub_00485790(int a1, int a2);
};

struct Mode_004F1010
{
    void sub_004F0D30();
    char m_pad00[0x10];
    int m_Field10; // +0x10
};

struct State_005E14B0
{
    char m_pad00[0xA0];
    bool m_FieldA0; // +0xA0
};

struct Flags_0080AC04
{
    char m_pad00[0x44];
    unsigned char m_Field44; // +0x44
    char m_pad45[3];
    unsigned char m_Field48; // +0x48
};

struct Entry_005E5760
{
    int m_Field00;
    int m_Field04;
    int m_Field08;
};

extern "C" Flags_0080AC04* DAT_0080AC04;
extern "C" Menu_00485790* __cdecl sub_00484EA0(void);
extern "C" bool __cdecl sub_004F06B0(void);
extern "C" Mode_004F1010* __cdecl sub_004F1010(void);
extern "C" State_005E14B0* __cdecl sub_005E14B0(void);

class PauseMenuPageSerialize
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
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    bool IsEntrySet(int index) { return m_Field7C[index].m_Field00 == 1; }
    char m_pad04[0x64];
    Field68* m_Field68; // +0x68
    char m_pad6C[0x10];
    Entry_005E5760* m_Field7C; // +0x7C
};

void PauseMenuPageSerialize::vfunc_63()
{
    if (sub_004F06B0())
        return;
    if (sub_005E14B0()->m_FieldA0)
        return;
    if (!m_Field68)
        return;
    Item_005E5760* item = m_Field68->vfunc_07();
    Menu_00485790* menu = sub_00484EA0();
    bool allowed = sub_004F1010()->m_Field10 == 11 && IsEntrySet(item->m_Field08)
        && !(DAT_0080AC04->m_Field48 & 0x40) && !(DAT_0080AC04->m_Field44 & 0x40);
    if (item->sub_00401260() && allowed) {
        sub_004F1010()->sub_004F0D30();
        menu->sub_00485790(4, item->m_Field08);
    }
}
