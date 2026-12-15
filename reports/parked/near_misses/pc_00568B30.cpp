// bin: pc
// va: 0x00568B30
// PARKED at 342/408 bytes (/G7; 128 of 130 instructions in place), research swarm study "order and registers (T6)",
// 15 December 2026, re-checked for this archive the same day. Class_00568B30: swaps the object at +0x208
// (Release/AddRef) and updates its state.
// Left: a `?:` tail layout: the game places `jmp; xor edi,edi` of the null arm at +0x5F, ours at +0xA4 (merged into
// the later arm).
// Exact difference (jumps whose targets only shift left out):
//   +0x5F game: jmp 0x63; xor edi,edi
//         ours: (nothing)
//   +0xA4 game: (nothing)
//         ours: jmp 0xa8; xor edi,edi
//   (4 jump(s) whose targets only shift)
// Tried, do not repeat: (T6) autosteer: the +0x208 store through a pointer (this file: 331 -> 342), self = this and
// the other stores (331); (T1) doctor --apply (budget 12).
// what:
// tool: Claude Opus 5.5 (research swarm, T6)

// sub_00568B30 (PC 0x00568B30, 408 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field204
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
    virtual void vfunc_19();
    virtual void vfunc_20(int);
    void sub_0069ED30(int);
};

struct Field214
{
    void sub_006608C0();
};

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
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26(int, int, int);
    int sub_0069EB50();
};

int __cdecl sub_006E97D0(int);
int __cdecl sub_006E97E0(int, int);

class Class_006E9810
{
public:
    static void* operator new(unsigned int n) { return (void*)sub_006E97D0(n); }
    static void operator delete(void* p);
};

class Class_006754C0 : public Class_006E9810
{
public:
    Class_006754C0();
    char m_pad00[0x100];
};

class Class_00568B30
{
public:
    bool sub_00568B30(int a1);
    char m_pad00[0xB4];
    int m_FieldB4; // +0xB4
    char m_padB8[0x148];
    int m_Field200; // +0x200
    Field204* m_Field204; // +0x204
    int m_Field208; // +0x208
    char m_pad20C[0x8];
    Field214 m_Field214; // +0x214
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

bool Class_00568B30::sub_00568B30(int a1)
{
    int r_edi, t2, t4, t12, t14, t21, t25;
    Field204* t7;
    Field204* t15;
    Field204* t23;

    r_edi = a1;
    if (!a1) goto L_182;
    ((Object*)r_edi)->vfunc_00();
    t2 = m_Field200;
    if (m_Field200) {
        ((Object*)t2)->vfunc_01();
    }
    m_Field200 = r_edi;
    int mem1 = sub_006E97E0(176, 10);
    r_edi = mem1 ? (((Object*)mem1)->sub_0069EB50()) : 0;
    if (r_edi) {
        ((Object*)r_edi)->vfunc_00();
    }
    t7 = m_Field204;
    if (m_Field204) {
        ((Object*)(int)t7)->vfunc_01();
    }
    m_Field204 = (Field204*)r_edi;
    r_edi = (int)(new Class_006754C0());
    if (r_edi) {
        ((Object*)r_edi)->vfunc_00();
    }
    t12 = m_Field208;
    if (m_Field208) {
        ((Object*)t12)->vfunc_01();
    }
    int* slot208 = &m_Field208;
    *slot208 = r_edi;
    t14 = m_Field200;
    if (m_Field200) {
        t15 = m_Field204;
        if (!m_Field204) goto L_143;
        if (!r_edi) goto L_143;
        ((Object*)(int)t15)->vfunc_26(t14, 0, 0);
        m_Field204->sub_0069ED30(m_Field208);
        m_Field204->vfunc_18(2);
        m_Field204->vfunc_20(1);
        m_Field214.sub_006608C0();
        m_FieldB4 |= 64;
        return true;
    }
L_143:
    Release_01(*(Object**)&(m_Field200));
    Release_01(*(Object**)&(m_Field204));
    Release_01(*(Object**)&(m_Field208));
L_182:
    return false;
}
