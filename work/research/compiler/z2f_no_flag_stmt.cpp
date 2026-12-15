// Probe z2f: like z2a except the flag statement is removed (control).
struct Base
{
    virtual void vfunc_00();
    virtual float GetLength();
};

struct System
{
    virtual void Reset();
};

struct Ctrl : Base
{
    void ResetAll();
    unsigned int Count() const { return m_SystemsEnd - m_Systems; }
    int m_Mode;              // +0x14
    int m_Frame;             // (padding shifted; probe only)
    float m_FrameF;          // +0x1C in the real shape
    float m_Start;           // +0x20
    float m_End;             // +0x24
    float m_Field28;         // +0x28
    bool m_Field2C;          // +0x2C
    int m_Field30;           // +0x30
    float m_Field38;         // +0x38
    int m_Field40;           // +0x40
    System** m_Systems;      // +0x44
    System** m_SystemsEnd;   // +0x48
};

void Ctrl::ResetAll()
{
    m_Mode = 0;
    m_Start = 0;
    m_End = m_Field38;
    m_Field28 = 0;
    m_FrameF = GetLength();
    m_Field2C = true;
    for (unsigned int i = 0; i < Count(); i++)
        m_Systems[i]->Reset();
    m_Field40 = 0;
}
