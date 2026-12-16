// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ImageFont.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_14 (0x0041EF40, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ImageFont::vfunc_14 (Proto 0x00297970), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ImageFont::vfunc_14 (Proto 0x0041EF40, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ImageFont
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual int vfunc_14();
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

int ImageFont::vfunc_14()
{
    return m_Field1C;
}

}

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_15 (0x00699450, 18 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores the argument in this font object when it is above zero, otherwise stores zero.
// ============================================================================
// bin: pc
// va: 0x00699450
// what: Stores the argument in this font object when it is above zero, otherwise stores zero.
// tool: GPT-6 Astra for fyreic

// pure3d::ImageFont::vfunc_15 (PC 0x00699450, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: edx is not known here (left as 0).

namespace pure3d {

class ImageFont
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual int vfunc_15(unsigned int a1);
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

int ImageFont::vfunc_15(unsigned int a1)
{
    m_Field1C = a1 & ((a1 > 0) ? -1 : 0);
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_16 (0x00699470, 12 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ImageFont::vfunc_16 (Proto 0x0022FF70), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ImageFont::vfunc_16 (Proto 0x00699470, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ImageFont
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual int vfunc_16(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

int ImageFont::vfunc_16(int a1)
{
    *(int*)a1 = m_Field20;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_11 (0x00699490, 56 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Computes a text extent from a base value and a per-line step, adding one step for each newline in the string.
// ============================================================================
// bin: pc
// va: 0x00699490
// what: Computes a text extent from a base value and a per-line step, adding one step for each newline in the string.
// how: read
// tool: claude-haiku
class Class_00699490
{
public:
    int sub_00699490(const unsigned short *s);
    char m_pad00[0x14];
    int m_Field14;   // +0x14
    char m_pad18[0x4];
    int m_Field1C;   // +0x1C
};

int Class_00699490::sub_00699490(const unsigned short *s)
{
    int r;
    int k;

    if (!s) {
        return 0;
    }
    r = m_Field14;
    k = m_Field1C + r;
    while (*s) {
        if (*s == 10) {
            r += k;
        }
        s++;
    }
    return r;
}

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_12 (0x006994D0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Scans 16-bit text for a maximum virtual result, stopping at null characters but leaving the scan position unchanged at newlines.
// ============================================================================
// bin: pc
// va: 0x006994D0
// what: Scans 16-bit text for a maximum virtual result, stopping at null characters but leaving the scan position unchanged at newlines.
// tool: gpt-6.1-sol
// how: read

class VX_006994D0 {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17();
    virtual unsigned int v18(const short* p);
};

class sub_006994D0_Obj {
public:
    unsigned int sub_006994D0(const short* arg);
};

unsigned int sub_006994D0_Obj::sub_006994D0(const short* arg)
{
    if (!arg) return 0;
    unsigned int best = 0;
    int esi = 0;
    if (arg[0] != 0) {
        const short* edi = arg;
        do {
            unsigned int r = ((VX_006994D0*)this)->v18(edi);
            if (r > best) best = r;
            while(*edi!=0 && *edi!=10) {++esi;edi=&arg[esi];}
            edi = &arg[esi];
        } while (arg[esi] != 0);
    }
    return best;
}

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_13 (0x00699540, 170 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Steps through a multiline string and advances the drawing position after each line.
// ============================================================================
// bin: pc
// va: 0x00699540
// what: Steps through a multiline string and advances the drawing position after each line.
// how: read
// tool: gpt-6.1-sol
struct Obj {
  virtual void s0();
  virtual void s1();
};

struct Owner {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
  virtual int s11(const short* s);
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
  virtual void v17(); virtual void v18();
  virtual int s19(Obj* a1, int a2, int a3, const short* a4, int a5);
  char pad[0x14 - 4];
  int i14;
  char pad2[4];
  int i1c;

  void Func(Obj* a1, int a2, int a3, const short* a4, int a5);
};

void Owner::Func(Obj* a1, int a2, int a3, const short* a4, int a5) {
  const short* str = a4;
  if (str == 0) return;
  if (a1 == 0) return;
  a1->s0();
  a4 = (const short*)(i1c + i14);
  unsigned int q = (a5 & 2) ? (unsigned int)s11(str) >> 1 : 0;
  int x = a3 - (int)q;
  int i = 0;
  if (str[0] != 0) {
    do {
      s19(a1, a2, x, str, a5);
      while (str[i] != 0 && str[i] != 0xa) i++;
      if (str[i] == 0xa) i++;
      x += (int)a4;
    } while (str[i] != 0);
  }
  a1->s1();
}

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_19 (0x006996F0, 376 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Draws text up to the first newline with glyph widths and spacing, optional centering, and font settings copied for sinks of kind 8.
// ============================================================================
// bin: pc
// va: 0x006996F0
// what: Draws text up to the first newline with glyph widths and spacing, optional centering, and font settings copied for sinks of kind 8.
// tool: gpt-6.2-sol
// how: read

struct Font;
struct Base {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void draw(Font*, int, int, int, int, int, int);
    virtual void v15();
    virtual int count();
    virtual void set(int, int);
    virtual int width(const unsigned short*);
    virtual int get(int);
};
struct Font : Base {};
struct Sink : Base { char pad[0x10]; int kind; };
struct Rec { unsigned short w0, w1, w2, w3, w4, w5; };

struct Self : Base {
    char pad0[0x10];
    int height, ascent;
    char pad1[8];
    Font* font;
    int fallback;
    char pad2[4];
    Rec* glyphs;
    int sub_006995F0(unsigned short ch);
    void sub_006996F0(Sink*, int, int, const unsigned short*, int);
};

void Self::sub_006996F0(Sink* sink, int y, int x, const unsigned short* text, int flags)
{
    if (!text || *text == 0 || *text == 10) return;
    if (sink->kind == 8) {
        Font* source = font;
        int n = source->count();
        for (int i = 0; i < n; ++i) sink->set(i, source->get(i));
    }
    int adjustment = (flags & 1) ? -(width(text) / 2) : 0;
    y += adjustment;
    x += height - ascent;
    unsigned short ch = *text;
    if (!ch) return;
    *reinterpret_cast<const unsigned short* volatile*>(&text) = text;
    do {
        if (ch == 10) break;
        int idx = sub_006995F0(ch);
        if (!idx) idx = fallback;
        unsigned offset=idx*sizeof(Rec);
        sink->draw(font, 0, 0, ((Rec*)((char*)glyphs+offset))->w1, height, y, x);
        y += ((Rec*)((char*)glyphs+offset))->w1;
        sink->draw(font, ((Rec*)((char*)glyphs+offset))->w0, 0, ((Rec*)((char*)glyphs+offset))->w3, height, y, x);
        y += ((Rec*)((char*)glyphs+offset))->w3;
        sink->draw(font, 0, 0, ((Rec*)((char*)glyphs+offset))->w2, height, y, x);
        y += ((Rec*)((char*)glyphs+offset))->w2;
        ch = *++text;
    } while (ch != 0);
}

// ============================================================================
// [VERIFIED] pure3d::ImageFont::vfunc_03 (0x00699C10, 76 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resets the sound sequence action by releasing its child and buffer, and frees it when flagged.
// ============================================================================
// bin: pc
// va: 0x00699C10
// what: Resets the sound sequence action by releasing its child and buffer, and frees it when flagged.
// how: read
// tool: gemini-4 (high effort)
// verify: python portal/verify.py x --match 'vfunc_01@RadSoundSeqAction@'
extern "C" char DAT_0076B0DC[];
extern "C" void __cdecl OperatorDelete(void* p);
extern "C" void __cdecl sub_006E9810(void* p);

struct Child_00699C10
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class RadSoundSeqAction
{
public:
    virtual void vfunc_00();
    virtual RadSoundSeqAction* vfunc_01(unsigned int flags);
    void sub_0043D6E0();
    char m_pad04[0x20];
    Child_00699C10* m_Field24; // +0x24
    char m_pad28[0x8];
    void* m_Field30; // +0x30
};

struct Unk_00699C10
{
    void* volatile vtable; /* off 0x0 */
    char pad_04[0x20]; /* off 0x4 */
    Child_00699C10* volatile field_24; /* off 0x24 */
};

RadSoundSeqAction* RadSoundSeqAction::vfunc_01(unsigned int flags)
{
    Unk_00699C10* self = (Unk_00699C10*)this;
    self->vtable = DAT_0076B0DC;
    Child_00699C10* ptr = self->field_24;
    if (ptr) {
        ptr->vfunc_01();
        m_Field24 = 0;
    }
    if (m_Field30)
        OperatorDelete((int*)m_Field30 - 1);
    sub_0043D6E0();
    if (flags & 1)
        sub_006E9810(this);
    return this;
}

