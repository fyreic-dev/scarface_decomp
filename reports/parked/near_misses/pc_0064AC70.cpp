// MATCHED 15 December 2026, waiting to be recorded: the research swarm (T9) closed it: the unit is built without /EHsc
// (`--flags '/O2 /Ot /Oy /G7 /Gd /GR /Zp4'`) and the frame needs a 24-byte struct local of which two fields are used.
// This file can go once the registry has it.
// PARKED at 1332/1340 bytes (/G7), Claude Opus 5.5, writer run 10 (2026-12-11).
// Everything matches but the order of two instructions before the first CheckDeviceFormat-style call
// (vfunc_10, slot +0x28): the game loads the interface's vtable before storing the width copy
// (local_28[6] = local_28[0]); ours stores first. Help found: the display-mode buffer and the two size copies are
// one 40-byte local (copies at +0x18/+0x1C), and the call at +0x1E0 is a virtual call on `this`.
// Tried without gain: other orders of the two copies, the copy inside the call's argument list, a named struct,
// an 8-byte struct copy, a separate width local.
// bin: pc
// va: 0x0064AC70
// what: 
// tool: 

// sub_0064AC70 (PC 0x0064AC70, 1340 bytes)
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
    virtual void __stdcall vfunc_09(int);
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
    int sub_00657FB0(int);
};

struct Object10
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object11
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object12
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object13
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object14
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object15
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object16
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object17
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object18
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object19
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object2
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object20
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object21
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object22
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object3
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object4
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object5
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object6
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object7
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object8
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

struct Object9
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
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
};

extern "C" int __cdecl sub_0043CE00(int);

struct DeviceVirtuals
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
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();   // +0x1E0
};

class Class_0064AC70
{
public:
    bool sub_0064AC70();
    void sub_0064AB30();
    int m_Field00; // +0x00
    char m_pad04[0x218];
    int m_Field21C; // +0x21C
    char m_pad220[0x10];
    int m_Field230; // +0x230
    char m_pad234[0x1C];
    int m_Field250; // +0x250
    int m_Field254; // +0x254
    char m_pad258[0x78];
    int m_Field2D0; // +0x2D0
};

bool Class_0064AC70::sub_0064AC70()
{
    int local_28[10], r_eax, r_ebp, r_ebx, r_esi;

    r_eax = m_Field230;
    ((Object*)r_eax)->vfunc_09((int)(&local_28[0]));
    r_ebx = m_Field21C;
    r_ebp = *(int*)(r_ebx + 384);
    r_eax = local_28[1];
    r_esi = 0;
    local_28[7] = r_eax;
    r_eax = *(int*)(r_ebx + 12);
    local_28[6] = local_28[0];
    r_eax = ((Object*)r_eax)->vfunc_10(local_28[0], local_28[1], r_ebp, 0, 3, 21);
    if (!r_eax) {
        m_Field250 = 21;
        m_Field254 = -1;
        r_esi = 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object2*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 22);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 22;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object3*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 23);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 23;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object4*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 24);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 24;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object5*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 25);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 25;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object6*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 26);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 26;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object7*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 28);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 28;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object8*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 41);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 41;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object9*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 50);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 50;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object10*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 51);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 51;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object11*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 60);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 60;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object12*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 61);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 61;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object13*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 62);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 62;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object14*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 63);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 63;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object15*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 64);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 64;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object16*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 0x59565955);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 0x59565955;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object17*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 0x32595559);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 0x32595559;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object18*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 0x31545844);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 0x31545844;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object19*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 0x32545844);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 0x32545844;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object20*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 0x33545844);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 0x33545844;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_eax = *(int*)(r_ebx + 12);
    r_eax = ((Object21*)r_eax)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 0x34545844);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 0x34545844;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
        r_esi += 1;
    }
    r_ebx = *(int*)(r_ebx + 12);
    r_eax = ((Object22*)r_ebx)->vfunc_10(local_28[6], local_28[7], r_ebp, 0, 3, 0x35545844);
    if (!r_eax) {
        *(int*)((int)this + (r_esi * 4) + 592) = 0x35545844;
        *(int*)((int)this + (r_esi * 4) + 596) = -1;
    }
    int mem1 = sub_0043CE00(356);
    r_eax = mem1 ? (((Object*)mem1)->sub_00657FB0((int)this)) : 0;
    m_Field2D0 = r_eax;
    ((DeviceVirtuals*)this)->vfunc_120();
    sub_0064AB30();
    return true;
}
