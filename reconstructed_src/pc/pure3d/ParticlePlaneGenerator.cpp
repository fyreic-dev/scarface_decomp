// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ParticlePlaneGenerator.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ParticlePlaneGenerator::vfunc_09 (0x006ABDA0, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores the value into one of five fields chosen by the index, ignoring out-of-range indexes.
// ============================================================================
// bin: pc
// va: 0x006ABDA0
// what: Stores the value into one of five fields chosen by the index, ignoring out-of-range indexes.
// how: read
// tool: claude-haiku
class Class_006ABDA0
{
public:
    void sub_006ABDA0(int index, int value);

    char m_pad00[0x44];
    int m_Field44; // +0x44
    int m_Field48; // +0x48
    int m_Field4C; // +0x4C
    int m_Field50; // +0x50
    int m_Field54; // +0x54
};

void Class_006ABDA0::sub_006ABDA0(int index, int value)
{
    switch (index) {
    case 4:
        m_Field44 = value;
        break;
    case 5:
        m_Field48 = value;
        break;
    case 1:
        m_Field4C = value;
        break;
    case 2:
        m_Field50 = value;
        break;
    case 3:
        m_Field54 = value;
        break;
    }
}

// ============================================================================
// [VERIFIED] pure3d::ParticlePlaneGenerator::vfunc_10 (0x006ABE00, 80 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns one of the particle plane generator's five number settings chosen by the given ID, or a default for unknown IDs.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006ABE00.cpp --va 0x006ABE00 --bin pc --match 'vfunc_10@ParticlePlaneGenerator@pure3d@@|vfunc_10@ParticlePlaneGenerator@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x006ABE00
// what: Returns one of the particle plane generator's five number settings chosen by the given ID, or a default for unknown IDs.
// how: twin
// unit: same source as proto 0x00256EC0 (pure3d::ParticlePlaneGenerator::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the proto match), carried over by port_twins.py

extern "C" float DAT_0072F994;

extern "C" float __fastcall sub_006ABE00(char* value, int unused, int value2)
{
    switch ((unsigned int)(value2 - 1)) {
      case 3:
        return *(float*)((char*)(int)value + 0x44);
      case 4:
        return *(float*)((char*)(int)value + 0x48);
      case 0:
        return *(float*)((char*)(int)value + 0x4c);
      case 1:
        return *(float*)((char*)(int)value + 0x50);
      case 2:
        return *(float*)((char*)(int)value + 0x54);
    }
    return DAT_0072F994;
}

// ============================================================================
// [VERIFIED] pure3d::ParticlePlaneGenerator::vfunc_11 (0x006ABE50, 21 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006ABE50.cpp --va 0x006ABE50 --bin pc --match 'vfunc_11@ParticlePlaneGenerator@pure3d@@|vfunc_11@ParticlePlaneGenerator@pure3d@'
// bin: pc
// va: 0x006ABE50
// unit: byte twin of xb 0x002A5B50 (pure3d::ParticlePlaneGenerator::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ParticlePlaneGenerator::vfunc_11 (Proto 0x00256F10), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticlePlaneGenerator::vfunc_11 (Proto 0x002A5B50, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticlePlaneGenerator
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
    virtual int vfunc_11();
    char m_pad04[0x40];
    int m_Field44; // +0x44
    int m_Field48; // +0x48
    int m_Field4C; // +0x4C
    int m_Field50; // +0x50
    int m_Field54; // +0x54
};

int ParticlePlaneGenerator::vfunc_11()
{
    m_Field44 = 0x3F800000;
    m_Field48 = 0x3F800000;
    m_Field4C = 0x3F800000;
    m_Field50 = 0x3F800000;
    m_Field54 = 0x3F800000;
    return 0x3F800000;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticlePlaneGenerator::vfunc_07 (0x006AC490, 248 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates five float outputs from a selected entry, either interpolating paired sources or delegating to sub-objects by mode.
// ============================================================================
// bin: pc
// va: 0x006AC490
// what: Updates five float outputs from a selected entry, either interpolating paired sources or delegating to sub-objects by mode.
// how: read
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_006AC490.cpp --va 0x006AC490 --bin pc --match 'sub_006AC490@Ctl'
template <class T> T& at(void* b, int off) { return *(T*)((char*)b + off); }

struct Obj { void sub_0066F280(int t, float* out); };

extern "C" float __cdecl sub_00670320(int a, int b, int c, int d);

struct Ctl {
  void sub_006AC490(int t);
};

void Ctl::sub_006AC490(int t) {
  if (at<unsigned int>(this, 0x18) > 0) {
    if (at<unsigned char>(this, 0xc) == 1) {
      int* arr = at<int*>(this, 0x24);
      int idx = at<int>(this, 0x1c);
      int* p = &arr[idx];
      int* edi = (int*)p[0];
      int* ebx = (int*)p[1];
      at<float>(this, 0x30) = sub_00670320(edi[2], ebx[2], at<int>(this, 0x14), t);
      at<float>(this, 0x34) = sub_00670320(edi[3], ebx[3], at<int>(this, 0x14), t);
      at<float>(this, 0x38) = sub_00670320(edi[4], ebx[4], at<int>(this, 0x14), t);
      at<float>(this, 0x3c) = sub_00670320(edi[5], ebx[5], at<int>(this, 0x14), t);
      at<float>(this, 0x40) = sub_00670320(edi[6], ebx[6], at<int>(this, 0x14), t);
    } else {
      int* arr = at<int*>(this, 0x24);
      int* edi = (int*)arr[at<int>(this, 0x1c)];
      ((Obj*)edi[2])->sub_0066F280(t, &at<float>(this, 0x30));
      ((Obj*)edi[3])->sub_0066F280(t, &at<float>(this, 0x34));
      ((Obj*)edi[4])->sub_0066F280(t, &at<float>(this, 0x38));
      ((Obj*)edi[5])->sub_0066F280(t, &at<float>(this, 0x3c));
      ((Obj*)edi[6])->sub_0066F280(t, &at<float>(this, 0x40));
    }
  }
}

// ============================================================================
// [VERIFIED] pure3d::ParticlePlaneGenerator::vfunc_05 (0x006ACA00, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006ACA00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006ACA00.cpp --va 0x006ACA00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ParticlePlaneGenerator@pure3d@@|vfunc_05@ParticlePlaneGenerator@pure3d@' --size 31

// Same machine code as pure3d::PrimGroupSkinnedOptimized::vfunc_05 (0x00293060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticlePlaneGenerator::vfunc_05 (0x006ACA00, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_006AC860(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ParticlePlaneGenerator {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ParticlePlaneGenerator::vfunc_05() {
    int result;

    result = sub_006E97D0(88);
    if (result) {
        return ((Object *)result)->sub_006AC860((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ParticlePlaneGenerator::vfunc_03 (0x006ACC10, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticlePlaneGenerator::vfunc_03 (0x006ACC10, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006AC990(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ParticlePlaneGenerator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ParticlePlaneGenerator* vfunc_03(int a1);
};

ParticlePlaneGenerator* ParticlePlaneGenerator::vfunc_03(int a1)
{
    sub_006AC990();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

