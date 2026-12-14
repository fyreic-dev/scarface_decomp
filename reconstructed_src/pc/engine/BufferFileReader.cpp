// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BufferFileReader.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::BufferFileReader::vfunc_05 (0x00645D70, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::BufferFileReader::vfunc_05 (Proto 0x001F9310), which was matched first;
// its addresses and names were swapped for this function's.
// fight::BufferFileReader::vfunc_05 (Proto 0x00645D70, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace fight {

class BufferFileReader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
    int m_Field20; // +0x20
};

int BufferFileReader::vfunc_05()
{
    return m_Field20 + m_Field1C;
}

}

// ============================================================================
// [VERIFIED] fight::BufferFileReader::vfunc_06 (0x00645D80, 13 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00645D80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00645D80.cpp --va 0x00645D80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@BufferFileReader@fight@@|vfunc_06@BufferFileReader@fight@' --size 13

// fight::BufferFileReader::vfunc_06 (Proto 0x00645D80, 13 bytes)

namespace fight {

class BufferFileReader {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06(int a1);
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
    int m_Field20; // +0x20
};

int BufferFileReader::vfunc_06(int arg0) {
    int result;

    result = arg0 - m_Field20;
    m_Field1C = result;
    return result;
}

} // namespace fight

// ============================================================================
// [VERIFIED] fight::BufferFileReader::vfunc_08 (0x00645D90, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns whether slot 5 gives a value at or past the field at +0x24 (unsigned).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00645D90.cpp --va 0x00645D90 --bin pc --match 'vfunc_08@BufferFileReader@fight'
// bin: pc
// va: 0x00645D90
// what: Returns whether slot 5 gives a value at or past the field at +0x24 (unsigned).
// how: twin
// unit: byte twin of xb 0x0023B940 (xb_0023B940): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

namespace fight {

class BufferFileReader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual unsigned int vfunc_05();   // +0x14
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual bool vfunc_08();
    char m_pad04[0x20];
    unsigned int m_Field24;      // +0x24
};

bool BufferFileReader::vfunc_08()
{
    return vfunc_05() >= m_Field24;
}

}

// ============================================================================
// [VERIFIED] fight::BufferFileReader::vfunc_03 (0x00647FE0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::BufferFileReader::vfunc_03 (0x00647FE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00647E20(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace fight {

class BufferFileReader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual BufferFileReader* vfunc_03(int a1);
};

BufferFileReader* BufferFileReader::vfunc_03(int a1)
{
    sub_00647E20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] fight::BufferFileReader::vfunc_07 (0x00648000, 33 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00648000
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00648000.cpp --va 0x00648000 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@BufferFileReader@fight@@|vfunc_07@BufferFileReader@fight@' --size 33

// Same machine code as fight::BufferFileReader::vfunc_07 (0x0023DA40), which was matched first;
// its addresses and names were swapped for this function's.
// fight::BufferFileReader::vfunc_07 (0x00648000, 33 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace fight {

class BufferFileReader {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual bool vfunc_07();
    void sub_00647E90();
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0x4];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

bool BufferFileReader::vfunc_07() {
    bool result;

    if ((unsigned int)m_Field1C >= (unsigned int)m_Field18) {
        sub_00647E90();
    }
    result = *(bool *)(m_Field1C + m_Field10);
    m_Field1C = m_Field1C + 1;
    return result;
}

} // namespace fight

