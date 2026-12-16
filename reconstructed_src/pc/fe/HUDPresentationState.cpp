// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDPresentationState.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 9 of 10 functions matched (90.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_12 (0x004F2020, 146 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Starts a request once and runs a console command when the operation is ready.
// ============================================================================
// bin: pc
// va: 0x004F2020
// what: Starts a request once and runs a console command when the operation is ready.
// how: read
// tool: claude-haiku
struct Object {
    bool sub_005A55B0();
    bool sub_005A55F0();
    void sub_005A5790();
    void sub_005A6830(int);
};

extern "C" char DAT_0073D820[];
extern "C" bool DAT_00822E74;
extern "C" int DAT_00827508;
extern "C" bool __cdecl sub_0047F9C0(int);
extern "C" bool __cdecl sub_005AC0A0(int);
extern "C" void __cdecl sub_005AC0B0(void);
extern "C" void __cdecl sub_005ADDC0(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void _ReadWriteBarrier(void);

class Class_004F2020 {
  public:
    void sub_004F2020();
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

void Class_004F2020::sub_004F2020() {
    if (!DAT_00822E74) {
        ((Object *)DAT_00827508)->sub_005A5790();
        DAT_00822E74 = true;
        return;
    }
    if (((Object *)DAT_00827508)->sub_005A55B0() || ((Object *)DAT_00827508)->sub_005A55F0()) {
        ((Object *)DAT_00827508)->sub_005A6830(0);
        sub_005AC0B0();
        if (sub_0047F9C0(0)) {
            sub_005ADDC0(0);
            if (sub_005AC0A0(1)) {
                sub_004922D0((int)DAT_0073D820, 0, 0, 0, -1);
                _ReadWriteBarrier();
                m_Field08 = 10;
                DAT_00822E74 = false;
            }
        }
    }
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_04 (0x004F2760, 139 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2760
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2760.cpp --va 0x004F2760 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@HUDPresentationState@@|vfunc_04@HUDPresentationState@' --size 139

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004F2760 (PC 0x004F2760, 139 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073DBDC[];
extern "C" int DAT_007BE334;
extern "C" int DAT_007BE340;
extern "C" int DAT_007C7D54;
extern "C" int DAT_007C7D60;
extern "C" int DAT_007C7D80;
extern "C" int DAT_0080AC04;
extern "C" int DAT_00822C18;
extern "C" void __cdecl sub_0043D650(int, int, int, int);
extern "C" void __cdecl sub_0047F310(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_005E1BB0(int);

struct Unk_00822C18 {
    char pad_00[0x14]; /* off 0x0 */
    int field_14;      /* off 0x14 */
    int field_18;      /* off 0x18 */
};

struct Unk_0080AC04 {
    char pad_00[0x4C]; /* off 0x0 */
    int field_4C;      /* off 0x4C */
};

class Class_004F2760 {
  public:
    void sub_004F2760();
    char m_pad00[0x8]; /* off 0x0 */
    int m_Field08;     /* off 0x8 */
};

void Class_004F2760::sub_004F2760() {
    if (((Unk_00822C18 *)DAT_00822C18)->field_14 == ((Unk_00822C18 *)DAT_00822C18)->field_18) {
        sub_005E1BB0(DAT_007C7D80);
        sub_0043D650(DAT_007C7D60, DAT_007BE334, DAT_007C7D80, 16);
        sub_0043D650(DAT_007C7D54, DAT_007BE340, DAT_007C7D80, 16);
        sub_004922D0((int)DAT_0073DBDC, 0, 0, 0, -1);
        m_Field08 = 2;
        if (((Unk_0080AC04 *)DAT_0080AC04)->field_4C == 128) {
            sub_0047F310(0x42040000);
        }
    }
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_05 (0x004F27F0, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F27F0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F27F0.cpp --va 0x004F27F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@HUDPresentationState@@|vfunc_05@HUDPresentationState@' --size 46

// unit: same source as xb 0x0022E2E0 (HUDPresentationState::vfunc_05): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// HUDPresentationState::vfunc_05 (0x0022E2E0, 48 bytes)

struct Unk_004F27F0 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    int unk18;         /* off 0x18 */
};

extern "C" char DAT_0073DBF8[];
extern "C" Unk_004F27F0 *DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class HUDPresentationState {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int HUDPresentationState::vfunc_05() {
    Unk_004F27F0 *ptr = DAT_00822C18;
    int result = (int)ptr;

    if (ptr->unk14 == ptr->unk18) {
        result = sub_004922D0((int)DAT_0073DBF8, 0, 0, 0, -1);
        m_Field08 = 3;
    }
    return result;
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_06 (0x004F2820, 340 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When two context fields match, creates heaps, updates context state and ID, conditionally adds a list entry, and advances its own state to 4.
// ============================================================================
// bin: pc
// va: 0x004F2820
// what: When two context fields match, creates heaps, updates context state and ID, conditionally adds a list entry, and advances its own state to 4.
// tool: floor-recovery
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2820.cpp --va 0x004F2820 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_004F2820

extern "C" char DAT_0073DC14;
struct Context { char p[0x5c]; int state; short id; };
extern "C" Context* DAT_00822C18;
extern "C" unsigned int DAT_007C7D80;
extern "C" unsigned int DAT_007BE330;
extern "C" unsigned int DAT_007BE33C;
extern "C" unsigned int DAT_007BE338;
extern "C" unsigned int DAT_007BE344;
extern "C" unsigned int DAT_007BE348;
extern "C" int DAT_007C7D6C;
extern "C" int DAT_007C7D70;
extern "C" int DAT_007C7D5C;
extern "C" int DAT_007C7D58;
extern "C" int DAT_007C7D50;
static volatile int DAT_007C7D4C;
extern "C" int DAT_007C7D78;
extern "C" void* DAT_00827508;
extern "C" void* DAT_0080AC04;

struct MemoryManager
{
    static void* CreateGameHeap(int, int, int, int);
};

struct Thing827508
{
    void* sub_005A52B0(int);
};

extern "C" short __cdecl sub_0047E690(int);
extern "C" int __cdecl sub_004B7E80(int);
extern "C" void __cdecl sub_004BBBC0();
extern "C" int __cdecl CreateAndAppendToList(int, int, int, int, int);
extern "C" void __cdecl sub_00438C90(int);

struct Con
{
    static int evaluate(int, int, int, int, int);
};

class Class_004F2820
{
public:
    void sub_004F2820();
};

void Class_004F2820::sub_004F2820()
{
    char* o = (char*)DAT_00822C18;
    if (*(int*)(o + 0x14) != *(int*)(o + 0x18)) return;

    MemoryManager::CreateGameHeap(DAT_007C7D6C, (int)(DAT_007BE330 >> 1), DAT_007C7D80, 0x10);
    MemoryManager::CreateGameHeap(DAT_007C7D70, (int)(DAT_007BE330 >> 1), DAT_007C7D80, 0x10);
    MemoryManager::CreateGameHeap(DAT_007C7D5C, (int)DAT_007BE33C, DAT_007C7D80, 0x10);
    MemoryManager::CreateGameHeap(DAT_007C7D58, DAT_007BE338, DAT_007C7D80, 0x10);
    MemoryManager::CreateGameHeap(DAT_007C7D50, (int)DAT_007BE344, (int)DAT_007C7D80, 0x10);

    Context*ctx=DAT_00822C18;
    ctx->state=3;
    short ax=sub_0047E690(DAT_007C7D4C);
    if(ctx->id==-1)ctx->id=ax;

    char* eax = (char*)((Thing827508*)DAT_00827508)->sub_005A52B0(0x4f);
    register char* p = (char*)DAT_0080AC04;
    if (*(int*)(p+0x4c)!=0x40 || (eax && (*(char*)(eax+0x7c)!=0 || *(char*)(eax+0x71)!=0))) {
        if (!sub_004B7E80(DAT_007C7D78)) {
            do { CreateAndAppendToList(DAT_007C7D78, DAT_007BE348, 1, DAT_007C7D80, 0); } while (0);
            sub_004BBBC0();
        }
    }

    sub_00438C90(DAT_007C7D58);
    Con::evaluate((int)&DAT_0073DC14, 0, 0, 0, -1);
    *(int*)((char*)this + 8) = 4;
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_07 (0x004F2980, 63 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably checks if a counter reached its target, and if so shows a message, sets state 5 and starts a follow-up.
// ============================================================================
// bin: pc
// va: 0x004F2980
// what: Probably checks if a counter reached its target, and if so shows a message, sets state 5 and starts a follow-up.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
struct Unk_004F2980 {
    char m_pad00[0x14]; // +0x00
    int m_Field14;      // +0x14
    int m_Field18;      // +0x18
};

extern "C" char DAT_0073DC2C[];
extern "C" Unk_004F2980 *DAT_00822C18;
extern "C" void __cdecl sub_0047F310(int);
extern "C" void __cdecl sub_005ADDC0(int);
extern "C" void __cdecl sub_004922D0(const char *, int, int, int, int);

class Class_004F2980 {
  public:
    void sub_004F2980();
    char m_pad00[0x8]; // +0x00
    int m_Field08;     // +0x08
};

void Class_004F2980::sub_004F2980() {
    Unk_004F2980 *ptr = DAT_00822C18;
    if (ptr->m_Field14 == ptr->m_Field18) {
        sub_0047F310(0x40A00000);
        sub_004922D0(DAT_0073DC2C, 0, 0, 0, -1);
        m_Field08 = 5;
        sub_005ADDC0(1);
    }
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_09 (0x004F2A10, 21 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2A10
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F2A10.cpp --va 0x004F2A10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@HUDPresentationState@@|vfunc_09@HUDPresentationState@' --size 21

// Same machine code as HUDPresentationState::vfunc_09 (Proto 0x001ED680), which was matched first;
// its addresses and names were swapped for this function's.
// HUDPresentationState::vfunc_09 (Proto 0x004F2A10, 21 bytes)

struct Unk_004F2A10 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    int unk18;         /* off 0x18 */
};

extern "C" Unk_004F2A10 *DAT_00822C18;

class HUDPresentationState {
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
    virtual int vfunc_09();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int HUDPresentationState::vfunc_09() {
    Unk_004F2A10 *ptr = DAT_00822C18;
    if (ptr->unk14 == ptr->unk18) {
        m_Field08 = 7;
    }
    return (int)ptr;
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_10 (0x004F2A30, 172 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2A30
// tool: Claude Opus 5.5

// sub_004F2A30 (PC 0x004F2A30, 172 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00430580(int a1, int a2);
    void sub_004F0D90(int);
    void sub_004F0F40();
    void sub_005A5540(int);
};

extern "C" char DAT_0073DC60[];
extern "C" char DAT_0073DC7C[];
extern "C" int DAT_00822C18;
extern "C" int DAT_00827508;
extern "C" int __cdecl sub_00430570();
extern "C" void __cdecl sub_00464E00(int, int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" int __cdecl sub_004F1010(void);

class Class_004F2A30
{
public:
    void sub_004F2A30();
    char m_pad00[0x4];
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

void Class_004F2A30::sub_004F2A30()
{
    if (*(int*)(DAT_00822C18 + 20) == *(int*)(DAT_00822C18 + 24)) {
        sub_00464E00(1, 1);
        if (((Object*)sub_00430570())->sub_00430580(121, 0) != 1) {
            ((Object*)DAT_00827508)->sub_005A5540(1);
        }
        if (!(*(unsigned char*)(DAT_00827508 + 89) & 64)) {
            sub_00464E00(2, 1);
        }
        sub_004922D0((int)DAT_0073DC7C, 0, 0, 0, -1);
        sub_004922D0((int)DAT_0073DC60, 0, 0, 0, -1);
        ((Object*)sub_004F1010())->sub_004F0D90(0);
        m_Field08 = 8;
        m_Field04 = 4;
        ((Object*)sub_004F1010())->sub_004F0F40();
        return;
    }
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_13 (0x004F2AE0, 301 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: After readiness checks, either calls a handler with zero or processes seven name lookups, sets a status to 2 and clears two fields.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F2AE0.cpp --va 0x004F2AE0 --bin pc --match sub_004F2AE0@Cls
// bin: pc
// what: After readiness checks, either calls a handler with zero or processes seven name lookups, sets a status to 2 and clears two fields.
// va: 0x004F2AE0
// tool: gemini-4 (high effort)
// how: read

extern "C" void* DAT_0080ac04;
extern "C" void* DAT_00827514;
extern "C" void* DAT_00822c18;
extern "C" int DAT_007c7d78;
extern "C" int DAT_007c7d50;
extern "C" char DAT_0072f928[];
static char* volatile DAT_007c7d5c = DAT_0072f928;
extern "C" int DAT_007c7d54;
extern "C" int DAT_007c7d58;
extern "C" int DAT_007c7d60;
extern "C" int DAT_007c7d6c;
extern "C" int DAT_007c7d70;
extern "C" int DAT_007c7d80;

extern "C" int __cdecl sub_00438CD0();
extern "C" void __cdecl sub_00438C90(int);
extern "C" void __cdecl sub_004BBC00();
extern "C" void __cdecl sub_004B8210(int);
extern "C" int __cdecl sub_0043CC30(int);
extern "C" void __cdecl sub_0043CEC0(int);
extern "C" void __cdecl sub_005E1BB0(int);

class Cls {
public:
  void sub_004F2AE0();
  int m_f0;
  int m_f4;
  int m_f8;
};

__forceinline bool Ready() {
 char* q;
 if(*(int*)((char*)DAT_0080ac04+0x50)==1) {
  char* p=(char*)DAT_00827514;
  if(!p || *(int*)(p+0x9c)!=1) {
   q=(char*)DAT_00822c18;
   return *(int*)(q+0x24)==*(int*)(q+0x28);
  }
 }
 q=(char*)DAT_00822c18;
 return *(int*)(q+0x24)==*(int*)(q+0x28) && *(int*)(q+0x34)==*(int*)(q+0x38);
}
void Cls::sub_004F2AE0() {
 if(!Ready())return;
 char* q;
  if (sub_00438CD0() != 7) {
    sub_00438C90(0);
    return;
  }
  if (*(int*)((char*)DAT_0080ac04 + 0x50) != 1) {
    sub_004BBC00();
    sub_004B8210(DAT_007c7d78);
  }
  sub_0043CEC0(sub_0043CC30(DAT_007c7d50));
  q = (char*)DAT_00822c18;
  *(int*)(q + 0x5c) = 2;
  sub_0043CEC0(sub_0043CC30((int)DAT_007c7d5c));
  sub_0043CEC0(sub_0043CC30(DAT_007c7d54));
  sub_0043CEC0(sub_0043CC30(DAT_007c7d58));
  sub_0043CEC0(sub_0043CC30(DAT_007c7d60));
  sub_0043CEC0(sub_0043CC30(DAT_007c7d6c));
  sub_0043CEC0(sub_0043CC30(DAT_007c7d70));
  sub_005E1BB0(DAT_007c7d80);
  m_f8 = 0;
  m_f4 = 0;
}

// ============================================================================
// [VERIFIED] HUDPresentationState::vfunc_00 (0x004F3420, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDPresentationState::vfunc_00 (0x004F3420, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F2750(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDPresentationState
{
public:
    virtual HUDPresentationState* vfunc_00(int a1);
};

HUDPresentationState* HUDPresentationState::vfunc_00(int a1)
{
    sub_004F2750();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

