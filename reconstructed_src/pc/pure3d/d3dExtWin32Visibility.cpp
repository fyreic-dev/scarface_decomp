// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtWin32Visibility.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Visibility::vfunc_04 (0x006496C0, 52 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Releases up to ten held objects through their cleanup virtual and clears each slot.
// ============================================================================
// bin: pc
// va: 0x006496C0
// what: Releases up to ten held objects through their cleanup virtual and clears each slot.
// tool: claude-haiku
class Cls_006496C0 {
public:
  char pad00[8];
  int m_08[10];
  void sub_006496C0();
};

void Cls_006496C0::sub_006496C0() {
  int* esi = &m_08[0];
  for (int i = 0; i < 10; i++) {
    void* p = (void*)*esi;
    if (p != 0) {
      void** vt = *(void***)p;
      ((void (__stdcall*)(void*))vt[2])(p);
      *esi = 0;
    }
    *(int*)((char*)esi + 0x28) = 0;
    esi++;
  }
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Visibility::vfunc_02 (0x00649880, 11 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the integer stored at the given index in a fixed-size table.
// ============================================================================
// bin: pc
// va: 0x00649880
// what: Returns the integer stored at the given index in a fixed-size table.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00230740 (0x00230740), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00649880 (0x00649880, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00649880
{
public:
    int sub_00649880(int a1);
};

int Class_00649880::sub_00649880(int a1)
{
    return *(int*)((int)this + (a1 * 4) + 48);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Visibility::vfunc_03 (0x00649890, 110 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00649890
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00649890.cpp --va 0x00649890 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@d3dExtWin32Visibility@pure3d@@|vfunc_03@d3dExtWin32Visibility@pure3d@' --size 110

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// pure3d::d3dExtWin32Visibility::vfunc_03 (PC 0x00649890, 110 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00649890 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int __stdcall vfunc_07(int, int, int);
};

struct Unk_00649890_2 {
    char pad_00[8];          /* off 0x0 */
    Unk_00649890 *unk08[10]; /* off 0x8 */
    int unk30[10];           /* off 0x30 */
    unsigned char unk58;     /* off 0x58 */
};

namespace pure3d {

class d3dExtWin32Visibility {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
};

void d3dExtWin32Visibility::vfunc_03() {
    Unk_00649890_2 *self = (Unk_00649890_2 *)this;
    int value;

    if (!self->unk58) {
        self->unk30[0] = 0;
        self->unk30[1] = 0;
        self->unk30[2] = 0;
        self->unk30[3] = 0;
        self->unk30[4] = 0;
        self->unk30[5] = 0;
        self->unk30[6] = 0;
        self->unk30[7] = 0;
        self->unk30[8] = 0;
        self->unk30[9] = 0;
        return;
    }
    int index = 0;
    int count = 10;
    do {
        if (self->unk08[index]) {
            Unk_00649890 *ptr2;
            do {
                ptr2 = self->unk08[index];
            } while (ptr2->vfunc_07((int)&value, 4, 1) == 1);
            self->unk30[index] = value;
        } else {
            self->unk30[index] = 0;
        }
        ++index;
        --count;
    } while (count);
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Visibility::vfunc_00 (0x0064C000, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Visibility::vfunc_00 (0x0064C000, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00649680(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dExtWin32Visibility
{
public:
    virtual d3dExtWin32Visibility* vfunc_00(int a1);
};

d3dExtWin32Visibility* d3dExtWin32Visibility::vfunc_00(int a1)
{
    sub_00649680();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

