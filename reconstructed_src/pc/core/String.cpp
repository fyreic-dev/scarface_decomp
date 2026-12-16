// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/String.cpp (23 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 23 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::String::vfunc_13 (0x00657E30, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls its own virtual method in slot 16 and returns what that returns.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00657E30.cpp --va 0x00657E30 --bin pc --match sub_00657E30
// bin: pc
// va: 0x00657E30
// what: Calls its own virtual method in slot 16 and returns what that returns.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00657E30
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
    virtual void vfunc_16();
    void sub_00657E30();
};

void Class_00657E30::sub_00657E30()
{
    vfunc_16();
}

// ============================================================================
// [VERIFIED] core::String::vfunc_05 (0x006E0020, 110 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Tells whether the stored text equals the given text; a null argument matches only when the top bit at +0x14 is set.
// ============================================================================
// bin: pc
// va: 0x006E0020
// verify: python portal/verify.py pc_006E0020.cpp --bin pc --va 0x006E0020 --match "?sub_006E0020@Class_006E0020@@"
// what: Tells whether the stored text equals the given text; a null argument matches only when the top bit at +0x14 is set.
// tool: claude-opus-5-5

#include <string.h>
#pragma intrinsic(strcmp)

class Class_006E0020
{
public:
    bool sub_006E0020(const char* s);
    char m_pad00[0x10];
    const char* m_Field10;
    unsigned int m_Field14;
    // inline reader of the top bit at +0x14 (as an inline it is read again on each path)
    bool Field14Bit31() const { return (m_Field14 >> 31) & 1; }
};

bool Class_006E0020::sub_006E0020(const char* s)
{
    if (s != 0 && !Field14Bit31())
        return strcmp(m_Field10, s) == 0;
    if (s == 0 && Field14Bit31())
        return true;
    return false;
}

// ============================================================================
// [VERIFIED] core::String::vfunc_04 (0x006E0090, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E0090
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_04 (PC 0x006E0090, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
};

namespace core {

class String
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04(int a1);
    virtual bool vfunc_05(int);
};

