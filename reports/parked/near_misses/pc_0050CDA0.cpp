// bin: pc
// va: 0x0050CDA0
// verify: --match '??0AIStimulusTable@@'
// PARKED at 142/175 bytes (/G7; 53 of 55 instructions in place; 177 bytes built), research swarm study "destructors
// and constructors (T4)", 15 December 2026, re-checked for this archive the same day. AIStimulusTable's constructor.
// Left: the 12-byte header's two zero dwords: the game stores `[eax+4]`/`[eax+8]` from a fresh `xor ecx,ecx`, ours
// forms `lea edx,[eax+4]` for the memset form (177 bytes for 175).
// Exact difference (jumps whose targets only shift left out):
//   +0x8D game: (nothing)
//         ours: lea edx,[eax+4]
//   +0x8F game: mov [eax+4],ecx; mov [eax+8],ecx
//         ours: mov [edx],ecx; mov [edx+4],ecx
// Tried, do not repeat: plain int, float or __int64 zero stores join the zero register (EBX) and a2 loses EBX (117 ->
// 142 with the memset); `memset(&h->m_Field04, 0, 8)` gives the game's registers but the `lea`.
// Next: the header as a struct with its own inline constructor {0x29, 0, 0}.
// what: AIStimulusTable's constructor: builds the script object base from its two arguments, sets up its list (-1) and block (kind 8), sizes the list for the given count, keeps the count and makes its 12-byte header {0x29, 0, 0}.
// tool: Claude Opus 5.5

#include <string.h>

void operator delete(void* block) throw();

class ScriptObject
{
public:
    ScriptObject(int a1, int a2);       // 0x00444D00
    virtual ~ScriptObject();            // 0x00445550
};

// A list of pointers: {items, ?, count (short)}.
class Class_004C0260_and_004C03D0
{
public:
    Class_004C0260_and_004C03D0(int a1);
    ~Class_004C0260_and_004C03D0();
    void sub_004C0290();
    void sub_004C0380(int a1);
    void sub_0051EBA0();
    char** m_Items;                     // +0x00
    int m_Field04;                      // +0x04
    short m_Count;                      // +0x08
    char m_pad0A[0x6];
};

// The list at +0x20. Its destructor is written in the class (the frame calls the compiler's copy, 0x0050C750).
class Class_0050C750 : public Class_004C0260_and_004C03D0
{
public:
    Class_0050C750(int a1) : Class_004C0260_and_004C03D0(a1) {}
    ~Class_0050C750() { sub_004C0290(); }
};

// The block at +0x30: its destructor is written in the class (the frame calls the compiler's copy, 0x0050C7C0).
class Class_0050C7C0
{
public:
    Class_0050C7C0() : m_Data(0), m_Field04(-1), m_Field08(0), m_Field0A(0), m_Field0C(8), m_Field0E(0) {}
    ~Class_0050C7C0()
    {
        delete m_Data;
        m_Data = 0;
        m_Field08 = 0;
        m_Field0A = 0;
        m_Field0E = 0;
    }
    char* m_Data;                       // +0x00
    int m_Field04;                      // +0x04
    unsigned short m_Field08;           // +0x08
    unsigned short m_Field0A;           // +0x0A
    unsigned short m_Field0C;           // +0x0C
    unsigned short m_Field0E;           // +0x0E
};

struct Header                           // 12 bytes
{
    int m_Field00;
    float m_Field04;
    float m_Field08;
};

class AIStimulusTable : public ScriptObject
{
public:
    AIStimulusTable(int a1, int a2);
    virtual ~AIStimulusTable();
    char m_pad04[0x1C];
    Class_0050C750 m_Field20;           // +0x20
    Class_0050C7C0 m_Field30;           // +0x30
    int m_Field40;                      // +0x40
    Header* m_Field44;                  // +0x44
};

AIStimulusTable::AIStimulusTable(int a1, int a2) : ScriptObject(a1, a2), m_Field20(-1), m_Field40(0)
{
    m_Field20.sub_004C0380(a2);
    m_Field20.sub_0051EBA0();
    m_Field30.m_Field04 = a2;
    Header* header = new Header;
    header->m_Field00 = 0x29;
    memset(&header->m_Field04, 0, 8);
    m_Field44 = header;
}
