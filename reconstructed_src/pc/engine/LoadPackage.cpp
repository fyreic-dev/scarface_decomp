// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LoadPackage.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LoadPackage::vfunc_04 (0x005DC900, 262 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Applies a load package's settings: decides whether an undecided pocket is a D-zone or an A-zone from
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005DC900.cpp --va 0x005DC900 --bin pc --match 'sub_005DC900@'
// bin: pc
// va: 0x005DC900
// what: Applies a load package's settings: decides whether an undecided pocket is a D-zone or an A-zone from
// what: its slot name, then finds or makes its stream package and registers itself as the package's client.
// tool: Claude Opus 5.5
// Written from SPEC-026 (docs/cleanroom) and the game's own code.

#define _DLL
#include <string.h>

class StreamClient;

class StreamPackage
{
public:
    void SetClient(StreamClient* client, void* data)
    {
        m_Client = client;
        m_ClientData = data;
    }
    void SetConditional() { m_Flags |= 0x10; }
    void* m_Vtable;
    StreamClient* m_Client;             // +0x04
    void* m_ClientData;                 // +0x08
    char m_Pad0C[0x18];
    unsigned char m_Flags;              // +0x24 (bit 4: conditional)
};

StreamPackage* __cdecl sub_004B6EE0(const char* name, int kind);       // find a stream package
StreamPackage* __cdecl sub_004B6C90(const char* name, StreamClient* client);
StreamPackage* __cdecl sub_004B72C0(const char* name, int kind, StreamClient* client, void* data, int a5,
                                    bool pocket, bool a7);

extern "C" bool DAT_0082A2C8;           // applying changes on a global prerequisite

class __declspec(novtable) GameGroup
{
public:
    virtual ~GameGroup();
    void sub_004422E0(bool onInit);     // apply changes
    const char* sub_00673C00() const;   // the name
    char m_Pad04[0x3C];
};

// The interface the stream packages call back through.
class StreamClient
{
public:
    virtual void vfunc_00();
};

class LoadPackage : public GameGroup, public StreamClient
{
public:
    enum Type { SUB_ZONE = 1, CONDITIONAL_SUB_ZONE = 2, A_ZONE = 4, D_ZONE = 8, POCKET = 12, SUB_ZONE_MASK = 3 };

    virtual ~LoadPackage();
    virtual void vfunc_00();
    void sub_005DC900(bool onInit);
    static bool IsApplyingGlobalPrerequisite() { return DAT_0082A2C8; }

protected:
    char* m_SlotName;                   // +0x44
private:
    void* m_Templates;                  // +0x48
    StreamPackage* m_StreamPackage;     // +0x4C
    Type m_Type : 6;                    // +0x50
    bool m_DataSetUp : 1;               // +0x54
    bool m_Sleeping : 1;
protected:
    bool m_Active;                      // +0x55
};

void LoadPackage::sub_005DC900(bool onInit)
{
    GameGroup::sub_004422E0(onInit);
    if (m_Type == POCKET) {
        if (!m_SlotName || !m_SlotName[0])
            m_Type = D_ZONE;
        else if (_strcmpi(m_SlotName, "dzone") == 0)
            m_Type = D_ZONE;
        else if (_strcmpi(m_SlotName, "region_s") == 0)
            m_Type = A_ZONE;
    }
    m_StreamPackage = sub_004B6EE0(sub_00673C00(), 5);
    if (m_Type & SUB_ZONE_MASK) {
        if ((m_Type & CONDITIONAL_SUB_ZONE) && m_StreamPackage)
            m_StreamPackage->SetConditional();
        m_StreamPackage->SetClient(this, 0);
    } else if (!m_StreamPackage) {
        if (IsApplyingGlobalPrerequisite())
            m_StreamPackage = sub_004B6C90(sub_00673C00(), this);
        else
            m_StreamPackage = sub_004B72C0(sub_00673C00(), 4, this, 0, 0, m_Type == POCKET, true);
    }
}

// ============================================================================
// [VERIFIED] LoadPackage::vfunc_00 (0x005DCD00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// LoadPackage::vfunc_00 (0x005DCD00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082A300[];

class LoadPackage
{
public:
    virtual void* vfunc_00();
};

void* LoadPackage::vfunc_00()
{
    return DAT_0082A300;
}

