// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/GlobalVehicleSound.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_12 (0x00481750, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_12 (0x00065430), which was matched first;
// its addresses and names were swapped for this function's.
// GlobalVehicleSound::vfunc_12 (0x00481750, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00811D80;

class GlobalVehicleSound
{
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
    virtual int vfunc_12();
};

int GlobalVehicleSound::vfunc_12()
{
    return DAT_00811D80;
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_03 (0x00481790, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs a setup step and, when the flag bit is set, sends the stored pointer plus an offset to a handler, returning itself.
// ============================================================================
// bin: pc
// va: 0x00481790
// what: Runs a setup step and, when the flag bit is set, sends the stored pointer plus an offset to a handler, returning itself.
// how: read
// tool: claude-haiku
extern "C" int DAT_00811D80;
extern "C" void __cdecl sub_004817D0(void);
extern "C" void __cdecl sub_006EE890(int, int);

class Class_00481790
{
public:
    int sub_00481790(int a1);
};

int Class_00481790::sub_00481790(int a1)
{
    int t;

    sub_004817D0();
    if (a1 & 1) {
        t = DAT_00811D80;
        if (t) {
            t = t + 4;
        } else {
            t = 0;
        }
        sub_006EE890(t, (int)this);
    }
    return (int)this;
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_00 (0x006ECCB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006ECCB0
// what: 
// tool: the portal's starter code (no AI)

// GlobalVehicleSound::vfunc_00 (PC 0x006ECCB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GlobalVehicleSound
{
public:
    virtual void vfunc_00();
    char m_pad04[0x1C];
    unsigned short m_Field20; // +0x20
};

void GlobalVehicleSound::vfunc_00()
{
    m_Field20 += 1;
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_01 (0x006ECCC0, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Releases one reference to an om::Entity; at the last one it destroys it.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006ECCC0.cpp --va 0x006ECCC0 --bin pc --match 'vfunc_01@GlobalVehicleSound@@|vfunc_01@GlobalVehicleSound@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x006ECCC0
// what: Releases one reference to an om::Entity; at the last one it destroys it.
// how: twin
// unit: same source as xb 0x002CF0E0 (GlobalVehicleSound::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (examiner listing A5 and J10.6 R1; decomp.me preset 266 score 0) (the xb match), carried over by port_twins.py

class Entity_006ECCC0
{
public:
    virtual void vfunc_00();
    virtual void sub_006ECCC0();
    virtual unsigned int vfunc_02();
    virtual void vfunc_03(int flags);

    char m_pad04[0x1C];
    unsigned short m_Count; // +0x20
};

void Entity_006ECCC0::sub_006ECCC0()
{
    if (m_Count == 1)
    {
        vfunc_03(1);
    }
    else
    {
        m_Count--;
    }
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_02 (0x006ECCE0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_02 (0x002CF100), which was matched first;
// its addresses and names were swapped for this function's.
// GlobalVehicleSound::vfunc_02 (0x006ECCE0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GlobalVehicleSound
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    char m_pad04[0x1C];
    short m_Field20; // +0x20
};

int GlobalVehicleSound::vfunc_02()
{
    return m_Field20;
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_05 (0x006ECCF0, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_05 (0x002CF110), which was matched first;
// its addresses and names were swapped for this function's.
// GlobalVehicleSound::vfunc_05 (0x006ECCF0, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01(int, int);
    virtual int vfunc_02();
};

class GlobalVehicleSound
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual int vfunc_12();
};

void GlobalVehicleSound::vfunc_05(int a1)
{
    ((Object*)((Object*)vfunc_12())->vfunc_02())->vfunc_01(a1, (int)this);
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_07 (0x006ECD10, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_07 (0x002CF130), which was matched first;
// its addresses and names were swapped for this function's.
// GlobalVehicleSound::vfunc_07 (0x006ECD10, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
};

struct Object2
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int, int);
};

class GlobalVehicleSound
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual int vfunc_12();
};

void GlobalVehicleSound::vfunc_07(int a1)
{
    ((Object2*)((Object*)vfunc_12())->vfunc_02())->vfunc_02(a1, (int)this);
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_08 (0x006ECE00, 488 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Builds read contexts over allocated storage, creates and loads a selected object, destroys it on failure, and releases temporary storage.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006ECE00.cpp --va 0x006ECE00 --bin pc --match sub_006ECE00@12
// bin: pc
// what: Builds read contexts over allocated storage, creates and loads a selected object, destroys it on failure, and releases temporary storage.
// va: 0x006ECE00
// tool: gpt-6.1-sol
// how: read

extern "C" {
extern char DAT_00772578[], DAT_00772570[], DAT_0072FC64[];
void* __cdecl sub_006EE930(const char*,const char*,int,int);
void __cdecl sub_006EE8B0(void*);
int __cdecl sub_006EDCA0();
}
struct Stream { char d[48]; void sub_006EDEF0(void*,int,int); };
struct Reader { char d[8]; void sub_006EDCB0(Stream*,int); };
struct Str { char d[12]; void sub_006EB7A0(const char*,int); void sub_006EB9B0(const Str&); void sub_006EBBD0(); };
struct TempStr : Str {
__forceinline TempStr(const char* s,int n){sub_006EB7A0(s,n);}
__forceinline ~TempStr(){sub_006EBBD0();}
};
struct Values {int a,b,c,d;};
struct Packet {Reader* r; Values* v; int n; Str s[3];
__forceinline void init(Reader* rr,Values* vv,int nn,const Str& a,const Str& b,const Str& c){
r=rr;v=vv;n=nn;s[0].sub_006EB9B0(c);s[1].sub_006EB9B0(a);s[2].sub_006EB9B0(b);
}
};
struct Request {Reader* r; Values* v; int n;};
struct Finish {Values* v; Finish(Values* x):v(x){} };
struct Obj {
virtual void v0(); virtual Obj* v1(int); virtual void v2(); virtual void v3(int); virtual void v4(int); virtual void v5(); virtual bool v6(Request*); virtual bool v7(Packet*); virtual void v8(); virtual void v9(); virtual void v10(); virtual bool v11(const Finish&); virtual Obj* v12();
Obj* sub_006ECE00(int);
};
extern "C" Obj* __fastcall sub_006ECE00(Obj* self,void*,int arg) {
Obj* result=0;
void* file=sub_006EE930(DAT_00772570,DAT_00772578,0x10000,4);
Stream stream; stream.sub_006EDEF0(file,0x10000,1);
Reader reader; reader.sub_006EDCB0(&stream,0);
int a=sub_006EDCA0(); int b=sub_006EDCA0(); int c=sub_006EDCA0(); int d=sub_006EDCA0();
Values values={d,c,b,a};
Packet p; p.init(&reader,&values,3,TempStr(DAT_0072FC64,0),TempStr(DAT_0072FC64,0),TempStr(DAT_0072FC64,0));
if(self->v7(&p)) {
result=self->v12()->v1(arg); result->v4(arg);
Stream stream2; stream2.sub_006EDEF0(file,0x100000,0);
Reader reader2; reader2.sub_006EDCB0(&stream2,0);
Request r={&reader2,&values,0};
if(!result->v6(&r) || !result->v11(Finish(&values))) {result->v3(1);result=0;}
}
sub_006EE8B0(file);
p.s[2].sub_006EBBD0();p.s[1].sub_006EBBD0();p.s[0].sub_006EBBD0();
return result;
}

// ============================================================================
// [VERIFIED] GlobalVehicleSound::vfunc_04 (0x006ED490, 109 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably returns true when the given pair matches the stored pair; otherwise stores it and runs a lookup.
// ============================================================================
// bin: pc
// va: 0x006ED490
// what: Probably returns true when the given pair matches the stored pair; otherwise stores it and runs a lookup.
// tool: claude-haiku
struct Pair {
  int x;
  int y;
};

struct Mgr;

struct Tmp {
  const void* vt;
  Mgr* g;
  Pair* p;
};

struct Mgr {
  void sub_006F2A40(void* p);
  bool sub_006F2860(void* p, Tmp* t, int flag);
};

extern "C" Mgr DAT_0085ce88;
extern "C" char DAT_007725a4[];

struct Self {
  char pad[0x18];
  int a;
  int b;
  bool sub_006ED490(Pair* p);
};

bool Self::sub_006ED490(Pair* p) {
  if (p->x == a && p->y == b) return true;
  Tmp t;
  DAT_0085ce88.sub_006F2A40(&pad[4]);
  a = p->x;
  b = p->y;
  t.vt = DAT_007725a4;
  t.g = &DAT_0085ce88;
  t.p = p;
  return DAT_0085ce88.sub_006F2860(&pad[4], &t, 1);
}

