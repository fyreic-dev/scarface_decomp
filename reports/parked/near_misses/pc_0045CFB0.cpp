// bin: pc
// va: 0x0045CFB0
// PARKED at 343/392 bytes (/G6; 120 of 139 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Class_0045CFB0 (a float compare against 0x72F994).
// Left: the frame: 0x10 in the game, 0xC here (one 4-byte local fewer), so every stack offset differs; and a float
// compare: the game keeps the value with `fst [esp+0x10]; fcomp [0x72F994]` and reloads it, ours calls first and
// keeps it on the x87 stack. These are /G6 numbers; under /G7, the unit's row, it is 243/392 with 121 of 139
// instructions.
// Exact difference (jumps whose targets only shift left out):
//   +0x0 game: sub esp,0x10
//        ours: sub esp,0xc
//   +0x12 game: mov [esp+0x10],eax
//         ours: mov [esp+0x14],eax
//   +0x3A game: mov [esp+0x14],eax
//         ours: mov [esp+0x10],eax
//   (12 more place(s) like these)
// Tried, do not repeat: the permuter's best (400 tries, 264 -> 343; this file).
// Next: a named float local for the compared value (it takes the missing slot).
// what:
// tool: Claude Opus 5.5 (research swarm, T0), through the permuter

// sub_0045CFB0 (PC 0x0045CFB0, 392 bytes)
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
    virtual int vfunc_14(int);
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(int);
    virtual void vfunc_18(int);
    virtual void vfunc_19(int, int);
    virtual float vfunc_20();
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
    virtual int vfunc_100(int);
    int sub_0045B110(int, int, int);
};

static float DAT_0072F994;    // file-local: the game's instruction order needs it
static int DAT_00831684;    // file-local: the game's instruction order needs it
static int DAT_00831688;    // file-local: the game's instruction order needs it
extern "C" int __cdecl sub_00461AD0(void);

class Class_0045CFB0
{
public:
    void sub_0045CFB0();
};

void Class_0045CFB0::sub_0045CFB0()
{
    int local_10, local_4, local_8, local_C, r_eax, r_ebp, r_ebx, r_edi, r_esi, t5;
    float t18;

    r_ebp = (int)this;
    local_8 = (int)this;
    r_eax = sub_00461AD0();
    local_10 = r_eax;
    r_eax = *(int*)(r_ebp + 48);
    r_esi = *(int*)(r_eax + 396);
    if (r_esi) {
        r_eax = ((Object*)DAT_00831684)->vfunc_100(267);
        local_C = r_eax;
        ((Object*)r_eax)->vfunc_12();
        do {
            r_eax = *(int*)(r_esi + 80);
            r_edi = *(int*)r_eax;
            r_ebx = r_esi + 8;
            t5 = r_eax;
            r_eax = local_10;
            r_eax = ((Object*)r_ebp)->sub_0045B110(r_eax, t5, r_ebx);
            if ((unsigned char)r_eax) {
                ((Object*)*(int*)DAT_00831688)->vfunc_17(0);
                r_eax = DAT_00831688;
                ((Object*)*(int*)r_eax)->vfunc_19(0, r_ebx);
                ((Object*)r_edi)->vfunc_08();
                ((Object*)*(int*)DAT_00831688)->vfunc_18(0);
            }
            r_esi = *(int*)r_esi;
        } while (r_esi);
        ((Object*)local_C)->vfunc_13();
    }
    r_eax = sub_00461AD0();
    r_ebp = *(int*)(*(unsigned long*)(r_ebp + 48) + 408);
    local_C = r_eax;
    if (r_ebp) {
        r_eax = ((Object*)DAT_00831684)->vfunc_100(267);
        local_4 = r_eax;
        ((Object*)r_eax)->vfunc_12();
        do {
            r_esi = *(int*)(r_ebp + 80);
            r_eax = local_C;
            r_edi = *(int*)r_esi;
            r_ebx = r_ebp + 8;
            r_eax = ((Object*)local_8)->sub_0045B110(r_eax, r_esi, r_ebx);
            if ((unsigned char)r_eax) {
                t18 = ((Object*)*(int*)(r_ebp + 84))->vfunc_20();
                local_10 = (int)t18;
                if (!(DAT_0072F994 < t18)) {
                    local_10 = 0;
                }
                ((Object*)*(int*)r_esi)->vfunc_14(local_10);
                r_eax = DAT_00831688;
                ((Object*)*(int*)r_eax)->vfunc_17(0);
                r_eax = DAT_00831688;
                ((Object*)*(int*)r_eax)->vfunc_19(0, r_ebx);
                ((Object*)r_edi)->vfunc_08();
                ((Object*)*(int*)DAT_00831688)->vfunc_18(0);
                r_eax = ((Object*)*(int*)r_esi)->vfunc_14(0);
            }
            r_ebp = *(int*)r_ebp;
        } while (r_ebp);
        ((Object*)local_4)->vfunc_13();
        return;
    }
}
