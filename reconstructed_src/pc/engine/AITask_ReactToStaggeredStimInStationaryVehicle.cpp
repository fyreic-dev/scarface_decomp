// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_ReactToStaggeredStimInStationaryVehicle.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_37 (0x005128C0, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005128C0
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005128C0 (PC 0x005128C0, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0054FFC0(int);
};

extern "C" void __cdecl sub_0050EE20(void);

class Class_005128C0
{
public:
    void sub_005128C0();
    bool sub_0050EFD0();
    int sub_0050F020();
};

void Class_005128C0::sub_005128C0()
{
    sub_0050EE20();
    if (sub_0050EFD0()) {
        ((Object*)sub_0050F020())->sub_0054FFC0(0);
    }
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_39 (0x005128F0, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_37 (PC 0x005128C0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x005128F0
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005128F0 (PC 0x005128F0, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0054FFF0(int);
};

extern "C" void __cdecl sub_0050EE20(void);

class Class_005128F0
{
public:
    void sub_005128F0();
    bool sub_0050EFD0();
    int sub_0050F020();
};

void Class_005128F0::sub_005128F0()
{
    sub_0050EE20();
    if (sub_0050EFD0()) {
        ((Object*)sub_0050F020())->sub_0054FFF0(0);
    }
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_40 (0x00512920, 157 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a cached configured integer when the readiness and target checks pass, otherwise zero.
// ============================================================================
// bin: pc
// va: 0x00512920
// what: Returns a cached configured integer when the readiness and target checks pass, otherwise zero.
// tool: floor-recovery
// how: read

extern "C" void _ReadWriteBarrier(void);
extern "C" char DAT_0073FCD0[];
int __cdecl sub_004920B0(const char*,int);
struct Ready{bool sub_0050B3A0();};
struct Global{char pad[0x3ec];Ready ready;};

struct Object{bool sub_005775F0();};
struct Self{int sub_0050D6C0();Object*sub_0050D6B0();int sub_00512920();};
int Self::sub_00512920(){
 int result=0;
 int p=sub_0050D6C0();
 _ReadWriteBarrier();
 if(((Ready*)(p+0x3ec))->sub_0050B3A0()){
  static int id=sub_004920B0(DAT_0073FCD0,0);
  result=sub_0050D6B0()->sub_005775F0()?id:0;
 }
 return result;
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_41 (0x005129C0, 42 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls helpers on linked objects and sets a flag byte to 1.
// ============================================================================
// bin: pc
// va: 0x005129C0
// what: Calls helpers on linked objects and sets a flag byte to 1.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005129C0.cpp --va 0x005129C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_41@AITask_ReactToStaggeredStimInStationaryVehicle@@|vfunc_41@AITask_ReactToStaggeredStimInStationaryVehicle@' --size 42

extern "C" int __fastcall sub_0050D6B0(void *self);
extern "C" int __fastcall sub_0050D6C0(void *self);
extern "C" int __fastcall sub_00574010(int self);
extern "C" void __fastcall sub_0050B3F0(int self);

struct Unk_005129C0_2 {
    char pad_00[0x572];   /* off 0x0 */
    unsigned char unk572; /* off 0x572 */
};

class Class_005129C0 {
  public:
    void sub_005129C0();
};

void Class_005129C0::sub_005129C0() {
    int value;

    value = sub_0050D6B0(this);
    value = sub_00574010(value);
    sub_0050B3F0(value + 0x3EC);
    ((Unk_005129C0_2 *)sub_0050D6C0(this))->unk572 = 1;
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_00 (0x00512A20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_00 (0x00512A20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824450[];

class AITask_ReactToStaggeredStimInStationaryVehicle
{
public:
    virtual void* vfunc_00();
};

void* AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_00()
{
    return DAT_00824450;
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_01 (0x00512A30, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_01 (0x00512A30, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00512A50(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_ReactToStaggeredStimInStationaryVehicle
{
public:
    virtual void vfunc_00();
    virtual AITask_ReactToStaggeredStimInStationaryVehicle* vfunc_01(int a1);
};

AITask_ReactToStaggeredStimInStationaryVehicle* AITask_ReactToStaggeredStimInStationaryVehicle::vfunc_01(int a1)
{
    sub_00512A50();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

