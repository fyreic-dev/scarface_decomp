// Probe z2o: like z2a except the flag is set by an if/else on the != 1 test
// (comparison in a condition, not stored as a value).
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
    int m_Field18;           // +0x18
    float m_Frame;           // +0x1C
    float m_Start;           // +0x20
    float m_End;             // +0x24
    float m_Field28;         // +0x28
    bool m_Field2C;          // +0x2C
    int m_Field30;           // +0x30
    bool m_Field34;          // +0x34
    float m_Field38;         // +0x38
    int m_Field40;           // +0x40
    System** m_Systems;      // +0x44
    System** m_SystemsEnd;   // +0x48
};

void Ctrl::ResetAll()
{
    m_Mode = 0;
    if (m_Field34 != 1)
        m_Field18 = 1;
    else
        m_Field18 = 0;
    m_Start = 0;
    m_End = m_Field38;
    m_Field28 = 0;
    m_Frame = GetLength();
    m_Field2C = true;
    for (unsigned int i = 0; i < Count(); i++)
        m_Systems[i]->Reset();
    m_Field40 = 0;
}
