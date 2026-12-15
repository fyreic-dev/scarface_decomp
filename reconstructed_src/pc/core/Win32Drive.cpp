// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/Win32Drive.cpp (16 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 16 of 17 functions matched (94.12%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_00 (0x006E7480, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes the drive's block at +0xEC to sub_006DF080.
// ============================================================================
// bin: pc
// va: 0x006E7480
// what: Passes the drive's block at +0xEC to sub_006DF080.
// tool: Claude Opus 5.5 (transplanted from proto:0x00281AE0, nearest by portal/tools/similar.py)
// core::Win32Drive::vfunc_00
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006DF080(int);


namespace core {
class Win32Drive
{
public:
    virtual void vfunc_00();
};

void Win32Drive::vfunc_00()
{
    sub_006DF080((int)this + 236);
}
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_01 (0x006E7490, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::Win32Drive::vfunc_00 (PC 0x006E7480), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006E7490
// what: Passes the drive's block at +0xEC to sub_006DF070.
// tool: Claude Opus 5.5 (transplanted from proto:0x00281AE0, nearest by portal/tools/similar.py)
// core::Win32Drive::vfunc_01
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006DF070(int);


namespace core {
class Win32Drive
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void Win32Drive::vfunc_01()
{
    sub_006DF070((int)this + 236);
}
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_05 (0x006E74A0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the address of the block at +0xE0 inside the drive.
// ============================================================================
// bin: pc
// va: 0x006E74A0
// what: Returns the address of the block at +0xE0 inside the drive.
// tool: Claude Opus 5.5 (transplanted from pc:0x006E4260, nearest by portal/tools/similar.py)
// core::Win32Drive::vfunc_05
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


namespace core {
class Win32Drive
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void* vfunc_05();
    char m_pad04[0xDC];
    int m_FieldE0; // +0xE0
};

void* Win32Drive::vfunc_05()
{
    return &m_FieldE0;
}
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_12 (0x006E74B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E74B0
// what: 
// tool: the portal's starter code (no AI)

// core::Win32Drive::vfunc_12 (PC 0x006E74B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F04C;

namespace core {

class Win32Drive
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
    virtual int vfunc_12(int a1, int a2);
    char m_pad04[0xD8];
    int m_FieldDC; // +0xDC
};

int Win32Drive::vfunc_12(int a1, int a2)
{
    ((void (__stdcall*)(int))DAT_0072F04C)(a1);
    m_FieldDC += -1;
    return 1;
}

}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_22 (0x006E74D0, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E74D0
// what: 
// tool: the portal's starter code (no AI)

// core::Win32Drive::vfunc_22 (PC 0x006E74D0, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F104;

namespace core {

class Win32Drive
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
    virtual int vfunc_22(int a1);
};

int Win32Drive::vfunc_22(int a1)
{
    ((void (__stdcall*)(int))DAT_0072F104)(*(int*)a1);
    *(int*)a1 = -1;
    return 1;
}

}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_00 (0x006E77B0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::Win32Drive::vfunc_00 (0x006E77B0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006E78B0. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006E78B0(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006E78B0(); };

class Win32Drive : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    Win32Drive();
    virtual void sub_006E78B0();          // the real function; the thunk jumps here
};

Win32Drive::Win32Drive() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_02 (0x006E77C0, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::Drive::vfunc_02 (Proto 0x0026EEC0), which was matched first;
// its addresses and names were swapped for this function's.
// core::Win32Drive::vfunc_02 (Proto 0x006E77C0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 12 bytes to the start of the object and jumps to the real function at
// 0x006E78B0. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (12 bytes).

namespace core {
class Drive_Base0 { public: virtual void sub_006E78B0(); char m_pad04[0x8]; };
class Drive_Base1 { public: virtual void sub_006E78B0(); };

class Win32Drive : public Drive_Base0, public Drive_Base1
{
public:
    Win32Drive();
    virtual void sub_006E78B0();          // the real function; the thunk jumps here
};

Win32Drive::Win32Drive() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_03 (0x006E78B0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::Win32Drive::vfunc_03 (0x006E78B0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006E7430(void);

namespace core {

class Win32Drive
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Win32Drive* vfunc_03(int a1);
};

Win32Drive* Win32Drive::vfunc_03(int a1)
{
    sub_006E7430();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_09 (0x006E78E0, 80 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E78E0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E78E0.cpp --va 0x006E78E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@Win32Drive@core@@|vfunc_09@Win32Drive@core@' --size 80

// origin-what:
// origin-tool: the portal's starter code (no AI)

// core::Win32Drive::vfunc_09 (PC 0x006E78E0, 80 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_006E74F0(void);

namespace core {

class Win32Drive {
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
    char m_pad04[0x74];
    int m_Field78; // +0x78
    char m_pad7C[0x50];
    int m_FieldCC; // +0xCC
    char m_padD0[0xC];
    int m_FieldDC; // +0xDC
    char m_padE0[0x14];
    int m_FieldF4; // +0xF4
};

int Win32Drive::vfunc_09() {
    if (m_FieldDC) {
        if (sub_006E74F0() != m_FieldF4) {
            if (m_FieldCC != 4) {
                m_FieldCC = 3;
                m_Field78 = 3;
            }
            return 0;
        }
    } else {
        sub_006E74F0();
        m_FieldF4 = 0;
    }
    return !m_FieldCC;
}

} // namespace core

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_10 (0x006E7930, 265 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Opens a file with the requested access and reports its size or a translated error.
// ============================================================================
// bin: pc
// va: 0x006E7930
// what: Opens a file with the requested access and reports its size or a translated error.
// how: read
// tool: gpt-6.1-sol
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*,unsigned long,unsigned long,void*,unsigned long,unsigned long,void*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void*,unsigned long*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
namespace core{struct Win32Drive{
 char pad[0xcc];int error;char q[12];int count;char r[0x14];int value;
 int sub_006E7670(unsigned long);void sub_006E75D0(const char*,char*,int);int sub_006E74F0();int sub_006E7930(const char*,int,unsigned char,void**,unsigned long*);
};}
int core::Win32Drive::sub_006E7930(const char*file,int mode,unsigned char flag,void**out,unsigned long*size){
 char buf[257];unsigned long disp;
 sub_006E75D0(file,buf,257);
 unsigned long access=flag?0xc0000000:0x80000000;
 unsigned long share=flag?3:1;
 switch(mode){case 0:disp=3;break;case 1:disp=4;break;case 3:disp=2;break;}
 void*h=CreateFileA(buf,access,share,0,disp,0x80,0);*out=h;
 if(h!=(void*)-1){if(count==0)value=sub_006E74F0();++count;*size=GetFileSize(*out,0);error=0;return 1;}
 error=sub_006E7670(GetLastError());return 0;
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_14 (0x006E7A40, 111 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E7A40
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E7A40.cpp --va 0x006E7A40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_14@Win32Drive@core@@|vfunc_14@Win32Drive@core@' --size 111

// origin-what:
// origin-tool: the portal's starter code (no AI)

// core::Win32Drive::vfunc_14 (PC 0x006E7A40, 111 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F054; // KERNEL32.dll!GetLastError
extern "C" int DAT_0072F07C; // KERNEL32.dll!SetFilePointer
extern "C" int DAT_0072F080; // KERNEL32.dll!ReadFile

namespace core {

class Win32Drive {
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
    virtual int vfunc_14(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
    int sub_006E7670(int);
    char m_pad04[0xC8];
    int m_FieldCC; // +0xCC
};

int Win32Drive::vfunc_14(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7) {
    if (((int(__stdcall *)(int, int, int, int))DAT_0072F07C)(arg0, arg3, 0, 0) == arg3 &&
        ((int(__stdcall *)(int, int, int, int, int))DAT_0072F080)(arg0, arg4, arg5, arg6, 0)) {
        *(int *)arg6 = arg5;
        m_FieldCC = 0;
        return 1;
    }
    m_FieldCC = sub_006E7670(((int(__cdecl *)(void))DAT_0072F054)());
    return 0;
}

} // namespace core

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_20 (0x006E7B70, 137 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E7B70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E7B70.cpp --va 0x006E7B70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@Win32Drive@core@@|vfunc_20@Win32Drive@core@' --size 137

// origin-tool: Claude Opus 5.5

// sub_006E7B70 (PC 0x006E7B70, 137 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F070;
extern "C" int DAT_0072F104;

class Class_006E7B70 {
  public:
    int sub_006E7B70(int a1, int a2, int a3, bool a4);
    void sub_006E75D0(int, int, int);
    int sub_006E7730(int, int, int);
    char m_pad00[0xCC];
    int m_FieldCC; // +0xCC
};

int Class_006E7B70::sub_006E7B70(int a1, int a2, int a3, bool a4) {
    char find_data[320], path_buf[260];
    int handle, result;

    sub_006E75D0(a1, (int)(&path_buf), 257);
    if (!a4) {
        handle = *(int *)a3;
        if (handle != -1) {
            ((void(__stdcall *)(int))DAT_0072F104)(handle);
        }
    }
    *(int *)a3 = ((int(__stdcall *)(int, int))DAT_0072F070)((int)(&path_buf), (int)(&find_data));
    result = sub_006E7730(a2, (int)(&find_data), a3);
    m_FieldCC = result;
    return !result;
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_21 (0x006E7C00, 140 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Advances a valid Windows directory search, translates the result and stores its status, returning whether translation succeeded.
// ============================================================================
// bin: pc
// va: 0x006E7C00
// what: Advances a valid Windows directory search, translates the result and stores its status, returning whether translation succeeded.
// tool: gpt-6.1-sol
// how: read

extern "C" __declspec(dllimport) int __stdcall FindNextFileA(void* search, void* info);

namespace core {

struct Win32DirEntry
{
    unsigned int dwFileAttributes;
    unsigned int ftCreationTime[2];
    unsigned int ftLastAccessTime[2];
    unsigned int ftLastWriteTime[2];
    unsigned int nFileSizeHigh;
    unsigned int nFileSizeLow;
    unsigned int dwReserved0;
    unsigned int dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

class Win32Drive
{
public:
    int sub_006E7C00(void* search, int a2);
    int sub_006E7730(int a2, Win32DirEntry* entry, int* a3);
    char m_pad00[0xCC];
    int m_FieldCC; // +0xCC
};

int Win32Drive::sub_006E7C00(void* search, int a2)
{
    if (*(int*)search == -1)
    {
        m_FieldCC = 1;
        return false;
    }
    Win32DirEntry entry;
    if (!FindNextFileA(*(void**)search, &entry))
    {
        int lc = -1;
        m_FieldCC = sub_006E7730(a2, &entry, &lc);
    }
    else
    {
        m_FieldCC = sub_006E7730(a2, &entry, (int*)search);
    }
    return m_FieldCC == 0;
}

}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_17 (0x006E7C90, 108 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E7C90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E7C90.cpp --va 0x006E7C90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_17@Win32Drive@core@@|vfunc_17@Win32Drive@core@' --size 108

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_006E7C90 (PC 0x006E7C90, 108 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F054;
extern "C" int DAT_0072F068;

class Class_006E7C90 {
  public:
    int sub_006E7C90(int arg0);
    void sub_006E75D0(int, int, int);
    int sub_006E7670(int);
    char m_pad00[0xCC]; /* off 0x0 */
    int m_FieldCC;      /* off 0xCC */
};

int Class_006E7C90::sub_006E7C90(int arg0) {
    char buffer[260];

    sub_006E75D0(arg0, (int)(&buffer), 257);
    if (((int(__stdcall *)(int, int))DAT_0072F068)((int)(&buffer), 0)) {
        m_FieldCC = 0;
        return 1;
    }
    m_FieldCC = sub_006E7670(((int(__cdecl *)(void))DAT_0072F054)());
    return 0;
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_18 (0x006E7D00, 106 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E7D00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E7D00.cpp --va 0x006E7D00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_18@Win32Drive@core@@|vfunc_18@Win32Drive@core@' --size 106

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_006E7D00 (PC 0x006E7D00, 106 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F054;
extern "C" int DAT_0072F064;

class Class_006E7D00 {
  public:
    int sub_006E7D00(int arg0);
    void sub_006E75D0(int, int, int);
    int sub_006E7670(int);
    char m_pad00[0xCC]; /* off 0x0 */
    int m_FieldCC;      /* off 0xCC */
};

int Class_006E7D00::sub_006E7D00(int arg0) {
    char buf[260];

    sub_006E75D0(arg0, (int)(&buf), 257);
    if (((int(__stdcall *)(int))DAT_0072F064)((int)(&buf))) {
        m_FieldCC = 0;
        return 1;
    }
    m_FieldCC = sub_006E7670(((int(__cdecl *)(void))DAT_0072F054)());
    return 0;
}

// ============================================================================
// [VERIFIED] core::Win32Drive::vfunc_19 (0x006E7D70, 106 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E7D70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E7D70.cpp --va 0x006E7D70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_19@Win32Drive@core@@|vfunc_19@Win32Drive@core@' --size 106

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_006E7D70 (PC 0x006E7D70, 106 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F054;
extern "C" int DAT_0072F060;

class Class_006E7D70 {
  public:
    int sub_006E7D70(int arg0);
    void sub_006E75D0(int, int, int);
    int sub_006E7670(int);
    char m_pad00[0xCC]; /* off 0x0 */
    int m_FieldCC;      /* off 0xCC */
};

int Class_006E7D70::sub_006E7D70(int arg0) {
    char buf[260];

    sub_006E75D0(arg0, (int)(&buf), 257);
    if (((int(__stdcall *)(int))DAT_0072F060)((int)(&buf))) {
        m_FieldCC = 0;
        return 1;
    }
    m_FieldCC = sub_006E7670(((int(__cdecl *)(void))DAT_0072F054)());
    return 0;
}

