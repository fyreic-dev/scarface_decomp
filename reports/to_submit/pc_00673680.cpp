// bin: pc
// va: 0x00673680
// what: Sets the 3-bit field at bits 3-5 of the byte at +0x2C, then calls virtual 14.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_00673680 {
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
    void sub_00673680(unsigned char v);
    char pad[0x28];
    unsigned char m_Low : 3;
    unsigned char m_Mode : 3;
};
void Class_00673680::sub_00673680(unsigned char v) { m_Mode = v; vfunc_14(); }
