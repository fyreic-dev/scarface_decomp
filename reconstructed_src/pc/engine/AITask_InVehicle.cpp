// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_InVehicle.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_InVehicle::vfunc_40 (0x00515CE0, 461 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks linked and candidate objects, optionally updates the selected nonempty object, and returns a configured status or zero.
// ============================================================================
// bin: pc
// va: 0x00515CE0
// what: Checks linked and candidate objects, optionally updates the selected nonempty object, and returns a configured status or zero.
// tool: gpt-6.2-sol
// how: read

extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
const char* sub_00491F50(const char*);
extern "C" char DAT_007400D4[],DAT_007400F0[],DAT_007B8CBC[],DAT_007B8C70[];
struct Obj{char pad[0xac];int count;};
struct Entity{char pad[0x31c];unsigned other;void sub_004FF6C0(int,int,int);Obj*sub_004FB7D0();int sub_004FAC30();int sub_004FACB0(int);int sub_004FAE30(int);void sub_004FB760(Obj*);};
extern "C" Entity* sub_00443A00(unsigned);
extern "C" void* sub_00443A30(int,int);
extern "C" bool sub_005143A0(Entity*);
extern "C" Obj* sub_007027CC(void*,int,const void*,const void*,int);
struct Self{char pad[0x24];unsigned handle;char p28[0x24];int slot;int limit;bool enabled;int sub_00515CE0();};
int Self::sub_00515CE0(){
 static int DAT_008238C4=atoi(sub_00491F50(DAT_007400D4));
 Entity*entity=sub_00443A00(handle);
 Entity*other=sub_00443A00(entity->other);
 if(other){
  if(!sub_005143A0(other)){
   slot=0;
   static int DAT_008238C0=atoi(sub_00491F50(DAT_007400F0));
   return DAT_008238C0;
  }
  entity->sub_004FF6C0(0,0,1);
 }
 Obj*best=entity->sub_004FB7D0();
 int result;
 *reinterpret_cast<volatile int*>(&result)=0;
 unsigned long i=entity->sub_004FAC30();
 if(entity->sub_004FACB0(i)==4){
  int handle=entity->sub_004FAE30(i);
  void* candidate=sub_00443A30(handle,0);
  Obj*found=sub_007027CC(candidate,0,DAT_007B8C70,DAT_007B8CBC,0);
  if(found&&found->count>0){
   slot=i;int n=entity->sub_004FAE30(i);
   if(n>=limit||!best||best->count==0){*reinterpret_cast<Obj* volatile*>(&best)=found;limit=n;}
  }
 } else {slot=0;}
 if(enabled&&best&&best->count>0){*reinterpret_cast<volatile int*>(&result)=DAT_008238C4;entity->sub_004FB760(best);}
 else{
  Obj*current=entity->sub_004FB7D0();
  if(current&&current->count>0)*reinterpret_cast<volatile int*>(&result)=DAT_008238C4;
 }
 return *reinterpret_cast<volatile int*>(&result);
}

// ============================================================================
// [VERIFIED] AITask_InVehicle::vfunc_41 (0x00515EB0, 81 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00515EB0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00515EB0.cpp --va 0x00515EB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_41@AITask_InVehicle@@|vfunc_41@AITask_InVehicle@' --size 81

// unit: byte twin of xb 0x0010D030 (AITask_InVehicle::vfunc_41): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_00515EB0 {
    void sub_004FA500(int);
    void sub_004FAEC0(int);
    int sub_004FB7D0();
    void sub_004FF480(int);
    char pad_00[0x31C]; /* off 0x0 */
    int unk31C;         /* off 0x31C */
};

extern "C" Unk_00515EB0 *__cdecl sub_00443A00(int);

class AITask_InVehicle {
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
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    char m_pad04[0x20];
    int m_Field24; // +0x24
    char m_pad28[0x24];
    int m_Field4C; // +0x4C
};

void AITask_InVehicle::vfunc_41() {
    Unk_00515EB0 *ptr = sub_00443A00(m_Field24);
    int value = m_Field4C;

    if (m_Field4C) {
        ptr->sub_004FAEC0(value);
    }
    if (!sub_00443A00(ptr->unk31C)) {
        int result = ptr->sub_004FB7D0();
        ptr->sub_004FA500(10);
        ptr->sub_004FF480(result);
    }
}

// ============================================================================
// [VERIFIED] AITask_InVehicle::vfunc_00 (0x005161A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_InVehicle::vfunc_00 (0x005161A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008243A0[];

class AITask_InVehicle
{
public:
    virtual void* vfunc_00();
};

void* AITask_InVehicle::vfunc_00()
{
    return DAT_008243A0;
}

// ============================================================================
// [VERIFIED] AITask_InVehicle::vfunc_01 (0x005161B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_InVehicle::vfunc_01 (0x005161B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005162B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_InVehicle
{
public:
    virtual void vfunc_00();
    virtual AITask_InVehicle* vfunc_01(int a1);
};

AITask_InVehicle* AITask_InVehicle::vfunc_01(int a1)
{
    sub_005162B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

