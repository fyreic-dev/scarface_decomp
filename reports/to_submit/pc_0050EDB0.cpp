// bin: pc
// va: 0x0050EDB0
// what: Stores the result of virtual 36 in flag bit 1 of the byte at +0x37, then calls virtual 37.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class AIActionTreeCreatingTask {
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
    virtual bool vfunc_36();
    virtual void vfunc_37();
    char pad[0x33];
    unsigned char m_b0 : 1;
    unsigned char m_b1 : 1;
};
void AIActionTreeCreatingTask::vfunc_30() { m_b1 = vfunc_36(); vfunc_37(); }