// ============================================================================
// [VERIFIED] LoadPackage::vfunc_00 (0x005DCD70, 284 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Answers a requested state check using manager membership and local flags, removing the indexed entry for request nine.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005DCD70.cpp --va 0x005DCD70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_005DCD70@Self
// bin: pc
// what: Answers a requested state check using manager membership and local flags, removing the indexed entry for request nine.
// va: 0x005DCD70
// tool: gpt-6.1-sol
// how: read

typedef volatile int vint;
struct Inner { char p[0x1c]; short index; };
struct Manager { unsigned char sub_005DDA10(void*); void* sub_005DDA30(); };
struct Other { int pad; void* value; };
struct Self { char p[12]; Inner* inner; int field; unsigned char flags; int test6();int test3();unsigned char sub_005DCD70(int,int); };
extern "C" { extern Manager* DAT_0082A2C4; extern Other* DAT_0082A2C0; void __cdecl sub_005E9880(short); }
__forceinline int Self::test6(){if(!DAT_0082A2C4->sub_005DDA10((char*)this-64)) { int yes=1;if(flags&yes) return yes; } return 0;}
__forceinline int Self::test3(){void*base=(char*)this-64;return DAT_0082A2C4->sub_005DDA30()==base && DAT_0082A2C0->value!=base;}
unsigned char Self::sub_005DCD70(int code,int unused) {
switch(code) {
case 9:
sub_005E9880(inner ? inner->index : (short)-1);{unsigned char r=flags;r&=1;return r;}
case 2: return DAT_0082A2C4->sub_005DDA10((char*)this-64) ? 0:1;
case 12: {int f=*(vint*)&field;unsigned char b=(unsigned char)f;b&=3;return b ? 1:0;}
case 5: return DAT_0082A2C4->sub_005DDA10((char*)this-64);
case 6:return test6();
case 11: return !DAT_0082A2C4->sub_005DDA10((char*)this-64);
case 3:return test3();
default: return true;
}
}

// ============================================================================
// [VERIFIED] LoadPackage::vfunc_01 (0x005DD360, 140 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LoadPackage::vfunc_01 (0x001C6360), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005DD360
// what: Runs the load package's handler for the given message number, ignoring numbers it has no handler for.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual int Unk_01(int);
};

struct C_005dcba0 { int sub_005DCBA0(); };
struct C_005dcbd0 { int sub_005DCBD0(); };
struct C_005dced0 { int sub_005DCED0(); };
struct C_005dcf70 { int sub_005DCF70(unsigned int); };

extern "C" int __fastcall sub_005DD360(char* value, int unused, int value2, int unused2)
{
    int ptr;
    int result = value2 + -3;
    switch ((unsigned int)result) {
      case 2:
      case 3:
      case 5:
      case 9:
        return result;
      case 0:
      case 1:
        return (int)((C_005dced0*)((int)value + -64))->sub_005DCED0();
      case 4:
        return (int)((C_005dcba0*)((int)value + -64))->sub_005DCBA0();
      case 6:
        return (int)((C_005dcf70*)((int)value + -64))->sub_005DCF70((unsigned int)0);
      case 7:
        return (int)((C_005dcbd0*)((int)value + -64))->sub_005DCBD0();
      case 8:
        return (int)((C_005dcf70*)((int)value + -64))->sub_005DCF70((unsigned int)1);
      case 10:
        ptr = (int)value + -64;
        if (ptr != 0) {
            result = ((VObject*)ptr)->Unk_01(1);
        }
      default:
        return result;
    }
}

// ============================================================================
// [VERIFIED] LoadPackage::vfunc_06 (0x005DD3F0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LoadPackage::vfunc_06 (0x001C63F0), which was matched first;
// its addresses and names were swapped for this function's.
// LoadPackage::vfunc_06 (0x005DD3F0, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445510(void);

class LoadPackage
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    void sub_005DD210();
};

void LoadPackage::vfunc_06()
{
    sub_00445510();
    sub_005DD210();
}

// ============================================================================
// [VERIFIED] LoadPackage::vfunc_01 (0x005DD4E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LoadPackage::vfunc_01 (0x005DD4E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005DD400(void);
extern "C" void __cdecl sub_0043CE70(int);

class LoadPackage
{
public:
    virtual void vfunc_00();
    virtual LoadPackage* vfunc_01(int a1);
};

LoadPackage* LoadPackage::vfunc_01(int a1)
{
    sub_005DD400();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

