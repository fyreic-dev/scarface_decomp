// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageDebugItem.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageDebug::PauseMenuPageDebugItem::vfunc_05 (0x005E3000, 124 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Uses an input identifier to fetch two text values and a visibility flag, then updates the corresponding widgets.
// ============================================================================
// bin: pc
// va: 0x005E3000
// what: Uses an input identifier to fetch two text values and a visibility flag, then updates the corresponding widgets.
// tool: gpt-6.1-sol
// how: read

// sub_005E3000 v1.00 - thiscall: three sub_00491A70 lookups, IsNonEmptyNonExcludedName, two vcalls on f34/f38
extern "C" {
extern char DAT_007584C0;
extern char DAT_007584A0;
extern char DAT_00758480;
int __cdecl sub_00491A70(char* a, int b);
bool __cdecl IsNonEmptyNonExcludedName(int a);
}

class Pol {
public:
    #define V virtual void
    V vfunc_00(); V vfunc_01(); V vfunc_02(); V vfunc_03(); V vfunc_04(); V vfunc_05(); V vfunc_06(); V vfunc_07();
    V vfunc_08(); V vfunc_09(); V vfunc_10(); V vfunc_11(); V vfunc_12(); V vfunc_13(); V vfunc_14(); V vfunc_15();
    V vfunc_16(); V vfunc_17(); V vfunc_18(); V vfunc_19(); V vfunc_20(); V vfunc_21(); V vfunc_22(); V vfunc_23();
    V vfunc_24(); V vfunc_25(); V vfunc_26(); V vfunc_27(); V vfunc_28(); V vfunc_29(); V vfunc_30(); V vfunc_31();
    V vfunc_32(); V vfunc_33(); V vfunc_34(); V vfunc_35(); V vfunc_36(); V vfunc_37(); V vfunc_38(); V vfunc_39(int a, int b, int c);
    #undef V
};

class Pol2 {
public:
    #define V virtual void
    V vfunc_00(); V vfunc_01(); V vfunc_02(); V vfunc_03(); V vfunc_04(); V vfunc_05(); V vfunc_06(); V vfunc_07();
    V vfunc_08(); V vfunc_09(); V vfunc_10(); V vfunc_11(); V vfunc_12(); V vfunc_13(); V vfunc_14(); V vfunc_15();
    V vfunc_16(); V vfunc_17(bool a); V vfunc_18(); V vfunc_19(); V vfunc_20(); V vfunc_21(); V vfunc_22(); V vfunc_23();
    V vfunc_24(); V vfunc_25(); V vfunc_26(); V vfunc_27(); V vfunc_28(); V vfunc_29(); V vfunc_30(); V vfunc_31();
    V vfunc_32(); V vfunc_33(); V vfunc_34(); V vfunc_35(); V vfunc_36(); V vfunc_37(); V vfunc_38(); V vfunc_39(int a, int b, int c);
    #undef V
};

class T {
public:
    char pad[0x34];
    Pol* volatile f34;      // 0x34
    Pol2* volatile f38;     // 0x38
    void sub_005E3000(void* a1);
};

void T::sub_005E3000(void* a1) {
    int v = *(int*)((char*)a1 + 8);
    int r1 = sub_00491A70(&DAT_007584C0, v);
    if (f34) {
        f34->vfunc_39(r1, 0, 1);
    }
    *(bool*)&a1 = IsNonEmptyNonExcludedName(sub_00491A70(&DAT_007584A0, v));
    int r2 = sub_00491A70(&DAT_00758480, v);
    if (f38) {
        f38->vfunc_17(*(bool*)&a1);
        f38->vfunc_39(r2, 0, 1);
    }
}

