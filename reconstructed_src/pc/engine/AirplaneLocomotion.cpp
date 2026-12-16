// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AirplaneLocomotion.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_03 (0x004C1CE0, 93 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004C1CE0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004C1CE0.cpp --va 0x004C1CE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@AirplaneLocomotion@@|vfunc_03@AirplaneLocomotion@' --size 93

// unit: same source as xb 0x0009B300 (AirplaneLocomotion::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AirplaneLocomotion::vfunc_05 (Proto 0x0008FBC0), which was matched first;
// its addresses and names were swapped for this function's.

struct Field08
{
    int sub_004E5D20();
    int sub_004C1B50();
    int sub_004C1BE0();
};

struct Field18
{
    void sub_004D7AB0();
};

struct Field24
{
    void sub_004E0330(int, int, int);
};

extern "C" void __cdecl sub_005E1BB0(void);

class AirplaneLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    int m_Field04; // +0x04
    Field08* m_Field08; // +0x08
    Field18 m_Field0C; // +0x0C
    char m_pad0D[0xB];
    Field18 m_Field18; // +0x18
    char m_pad19[0xB];
    Field24 m_Field24; // +0x24
};

void AirplaneLocomotion::vfunc_03()
{
    int value0;
    int value1;

    sub_005E1BB0();
    if (m_Field08->sub_004C1B50()) {
        m_Field18.sub_004D7AB0();
    }
    m_Field0C.sub_004D7AB0();
    if (m_Field04 && m_Field08) {
        value0 = m_Field08->sub_004E5D20();
        value1 = m_Field08->sub_004C1BE0();
        if (value0 && value1) {
            m_Field24.sub_004E0330(value0, value1, m_Field04 + 0x34);
        }
    }
}

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_09 (0x004C1D60, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AirplaneLocomotion::vfunc_09 (0x0009B380), which was matched first;
// its addresses and names were swapped for this function's.
// AirplaneLocomotion::vfunc_09 (0x004C1D60, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AirplaneLocomotion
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
    virtual int vfunc_09();
    int m_Field04; // +0x04
};

int AirplaneLocomotion::vfunc_09()
{
    return *(int*)(m_Field04 + 32);
}

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_05 (0x004C1D70, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004C1D70.cpp --va 0x004C1D70 --bin pc --match 'vfunc_05@AirplaneLocomotion@@|vfunc_05@AirplaneLocomotion@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004C1D70
// unit: same source as xb 0x0009B390 (AirplaneLocomotion::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// AirplaneLocomotion::vfunc_05 (0x0009B390, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AirplaneLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(int a1);
    char m_pad04[0x58];
    bool m_Field5C; // +0x5C
};

bool AirplaneLocomotion::vfunc_05(int a1)
{
    m_Field5C = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_04 (0x004C2040, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004C2040
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004C2040.cpp --va 0x004C2040 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@AirplaneLocomotion@@|vfunc_04@AirplaneLocomotion@' --size 41

// Same machine code as AirplaneLocomotion::vfunc_04 (0x0009B630), which was matched first;
// its addresses and names were swapped for this function's.
// AirplaneLocomotion::vfunc_04 (0x004C2040, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_004C1A60();
};

struct Field24
{
    int sub_004DD8F0(int);
};

extern "C" void __cdecl sub_005E1BB0(void);

class AirplaneLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    int m_Field04; // +0x04
    Field08* m_Field08; // +0x08
    char m_pad0C[0x18];
    Field24 m_Field24; // +0x24
};

