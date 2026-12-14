// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/MemStream.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MemStream::vfunc_03 (0x004979B0, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether any of the given mask bits is set in the flags at +0x10 (bit 2 counted as always set); false when the state at +0x04 is 4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004979B0.cpp --va 0x004979B0 --bin pc --match 'vfunc_03@MemStream@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004979B0
// what: Says whether any of the given mask bits is set in the flags at +0x10 (bit 2 counted as always set); false when the state at +0x04 is 4.
// how: twin
// unit: same source as xb 0x000756F0 (xb_000756F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class MemStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual bool vfunc_03(unsigned int mask);
    int m_Field04;               // +0x04
    char m_pad08[0x08];
    unsigned int m_Field10;      // +0x10
};

bool MemStream::vfunc_03(unsigned int mask)
{
    if (m_Field04 == 4) {
        return false;
    }
    return ((m_Field10 | 4) & mask) != 0;
}

// ============================================================================
// [VERIFIED] MemStream::vfunc_05 (0x004979E0, 50 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores a new value and sets a status code, returning false if the value exceeds the stored maximum.
// ============================================================================
// bin: pc
// va: 0x004979E0
// what: Stores a new value and sets a status code, returning false if the value exceeds the stored maximum.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004979E0.cpp --va 0x004979E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@MemStream@@|vfunc_05@MemStream@' --size 50

// unit: byte twin of xb 0x00075420 (sub_00075420): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_004979E0 (0x00075420, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_004979E0 {
  public:
    bool sub_004979E0(int arg0);
    char m_pad00[0x4]; /* off 0x0 */
    int m_Field04;     /* off 0x4 */
    int m_Field08;     /* off 0x8 */
    char m_pad0C[0x8]; /* off 0xC */
    int m_Field14;     /* off 0x14 */
};

bool Class_004979E0::sub_004979E0(int arg0) {
    int value;

    value = m_Field08;
    m_Field14 = arg0;
    if ((unsigned int)arg0 > (unsigned int)m_Field08) {
        m_Field04 = 5;
        return false;
    }
    m_Field04 = ((arg0 != value) - 1) & 2;
    return true;
}

// ============================================================================
// [VERIFIED] MemStream::vfunc_01 (0x00497A20, 118 B)
// By: xRostro | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads bytes from the memory stream into a buffer, stopping at the end of its data, and returns whether all of them were read.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00497A20.cpp --va 0x00497A20 --bin pc --match 'sub_00497A20' --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
// bin: pc
// va: 0x00497A20
// tool: Claude Opus 5.5
// The read side of sub_00497AA0 (which writes into the buffer).
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int n);

struct Stream
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual bool v03(int a) = 0;
    bool sub_00497A20(unsigned int n, char* dst);
    int m_Field04;          // state: 0, 2 at the end of the data, 3 on failure
    int m_Field08;          // size of the data
    char* m_Field0C;        // the buffer
    int m_Field10;
    int m_Field14;          // read/write position
};

bool Stream::sub_00497A20(unsigned int n, char* dst)
{
    if (n == 0) return true;
    if (!v03(2)) {
        m_Field04 = 3;
        return false;
    }
    bool ok = true;
    unsigned int cnt = n;
    if (n + m_Field14 > (unsigned int)m_Field08) {
        ok = false;
        cnt = (unsigned int)m_Field08 - m_Field14;
    }
    memcpy(dst, m_Field0C + m_Field14, cnt);
    m_Field14 += cnt;
    m_Field04 = ok ? 0 : 2;
    return ok;
}

// ============================================================================
// [VERIFIED] MemStream::vfunc_02 (0x00497AA0, 124 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies bytes into the stream buffer, truncating at capacity and updating the state, and returns whether all bytes fit.
// ============================================================================
// bin: pc
// va: 0x00497AA0
// what: Copies bytes into the stream buffer, truncating at capacity and updating the state, and returns whether all bytes fit.
// how: read
// tool: claude-haiku
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int n);

struct Stream
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual bool v03(int a) = 0;
    bool sub_00497AA0(unsigned int n, char* src);
    int m_Field04;
    int m_Field08;
    char* m_Field0C;
    int m_Field10;
    int m_Field14;
};

bool Stream::sub_00497AA0(unsigned int n, char* src)
{
    if (n == 0) return true;
    if (!v03(1)) {
        m_Field04 = 3;
        return false;
    }
    bool ok = true;
    unsigned int cnt = n;
    if (n + m_Field14 > (unsigned int)m_Field08) {
        ok = false;
        cnt = (unsigned int)m_Field08 - m_Field14;
    }
    memcpy(m_Field0C + m_Field14, src, cnt);
    m_Field14 += cnt;
    m_Field04 = (m_Field14 == m_Field08) ? 2 : 0;
    return ok;
}

// ============================================================================
// [VERIFIED] MemStream::vfunc_00 (0x00497B20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MemStream::vfunc_00 (0x00497B20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00497980(void);
extern "C" void __cdecl sub_0043CE70(int);

class MemStream
{
public:
    virtual MemStream* vfunc_00(int a1);
};

MemStream* MemStream::vfunc_00(int a1)
{
    sub_00497980();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MemStream::vfunc_08 (0x00498940, 82 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes a one-byte string length capped by the input limit, followed by that many characters when the length is nonzero.
// ============================================================================
// bin: pc
// va: 0x00498940
// what: Writes a one-byte string length capped by the input limit, followed by that many characters when the length is nonzero.
// tool: gpt-6.1-sol
// how: read

extern "C" unsigned __cdecl strlen(const char*);
class Obj_00498940 {
public:
    virtual void vt0();
    virtual void vt1();
    virtual void vt2(int a, void* b);
    void sub_00498940(char* volatile s, int n);
};

void Obj_00498940::sub_00498940(char* volatile s, int n) {
    char* orig = s;
    int len;
    if (orig) {
        len=strlen(orig);
    }else len=0;
    if (len > n) len = n;
    *(unsigned char*)&s = (unsigned char)len;
    this->vt2(1, (void*)&s);
    if (len) this->vt2(len, orig);
}

// ============================================================================
// [VERIFIED] MemStream::vfunc_07 (0x004989A0, 52 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads a string: a length byte, then that many characters, then terminates it.
// ============================================================================
// bin: pc
// va: 0x004989A0
// what: Reads a string: a length byte, then that many characters, then terminates it.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004989A0.cpp --va 0x004989A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@MemStream@@|vfunc_07@MemStream@' --size 52

class Class_004989A0 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int, int);
    void sub_004989A0(int arg0);
};

void Class_004989A0::sub_004989A0(int arg0) {
    unsigned char value;

    vfunc_01(1, (int)(&value));
    vfunc_01((unsigned char)value, arg0);
    *(bool *)((char *)(unsigned char)value + arg0) = false;
}

