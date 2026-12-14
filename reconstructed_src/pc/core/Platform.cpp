// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/Platform.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::Platform::vfunc_01 (0x006DF4B0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DF4B0
// what: 
// tool: the portal's starter code (no AI)

// core::Platform::vfunc_01 (PC 0x006DF4B0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class Platform
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    char m_pad04[0x10];
    int m_Field14; // +0x14
};

void Platform::vfunc_01()
{
    m_Field14 += -1;
}

}

// ============================================================================
// [VERIFIED] core::Platform::vfunc_04 (0x006DF4C0, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DF4C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DF4C0.cpp --va 0x006DF4C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@Platform@core@@|vfunc_04@Platform@core@' --size 24

// core::Platform::vfunc_04 (PC 0x006DF4C0, 24 bytes)

extern "C" int DAT_0072F268;
extern "C" int DAT_0072F288;

namespace core {

class Platform {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    int m_Field04; // +0x04
};

int Platform::vfunc_04() {
    int value = m_Field04;
    if (value == 0) {
        value = ((int(__cdecl *)(void))DAT_0072F288)();
        if (value == 0) {
            return ((int(__cdecl *)(void))DAT_0072F268)();
        }
    }
    return value;
}

} // namespace core

// ============================================================================
// [VERIFIED] core::Platform::vfunc_07 (0x006DF4E0, 68 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DF4E0
// what: Takes a message handler off the platform's list; when the list is then empty and there is a window,
// what: gives the window its earlier window procedure back (SetWindowLongA with GWL_WNDPROC).
// tool: Claude Fable 5.2

// core::Platform::vfunc_07 (PC 0x006DF4E0, 68 bytes)
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(void* window, int index, long value);

namespace core {

struct Class_006DF4E0_Handler
{
    int m_Field00;
    Class_006DF4E0_Handler* m_Next;   // +0x04
};

class Platform
{
public:
    void vfunc_07(Class_006DF4E0_Handler* handler);
    int m_Field00;
    void* m_Window;                    // +0x04
    int m_Field08;
    long m_WindowProcedure;            // +0x0C: the one the window had before
    Class_006DF4E0_Handler* m_Handlers;   // +0x10
};

void Platform::vfunc_07(Class_006DF4E0_Handler* handler)
{
    Class_006DF4E0_Handler** link = &m_Handlers;
    while (*link) {
        if (*link == handler) {
            *link = handler->m_Next;
            break;
        }
        link = &(*link)->m_Next;
    }
    if (m_Handlers == 0 && m_Window != 0) {
        SetWindowLongA(m_Window, -4, m_WindowProcedure);
    }
}

}

// ============================================================================
// [VERIFIED] core::Platform::vfunc_06 (0x006DF590, 50 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DF590
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DF590.cpp --va 0x006DF590 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@Platform@core@@|vfunc_06@Platform@core@' --size 50

// origin-what:
// origin-tool: the portal's starter code (no AI)

// core::Platform::vfunc_06 (PC 0x006DF590, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F28C;
extern "C" char sub_006DF530[];

namespace core {

struct Unk_006DF590_2 {
    char pad_00[0x4]; /* off 0x0 */
    int unk04;        /* off 0x4 */
};

class Platform {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06(int a1);
    int m_Field04; // +0x04
    char m_pad08[0x4];
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

int Platform::vfunc_06(int a1) {
    Unk_006DF590_2 *ptr;

    if (!m_Field10) {
        if (m_Field04) {
            m_Field0C = ((int(__stdcall *)(int, int, int))DAT_0072F28C)(m_Field04, -4, (int)sub_006DF530);
        }
    }
    ptr = (Unk_006DF590_2 *)a1;
    ptr->unk04 = m_Field10;
    m_Field10 = a1;
    return a1;
}

} // namespace core