int AirplaneLocomotion::vfunc_04()
{
    int result;

    sub_005E1BB0();
    if (m_Field08) {
        m_Field08->sub_004C1A60();
    }
    result = m_Field04;
    if (result) {
        result += 100;
        result = m_Field24.sub_004DD8F0(result);
    }
    return result;
}

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_10 (0x004C2970, 83 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When linked flags allow, scales a stored float and passes it to a linked range mapper, then returns the local flag.
// ============================================================================
// bin: pc
// va: 0x004C2970
// what: When linked flags allow, scales a stored float and passes it to a linked range mapper, then returns the local flag.
// tool: gpt-6.1-sol
// how: read

class W_004CD250
{
public:
    void sub_004CD250(float v);
};

struct X_004C2970
{
    char pad[0x50];
    float m_Field50;
};

struct M_004C2970
{
    char pad[0x28];
    X_004C2970* m_Field28;
    char pad2[0x5ba - 0x2c];
    unsigned char m_Field5BA;
};

struct A_004C2970
{
    char pad[0x10];
    W_004CD250* m_Field10;
};

class O_004C2970
{
public:
    A_004C2970* sub_004C1B20();
};

extern "C" float DAT_0073c464;

class Class_004C2970
{
public:
    unsigned char sub_004C2970();
    char pad[4];
    M_004C2970* m_Field04;
    O_004C2970* m_Field08;
    char pad2[0x50 - 0x0C];
    unsigned char m_Field50;
};

unsigned char Class_004C2970::sub_004C2970()
{
    if (m_Field08 && m_Field04 && m_Field04->m_Field5BA && m_Field50)
    {
        A_004C2970* r = m_Field08->sub_004C1B20();
        X_004C2970* x = m_Field04->m_Field28;
        if (r && x && r->m_Field10)
        {
            double v = x->m_Field50;
            v *= DAT_0073c464;
            r->m_Field10->sub_004CD250((float)v);
        }
    }
    return m_Field50;
}

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_00 (0x004C2B00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AirplaneLocomotion::vfunc_00 (0x004C2B00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004C1FA0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AirplaneLocomotion
{
public:
    virtual AirplaneLocomotion* vfunc_00(int a1);
};

AirplaneLocomotion* AirplaneLocomotion::vfunc_00(int a1)
{
    sub_004C1FA0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_02 (0x004C2B20, 130 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies a linked four-float block and, when both linked lookups succeed, updates embedded state using transform data and a byte flag.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004C2B20.cpp --va 0x004C2B20 --bin pc --match sub_004C2B20@Obj
// bin: pc
// what: Copies a linked four-float block and, when both linked lookups succeed, updates embedded state using transform data and a byte flag.
// va: 0x004C2B20
// tool: gpt-6.1-sol
// how: read

struct Block{float x,y,z,w;Block&operator=(const Block&p){x=p.x;y=p.y;z=p.z;w=p.w;return*this;}};

class Y {
public:
  int sub_004E5D20();
  void* sub_004C1BE0();
};

class W {
public:
  void sub_004E03D0(void* p, void* q, unsigned char r);
};

class Obj {
public:
  void sub_004C2B20(int a1);
  void sub_00438400(int a);
};

struct Unk_004C2B20 {
  char pad_00[0x4];   /* off 0x0 */
  void* field_04;     /* off 0x4 */
  void* field_08;     /* off 0x8 */
  char pad_0c[0x18];  /* off 0xc */
  char field_24;      /* off 0x24 */
  char pad_25[0x3];   /* off 0x25 */
  Block field_28;     /* off 0x28 */
};

struct Unk_004C2B20_2 {
  char pad_00[0x34];      /* off 0x0 */
  char field_34[0x4];     /* off 0x34 */
  char pad_38[0x4f5];     /* off 0x38 */
  unsigned char field_52d; /* off 0x52d */
  char pad_52e[0x2];      /* off 0x52e */
  Block field_530;        /* off 0x530 */
};

void Obj::sub_004C2B20(int a1) {
  Unk_004C2B20 *self = (Unk_004C2B20 *)this;
  sub_00438400(a1);
  Unk_004C2B20_2 *eax = (Unk_004C2B20_2 *)self->field_04;
  if (eax) {
    self->field_28 = eax->field_530;
    self->field_28.w = eax->field_530.w;
  }
  if (self->field_04 != 0) {
    if (self->field_08 != 0) {
      int edi = ((Y *)self->field_08)->sub_004E5D20();
      void *r = ((Y *)self->field_08)->sub_004C1BE0();
      if (edi && r) {
        Unk_004C2B20_2 *ecx = (Unk_004C2B20_2 *)self->field_04;
        unsigned char dl = ecx->field_52d;
        ((W *)&self->field_24)->sub_004E03D0(ecx->field_34, r, dl);
      }
    }
  }
}

// ============================================================================
// [VERIFIED] AirplaneLocomotion::vfunc_01 (0x004C3270, 340 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates movement state and handlers for a valid actor and controller, tracks fast motion, and conditionally offsets the body's position.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004C3270.cpp --va 0x004C3270 --bin pc --match sub_004C3270@Owner
// bin: pc
// what: Updates movement state and handlers for a valid actor and controller, tracks fast motion, and conditionally offsets the body's position.
// va: 0x004C3270
// tool: floor-recovery
// how: read

extern "C" float DAT_0072F994,DAT_0073CB48;
namespace math {struct Vector {float x,y,z;Vector(float a,float b,float c):x(a),y(b),z(c){} float sub_00401880()const;};}
struct Frame {char pad[0xc];float dt;};
struct Body {unsigned flags;char pad[0x48];math::Vector velocity;void sub_006C82C0(const math::Vector*);};
struct Actor {char pad[0x28];Body* body;char pad2[0x154];unsigned flags;float sub_004D0AB0();const float* sub_004D0920();};
struct Controller {bool sub_005137E0();};
struct Filter {float x,y,z;void sub_004D6D60();};
__forceinline float square(float x){return x*x;}
struct Owner {int pad;Actor* actor;Controller* controller;Filter first,second;char pad2[0x2c];bool state;char pad3[3];float time;void sub_004C29D0(Frame*);void sub_004C28E0();void sub_004C2070();void sub_004C3190(Frame*);void sub_004C1D40();void sub_004C27A0(Body*);void sub_004D6A80(Frame*);void sub_004C3270(Frame*);};
void Owner::sub_004C3270(Frame* f) {
if(f->dt<=DAT_0072F994 || !actor || !controller)return;
if(actor->sub_004D0AB0()<DAT_0073CB48)return;
Body* b=actor->body;if(!b)return;
sub_004C29D0(f);first.sub_004D6D60();second.sub_004D6D60();
static float DAT_008223E4=square(20.0f);
bool fast=b->velocity.sub_00401880()>DAT_008223E4;
sub_004C28E0();
if(actor->flags&1) {if(fast){if(time>1.0f)state=false;else time+=f->dt;}else state=false;}else {state=fast;time=0;}
sub_004C2070();if(!controller->sub_005137E0())sub_004C3190(f);
sub_004C1D40();sub_004C27A0(b);
if(!(b->flags&1)){const float* p=actor->sub_004D0920();math::Vector v(0,*p,0);b->sub_006C82C0(&v);}
sub_004D6A80(f);
}

