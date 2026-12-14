// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ParticlePointGenerator.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ParticlePointGenerator::vfunc_09 (0x006AB7E0, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006AB7E0
// what: Sets one of the point generator's three values by number: 1 is +0x3C, 2 is +0x40, 3 is +0x44.
// tool: Claude Fable 5.2

// pure3d::ParticlePointGenerator::vfunc_09 (PC 0x006AB7E0, 49 bytes)
namespace pure3d {

class ParticlePointGenerator
{
public:
    void vfunc_09(int which, int value);
    char m_pad00[0x3C];
    int m_Field3C;           // +0x3C
    int m_Field40;           // +0x40
    int m_Field44;           // +0x44
};

void ParticlePointGenerator::vfunc_09(int which, int value)
{
    switch (which) {
    case 1:
        m_Field3C = value;
        break;
    case 2:
        m_Field40 = value;
        break;
    case 3:
        m_Field44 = value;
        break;
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticlePointGenerator::vfunc_10 (0x006AB820, 46 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns one of three stored floats by index, or a default value for other indexes.
// ============================================================================
// bin: pc
// va: 0x006AB820
// what: Returns one of three stored floats by index, or a default value for other indexes.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_002927E0 (0x002927E0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x006AB820
// what: Returns the float at +0x3C, +0x40, +0x44, or the constant at 0x0072F994, chosen by argument 1 (1 to 4).
// tool: Claude Opus 5.5 (generated from the shape 'pick one of four floats by a small index', checked on decomp.me preset 266 by example)
extern "C" const float DAT_0072F994;

class Class_006AB820
{
public:
    float sub_006AB820(int which);
    char m_pad00[0x3C];
    float m_Field3C; // +0x3C
    float m_Field40; // +0x40
    float m_Field44; // +0x44
};

float Class_006AB820::sub_006AB820(int which)
{
    switch (which)
    {
    case 1:
        return m_Field3C;
    case 2:
        return m_Field40;
    case 3:
        return m_Field44;
    }
    return DAT_0072F994;
}

// ============================================================================
// [VERIFIED] pure3d::ParticlePointGenerator::vfunc_11 (0x006AB850, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006AB850.cpp --va 0x006AB850 --bin pc --match 'vfunc_11@ParticlePointGenerator@pure3d@@|vfunc_11@ParticlePointGenerator@pure3d@'
// bin: pc
// va: 0x006AB850
// unit: byte twin of xb 0x002A55D0 (pure3d::ParticlePointGenerator::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ParticlePointGenerator::vfunc_11 (Proto 0x00256900), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticlePointGenerator::vfunc_11 (Proto 0x002A55D0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticlePointGenerator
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
    char m_pad04[0x38];
    int m_Field3C; // +0x3C
    int m_Field40; // +0x40
    int m_Field44; // +0x44
};

int ParticlePointGenerator::vfunc_11()
{
    m_Field3C = 0x3F800000;
    m_Field40 = 0x3F800000;
    m_Field44 = 0x3F800000;
    return 0x3F800000;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticlePointGenerator::vfunc_07 (0x006AC3E0, 173 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Samples three coordinate curves directly or interpolates between adjacent sets.
// ============================================================================
// bin: pc
// va: 0x006AC3E0
// what: Samples three coordinate curves directly or interpolates between adjacent sets.
// how: read
// tool: gpt-6.1-sol
extern "C" float __cdecl sub_00670320(int,int,int,int);
struct Track {void sub_0066F280(int,float*);};
struct Elem {int p0,p4;Track* x;Track* y;Track* z;};
struct Obj {
 char pad[12];char mode;char padD[7];int value;unsigned count;int index;int pad20;Elem** array;int pad28[2];float x,y,z;
 void sub_006AC3E0(int);
};
void Obj::sub_006AC3E0(int t){
 if(count>0) {
 if(mode==1){
 Elem** slot=&array[index];
 Elem* a=slot[0];Elem* b=slot[1];
 x=sub_00670320((int)a->x,(int)b->x,value,t);
 y=sub_00670320((int)a->y,(int)b->y,value,t);
 z=sub_00670320((int)a->z,(int)b->z,value,t);
 }else{
 Elem* a=array[index];
 a->x->sub_0066F280(t,&x);
 a->y->sub_0066F280(t,&y);
 a->z->sub_0066F280(t,&z);
 }
 }
}

// ============================================================================
// [VERIFIED] pure3d::ParticlePointGenerator::vfunc_05 (0x006AC7F0, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006AC7F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006AC7F0.cpp --va 0x006AC7F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ParticlePointGenerator@pure3d@@|vfunc_05@ParticlePointGenerator@pure3d@' --size 31

// unit: byte twin of xb 0x002A64A0 (pure3d::ParticlePointGenerator::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ParticlePointGenerator::vfunc_05 (Proto 0x002578B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticlePointGenerator::vfunc_05 (Proto 0x002A64A0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_006AC670(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ParticlePointGenerator {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ParticlePointGenerator::vfunc_05() {
    int result;

    result = sub_006E97D0(72);
    if (result) {
        return ((Object *)result)->sub_006AC670((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ParticlePointGenerator::vfunc_03 (0x006ACBF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticlePointGenerator::vfunc_03 (0x006ACBF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006AC780(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ParticlePointGenerator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ParticlePointGenerator* vfunc_03(int a1);
};

ParticlePointGenerator* ParticlePointGenerator::vfunc_03(int a1)
{
    sub_006AC780();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

