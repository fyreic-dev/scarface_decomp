// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtWin32Visibility.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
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
// [VERIFIED] pure3d::d3dExtWin32Visibility::vfunc_01 (0x00649700, 383 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, draws a four-vertex rectangle with color writes disabled and temporary surface modes, then reenables color writes and modes.
// ============================================================================
// bin: pc
// va: 0x00649700
// what: When enabled, draws a four-vertex rectangle with color writes disabled and temporary surface modes, then reenables color writes and modes.
// tool: gpt-6.2-sol
// how: read

struct Rect { int left, top, right, bottom; };
struct Surface {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void __stdcall setMode(int);

};
struct Device {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void __stdcall getSurface(int, Surface**);

};
struct DeviceContext { char pad[0x10]; Device* device; };
struct Renderer {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void setColorMask(int, int, int, int);
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void setMode(int);
    char pad[0x21c - 4];
    DeviceContext* context;
};
struct State {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void finish(int);
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void begin(int);

};
struct Color { unsigned value; };
struct Vertices {
    virtual void add(float, float, int);
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void setColor(Color, int);

};
struct Draw {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual Vertices* begin(int, int, int, int, int);
    virtual void finish(Vertices*);

};
extern "C" State** DAT_00831688;
extern "C" Draw* DAT_00831684;

union SurfaceIndex {
    int index;
    Surface** slot;
};

struct Class_00649700 {
    int field0;
    Renderer* renderer;
    Surface* surfaces[20];
    unsigned char enabled;
    void sub_00649700(SurfaceIndex, const Rect*, int);
};

void Class_00649700::sub_00649700(SurfaceIndex surface, const Rect* rect, int flags)
{
    if (!enabled)
        return;

    Device* device = renderer->context->device;
    Surface** slot = &surfaces[surface.index];
    *reinterpret_cast<Surface** volatile*>(&surface.slot) = slot;
    if (!*slot)
        device->getSurface(9, slot);

    renderer->setColorMask(0, 0, 0, 0);
    renderer->setMode(0);
    (*slot)->setMode(2);

    (*DAT_00831688)->begin(0);
    Color color = {0xffffffff};
    Vertices* vertices = DAT_00831684->begin(0, 1, 0x2020, 4, 0);
    vertices->setColor(color, 0);
    vertices->add((float)rect->left, (float)rect->top, flags);
    vertices->setColor(color, 0);
    vertices->add((float)rect->left, (float)rect->bottom, flags);
    vertices->setColor(color, 0);
    vertices->add((float)rect->right, (float)rect->top, flags);
    vertices->setColor(color, 0);
    vertices->add((float)rect->right, (float)rect->bottom, flags);

    DAT_00831684->finish(vertices);
    (*DAT_00831688)->finish(0);
    renderer->setColorMask(1, 1, 1, 1);
    renderer->setMode(1);
    (**reinterpret_cast<Surface** volatile*>(&surface.slot))->setMode(1);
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