bool String::vfunc_04(int a1)
{
    if (a1) {
        return vfunc_05(((Object*)a1)->vfunc_08());
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_24 (0x006E00C0, 9 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the number at +0x14 with its top bit cleared.
// ============================================================================
// bin: pc
// va: 0x006E00C0
// what: Returns the number at +0x14 with its top bit cleared.
// tool: Claude Opus 5.5 (transplanted from proto:0x000FAB90, nearest by portal/tools/similar.py)
// sub_006E00C0 (Proto 0x006E00C0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_006E00C0
{
public:
    int sub_006E00C0();
    char m_pad00[0x14];
    int m_Field14; // +0x14
};

int Class_006E00C0::sub_006E00C0()
{
    return m_Field14 & 2147483647;
}

// ============================================================================
// [VERIFIED] core::String::vfunc_23 (0x006E00D0, 100 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E00D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E00D0.cpp --va 0x006E00D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_23@String@core@@|vfunc_23@String@core@' --size 100

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// core::String::vfunc_23 (PC 0x006E00D0, 100 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char *__cdecl strcpy(char *, const char *);

extern "C" int __cdecl sub_006DC390(int, int);
extern "C" void __cdecl sub_006DC430(int, int);

namespace core {

class String {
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
    virtual void vfunc_23(int a1);
    virtual int vfunc_24();
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int Get08() {
        return m_Field08;
    }
    char m_pad0C[0x4];
    int m_Field10; // +0x10
    int Get10() {
        return m_Field10;
    }
    int m_Field14; // +0x14
};

void String::vfunc_23(int a1) {
    int ptr;
    int dst;
    int src;

    if ((unsigned int)a1 > (unsigned int)vfunc_24()) {
        if (Get10()) {
            ptr = sub_006DC390(Get08(), a1);
            src = m_Field10;
            dst = ptr;
            strcpy((char *)dst, (const char *)src);
            src = m_Field10;
            dst = m_Field08;
            sub_006DC430(dst, src);
            m_Field10 = ptr;
        }
        m_Field14 ^= (m_Field14 ^ a1) & 0x7FFFFFFF;
    }
}
} // namespace core

// ============================================================================
// [VERIFIED] core::String::vfunc_07 (0x006E0140, 160 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Grows a string buffer when needed and copies the input or marks the string null.
// ============================================================================
// bin: pc
// va: 0x006E0140
// what: Grows a string buffer when needed and copies the input or marks the string null.
// how: read
// tool: gpt-6.1-sol
extern "C" void __cdecl sub_006DC430(int, void*);
extern "C" void* __cdecl sub_006DC390(int,unsigned);
extern "C" unsigned __cdecl strlen(const char*);
extern "C" char* __cdecl strcpy(char*,const char*);
struct S {
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual unsigned v24();
int pad4; int allocator; int padc; char* data; unsigned size:31; unsigned isnull:1;
void sub_006E0140(const char*);
};
void S::sub_006E0140(const char* src) {
 if(src) {
  unsigned len=strlen(src)+1;
  if(len>v24()) {
   size=len;
   if(data) sub_006DC430(allocator,data);
   int alloc=allocator;
   data=(char*)sub_006DC390(alloc,v24());
  } else if(!data) {
   int alloc=allocator;
   data=(char*)sub_006DC390(alloc,v24());
  }
  strcpy(data,src);
  isnull=0;
 } else isnull=1;
}

// ============================================================================
// [VERIFIED] core::String::vfunc_06 (0x006E01E0, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E01E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E01E0.cpp --va 0x006E01E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@String@core@@|vfunc_06@String@core@' --size 34

// String::vfunc_06: the goto is replaced by one combined condition (same bytes).

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
};

namespace core {

class String {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int a1);
    virtual void vfunc_07(int);
};

void String::vfunc_06(int arg0) {
    if (arg0 && arg0 != (int)this) {
        vfunc_07(((Object *)arg0)->vfunc_08());
    }
}

} // namespace core

// ============================================================================
// [VERIFIED] core::String::vfunc_09 (0x006E0210, 54 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: If the destination is non-null and the length is positive, calls an imported function with the destination, the field at +0x10 and the length, or writes a zero
// ============================================================================
// bin: pc
// va: 0x006E0210
// what: If the destination is non-null and the length is positive, calls an imported function with the destination, the field at +0x10 and the length, or writes a zero byte to the destination when the sign bit of the field at +0x14 is set.
// tool: GPT-6 Astra for fyreic

// core::String::vfunc_09 (PC 0x006E0210, 54 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F204;

namespace core {

class String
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
    virtual void vfunc_09(int a1, int a2);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
};

void String::vfunc_09(int a1, int a2)
{
    int r_eax;

    r_eax = a1;
    if (a1) {
        if ((unsigned int)a2 > (unsigned int)0) {
            if (!(((unsigned char)(((unsigned int)m_Field14) >> 31)) & 1)) {
                ((void (__cdecl*)(int, int, int))DAT_0072F204)(a1, m_Field10, a2);
                return;
            }
            *(bool*)r_eax = false;
        }
    }
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_08 (0x006E0250, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E0250
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_08 (PC 0x006E0250, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class String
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
    virtual int vfunc_08();
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
};

int String::vfunc_08()
{
    if (((unsigned char)(((unsigned int)m_Field14) >> 31)) & 1) {
        return 0;
    }
    return m_Field10;
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_10 (0x006E0270, 31 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns 0 when the top bit of the field at +0x14 is set, otherwise the length of the string pointed to by the field at +0x10.
// ============================================================================
// bin: pc
// va: 0x006E0270
// what: Returns 0 when the top bit of the field at +0x14 is set, otherwise the length of the string pointed to by the field at +0x10.
// tool: GPT-6 Astra for fyreic

// core::String::vfunc_10 (PC 0x006E0270, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

#include <string.h>

namespace core {

class String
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
    virtual int vfunc_10();
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
};

int String::vfunc_10()
{
    unsigned int r_eax, r_edx;
    bool t3;

    r_eax = m_Field14;
    r_eax >>= 31;
    if (!(((unsigned char)r_eax) & 1)) {
        r_eax = strlen((const char*)(m_Field10));
        return r_eax;
    }
    r_eax = 0;
    return r_eax;
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_18 (0x006E0290, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E0290
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_18 (PC 0x006E0290, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
};

namespace core {

class String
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
    virtual void vfunc_16();
    virtual void vfunc_17(int);
    virtual void vfunc_18(int a1);
};

void String::vfunc_18(int a1)
{
    if (a1) {
        vfunc_17(((Object*)a1)->vfunc_08());
    }
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_17 (0x006E02B0, 293 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Appends nonnull text, reallocating owned storage when needed or delegating to a virtual method for external storage.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006E02B0.cpp --va 0x006E02B0 --bin pc --match sub_006E02B0@String
// bin: pc
// what: Appends nonnull text, reallocating owned storage when needed or delegating to a virtual method for external storage.
// va: 0x006E02B0
// tool: gpt-6.2-sol
// how: read

extern "C" {void _ReadWriteBarrier();void* sub_006DC390(int,unsigned);void sub_006DC430(int,void*);unsigned strlen(const char*);char* strcpy(char*,const char*);char* strcat(char*,const char*);}
struct String {virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7(const char*);
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual unsigned v24();
int p4;int heap;int pc;char* data;unsigned capacity:31;unsigned external:1;
bool isExternal() const {return static_cast<const volatile String*>(this)->external != 0;}
void sub_006E02B0(const char*);
};
void String::sub_006E02B0(const char* str) {
if(!str)return;
if(isExternal()){v7(str);return;}
unsigned need=strlen(str)+strlen(data)+1;
if(need>v24()){
capacity=need;
int h=heap;
char* buf=(char*)sub_006DC390(h,v24());
strcpy(buf,data);
strcat(buf,str);
sub_006DC430(heap,data);
external=0;data=buf;
}else{
strcat(data,str);
external=0;
}
}

// ============================================================================
// [VERIFIED] core::String::vfunc_16 (0x006E03E0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E03E0
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_16 (PC 0x006E03E0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class String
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
    virtual void vfunc_16();
};

void String::vfunc_16()
{
    vfunc_15();
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_15 (0x006E03F0, 55 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Formats the given number as text and passes it to a method on this object.
// ============================================================================
// bin: pc
// va: 0x006E03F0
// what: Formats the given number as text and passes it to a method on this object.
// tool: claude-haiku
extern "C" char DAT_007331c8[];
extern "C" __declspec(dllimport) int __cdecl sprintf(char*, const char*, ...);

struct Obj {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17(char* s);
    void sub_006E03F0(int v);
};

void Obj::sub_006E03F0(int v) {
    char buf[0x100];
    sprintf(buf, (const char*)DAT_007331c8, v);
    this->f17(buf);
}

// ============================================================================
// [VERIFIED] core::String::vfunc_14 (0x006E0430, 26 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sends the given flag to a virtual method as the first byte of a two-byte record.
// ============================================================================
// bin: pc
// va: 0x006E0430
// what: Sends the given flag to a virtual method as the first byte of a two-byte record.
// tool: claude-haiku
struct Pair { unsigned char a; unsigned char b; };

struct Obj {
    virtual void v0(void); virtual void v1(void); virtual void v2(void); virtual void v3(void);
    virtual void v4(void); virtual void v5(void); virtual void v6(void); virtual void v7(void);
    virtual void v8(void); virtual void v9(void); virtual void v10(void); virtual void v11(void);
    virtual void v12(void); virtual void v13(void); virtual void v14(void); virtual void v15(void);
    virtual void v16(void);
    virtual void v17(Pair* p);
    void sub_006E0430(unsigned char flag);
};

void Obj::sub_006E0430(unsigned char flag)
{
    Pair p;
    p.a = flag;
    p.b = 0;
    this->v17(&p);
}

// ============================================================================
// [VERIFIED] core::String::vfunc_12 (0x006E0450, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Formats the given decimal number as text and passes it to a method on this object.
// ============================================================================
// bin: pc
// va: 0x006E0450
// what: Formats the given decimal number as text and passes it to a method on this object.
// tool: claude-haiku
extern "C" char DAT_0073a8cc[];
extern "C" __declspec(dllimport) int __cdecl sprintf(char*, const char*, ...);

struct Obj {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17(char* s);
    void sub_006E0450(float v);
};

void Obj::sub_006E0450(float v) {
    char buf[0x40];
    sprintf(buf, (const char*)DAT_0073a8cc, (double)v);
    this->f17(buf);
}

// ============================================================================
// [VERIFIED] core::String::vfunc_11 (0x006E0490, 26 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes one of two fixed strings to a virtual method, chosen by the boolean argument.
// ============================================================================
// bin: pc
// va: 0x006E0490
// what: Passes one of two fixed strings to a virtual method, chosen by the boolean argument.
// tool: claude-haiku
extern "C" char DAT_0073BB10[];
extern "C" char DAT_007352C0[];

struct Obj {
    virtual void v0(void); virtual void v1(void); virtual void v2(void); virtual void v3(void);
    virtual void v4(void); virtual void v5(void); virtual void v6(void); virtual void v7(void);
    virtual void v8(void); virtual void v9(void); virtual void v10(void); virtual void v11(void);
    virtual void v12(void); virtual void v13(void); virtual void v14(void); virtual void v15(void);
    virtual void v16(void);
    virtual void v17(void* p);
    void sub_006E0490(bool b);
};

void Obj::sub_006E0490(bool b)
{
    this->v17(b ? (void*)DAT_0073BB10 : (void*)DAT_007352C0);
}

// ============================================================================
// [VERIFIED] core::String::vfunc_19 (0x006E04B0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E04B0
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_19 (PC 0x006E04B0, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F23C;

namespace core {

class String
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
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
};

void String::vfunc_19()
{
    if (!(((unsigned char)(((unsigned int)m_Field14) >> 31)) & 1)) {
        ((void (__cdecl*)(int))DAT_0072F23C)(m_Field10);
    }
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_20 (0x006E04D0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::String::vfunc_19 (PC 0x006E04B0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006E04D0
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_20 (PC 0x006E04D0, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F238;

namespace core {

class String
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
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
};

void String::vfunc_20()
{
    if (!(((unsigned char)(((unsigned int)m_Field14) >> 31)) & 1)) {
        ((void (__cdecl*)(int))DAT_0072F238)(m_Field10);
    }
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_22 (0x006E04F0, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E04F0
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_22 (PC 0x006E04F0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006DE7A0(int, int);

namespace core {

class String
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
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22(int a1);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

void String::vfunc_22(int a1)
{
    sub_006DE7A0(m_Field10, a1);
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_21 (0x006E0510, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E0510
// what: 
// tool: the portal's starter code (no AI)

// core::String::vfunc_21 (PC 0x006E0510, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
};

namespace core {

class String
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
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual bool vfunc_21(int a1);
    virtual bool vfunc_22(int);
};

bool String::vfunc_21(int a1)
{
    if (a1) {
        return vfunc_22(((Object*)a1)->vfunc_08());
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_03 (0x006E0540, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::String::vfunc_03 (0x006E0540, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006E0570(void);

namespace core {

class String
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual String* vfunc_03(int a1);
};

String* String::vfunc_03(int a1)
{
    sub_006E0570();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] core::String::vfunc_00 (0x006E05C0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::String::vfunc_00 (0x006E05C0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006E0540. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006E0540(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006E0540(); };

class String : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    String();
    virtual void sub_006E0540();          // the real function; the thunk jumps here
};

String::String() {}                  // building one is what makes the compiler write its tables and the thunk
}

