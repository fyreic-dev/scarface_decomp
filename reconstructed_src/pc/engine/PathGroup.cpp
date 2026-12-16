// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PathGroup.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PathGroup::vfunc_00 (0x0051F090, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PathGroup::vfunc_00 (0x0051F090, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823B54[];

class PathGroup
{
public:
    virtual void* vfunc_00();
};

void* PathGroup::vfunc_00()
{
    return DAT_00823B54;
}

// ============================================================================
// [VERIFIED] PathGroup::vfunc_13 (0x0051F0A0, 399 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds a table of qualifying entry runs and initializes a lookup array sized from the largest run.
// ============================================================================
// bin: pc
// va: 0x0051F0A0
// what: Builds a table of qualifying entry runs and initializes a lookup array sized from the largest run.
// tool: gpt-6.3-astra
// how: read

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007BE840[];
extern "C" char DAT_007BF710[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);
extern "C" void* __cdecl sub_006DC390(int, unsigned);

struct Cls_0051F0A0 {
    char pad00[0x30];
    int* m30;
    char pad34[4];
    short m38;
    char pad3a[0xa];
    unsigned m44;
    unsigned m48;
    unsigned m4c;
    char pad50[4];
    unsigned short* m54;
    unsigned short* m58;
    unsigned short* m5c;
    char pad60[4];
    unsigned char m64;
    int sub_0051EF90(int);
    int sub_0051ED80(int);
    void sub_0051F0A0();
};

struct Pk { unsigned short lo, hi; };

void Cls_0051F0A0::sub_0051F0A0() {
    int maxv = 0;
    int cnt = 0;
    int n = m38;
    int i = 0;
    if (n > 0) {
        do {
            int p = m30[(short)i];
            if (sub_007027CC(p, 0, (int)DAT_007B8C70, (int)DAT_007BE840, 0) == 0) {
                if (sub_007027CC(p, 0, (int)DAT_007B8C70, (int)DAT_007BF710, 0) != 0) {
                    int r = this->sub_0051EF90(i);
                    if (r > maxv) maxv = r;
                    i += r - 1;
                    cnt++;
                }
            }
            i++;
        } while (i < n);
    }
    if (cnt > 0) {
        m44 = (unsigned)sub_006DC390(11, cnt * 4);
        if (m44) {
            m48 = m44;
            m4c = m44 + cnt * 4;
        } else {
            m48 = 0;
            m4c = 0;
        }
        i = 0;
        do {
            int p = m30[(short)i];
            if (sub_007027CC(p, 0, (int)DAT_007B8C70, (int)DAT_007BF710, 0) != 0) {
                int r = this->sub_0051EF90(i);
                Pk pk;
                pk.lo = i;
                pk.hi = (unsigned short)r;
                unsigned packed = *(unsigned*)&pk;
                unsigned cur = m48;
                if (cur < m4c) {
                    m48 = cur + 4;
                    if (cur != 0) *(unsigned*)cur = packed;
                }
                i += r - 1;
            }
            i++;
        } while (i < n);
    }
    m64 = (unsigned char)(maxv > 1 ? maxv : 1);
    unsigned capacity=m64;unsigned short* a;
    if(capacity!=0){
        unsigned sz=capacity*2;
        a=m54=(unsigned short*)sub_006DC390(11,sz);
        if(a) {m5c=a+capacity; goto allocated;}
    }else {m54=0;}
    a=0; m5c=0;
allocated:
    *(unsigned short* volatile*)&m58=a;
    for (int j = 0; j < *(volatile unsigned char*)&m64; ++j) {
        unsigned short w = (unsigned short)this->sub_0051ED80(j);
        unsigned short* cur = m58;
        if (cur < m5c) {
            m58 = cur + 1;
            if (cur != 0) *(unsigned short*)cur = w;
        }
    }

}

// ============================================================================
// [VERIFIED] PathGroup::vfunc_01 (0x0051F260, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PathGroup::vfunc_01 (0x0051F260, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0051F280(void);
extern "C" void __cdecl sub_0043CE70(int);

class PathGroup
{
public:
    virtual void vfunc_00();
    virtual PathGroup* vfunc_01(int a1);
};

PathGroup* PathGroup::vfunc_01(int a1)
{
    sub_0051F280();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

