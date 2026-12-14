// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISVehicleAnimationAction.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISVehicleAnimationAction::vfunc_00 (0x00590F70, 137 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Cutscene vehicle animation action: builds the vehicle's position matrix from its animation and offset and places the vehicle there.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00590F70.cpp --va 0x00590F70 --bin pc --match 'vfunc_00@NISVehicleAnimationAction@@|vfunc_00@NISVehicleAnimationAction@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00590F70
// what: Cutscene vehicle animation action: builds the vehicle's position matrix from its animation and offset and places the vehicle there.
// how: twin
// unit: same source as xb 0x00180320 (NISVehicleAnimationAction::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual int Unk_04(int);
};

struct C_00636740 { int sub_00636740(); };
struct C_00242eb0 { void sub_006608C0(); };
struct C_00242f50 { void sub_00660960(unsigned int); };
struct C_00660C90 { void sub_00660C90(unsigned int); };
struct C_002434d0 { void sub_00660FF0(); };
struct C_002439b0 { void sub_006614D0(unsigned int, unsigned int); };
struct C_002722c0 { int sub_0055EFB0(); };
struct C_002e4a40 { int sub_006C5A20(unsigned int, unsigned int); };

extern "C" void __fastcall sub_00590F70(char* value, int unused)
{
    int v_l64[16];
    int ptr2;
    int ptr3;
    int ptr4;
    int ptr5;
    int ptr6;
    int value2;
    int ptr7;
    int ptr = *(int*)((char*)(int)value + 0x4c);
    if (ptr != 0) {
        ptr2 = *(int*)((char*)(int)value + 0x50);
        if (ptr2 != 0) {
            ptr2 = (int)((C_00636740*)ptr)->sub_00636740();
            if (ptr2 != 0) {
                ptr3 = *(int*)((char*)ptr2 + 0x24);
                if (ptr3 != 0) {
                    ptr4 = (int)((C_002722c0*)*(int*)((char*)(int)value + 0x50))->sub_0055EFB0();
                    ptr5 = (int)&v_l64;
                    ptr6 = ptr4;
                    ((C_00242eb0*)ptr5)->sub_006608C0();
                    ((C_00242f50*)(int)&v_l64)->sub_00660960((unsigned int)*(int*)((char*)ptr6 + 0x14));
                    ((C_00660C90*)(int)&v_l64)->sub_00660C90((unsigned int)((VObject*)ptr6)->Unk_04(0));
                    value2 = (int)value + 4;
                    ptr7 = (int)&v_l64;
                    ((C_002439b0*)ptr7)->sub_006614D0((unsigned int)ptr7, (unsigned int)value2);
                    ((C_002434d0*)(int)&v_l64)->sub_00660FF0();
                    ptr2 = (int)((C_002e4a40*)ptr3)->sub_006C5A20((unsigned int)(int)&v_l64, (unsigned int)65535);
                }
            }
        }
    }
    return;
}

// ============================================================================
// [VERIFIED] NISVehicleAnimationAction::vfunc_01 (0x00591000, 245 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies each part after index zero from a linked animation source to the target, including 64-byte and 16-byte blocks, and marks dirty.
// ============================================================================
// bin: pc
// va: 0x00591000
// what: Copies each part after index zero from a linked animation source to the target, including 64-byte and 16-byte blocks, and marks dirty.
// tool: gpt-6.1-sol
// how: read

extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void *__fastcall sub_00636740(void *self);
extern "C" void *__fastcall sub_004D0880(void *self);
extern "C" void *__fastcall sub_0055EFB0(void *self);

struct Unk_00591000 {
    char pad_00[0x4c]; /* off 0x0 */
    void *unk4c;       /* off 0x4c */
    void *unk50;       /* off 0x50 */
};

struct Unk_00591000_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(int);
    virtual void v5(int, int);
    char pad_04[0xc];    /* off 0x4 */
    char *unk10;         /* off 0x10 */
    char *unk14;         /* off 0x14 */
    char pad_18[4];      /* off 0x18 */
    unsigned char unk1c; /* off 0x1c */
    unsigned char unk1d; /* off 0x1d */
};

extern "C" void __fastcall sub_00591000(Unk_00591000 *self) {
    void *ptr0 = self->unk4c;
    if (ptr0 == 0) {
        return;
    }
    if (self->unk50 == 0) {
        return;
    }
    void *ptr1 = sub_00636740(ptr0);
    if (ptr1 == 0) {
        return;
    }
    Unk_00591000_2 *obj0 = (Unk_00591000_2 *)sub_004D0880(ptr1);
    if (obj0 == 0) {
        return;
    }
    Unk_00591000_2 *obj1 = (Unk_00591000_2 *)sub_0055EFB0(self->unk50);
    if (obj1 == 0) {
        return;
    }
    unsigned int i = 1;
    if (obj1->unk1c <= 1) {
        return;
    }
    int off16 = 0x10;
    int off64 = 0x40;
    do {
        obj0->v5(i, obj1->v4(i));
        memcpy(obj0->unk10 + off64, obj1->unk10 + off64, 64);
        obj0->unk1d |= 2;
        memcpy(obj0->unk14 + off16, obj1->unk14 + off16, 16);
        obj0->unk1d |= 2;
        i++;
        off64 += 0x40;
        off16 += 0x10;
    } while (i < obj1->unk1c);
}

// ============================================================================
// [VERIFIED] NISVehicleAnimationAction::vfunc_03 (0x00591CD0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISVehicleAnimationAction::vfunc_03 (0x00591CD0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00590ED0(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISVehicleAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISVehicleAnimationAction* vfunc_03(int a1);
};

NISVehicleAnimationAction* NISVehicleAnimationAction::vfunc_03(int a1)
{
    sub_00590ED0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISVehicleAnimationAction::vfunc_12 (0x00592F20, 196 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Tests a time range and checks whether the current sequence has remaining entries.
// ============================================================================
// bin: pc
// va: 0x00592F20
// what: Tests a time range and checks whether the current sequence has remaining entries.
// how: read
// tool: gpt-6.1-sol
extern "C" char* DAT_0080ecf4;
extern "C" float __fastcall sub_00440FA0(void* self);
extern "C" float __cdecl sub_00591A50(float a, void* b, int c);
extern "C" bool __fastcall sub_00592610(void* self);

struct Q {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(float a);
  virtual void v15(); virtual void v16(); virtual void v17(float* a, float* b);
  virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
  virtual void v22(); virtual void v23(); virtual void v24(); virtual bool v25();
  virtual void v26(); virtual int v27();
};

struct X {
  char pad0[0x50];
  void* p50;
  char pad1[4];
  Q* p58;
  char sub_00592F20(int unused);
};

char X::sub_00592F20(int unused) {
  if (!p58) return false;
  float a = sub_00440FA0((char*)DAT_0080ecf4 + 0xa8);
  a = sub_00591A50(a, p50, p58->v27());
  float lo;
  float hi;
  bool bl = false;
  p58->v17(&hi, &lo);
  if (a <= lo) {
    if (p50) {
      p58->v14(a);
      bl = true;
    }
  } else {
    bl = sub_00592610(this);
  }
  p58->v9();
  if (bl) return true;
  char* p = *(char**)(DAT_0080ecf4 + 0xac);
  return *(unsigned*)(p + 0xcc) < *(unsigned*)(p + 0xc8);
}

