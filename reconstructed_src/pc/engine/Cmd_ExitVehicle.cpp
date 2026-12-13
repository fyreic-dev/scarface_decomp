// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_ExitVehicle.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_ExitVehicle::vfunc_01 (0x0053C1A0, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_ExitVehicle::vfunc_01 (0x0012E6A0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x0053C1A0
// what: AI command exit vehicle: when the character is in a vehicle and in state 3, makes it get out.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" void __cdecl sub_005423A0(...);
extern "C" int __cdecl sub_00542670(...);
struct C_005755d0 { int sub_005755D0(); };

extern "C" void __stdcall sub_0053C1A0(int unused, int obj)
{
    int value = (int)((C_005755d0*)obj)->sub_005755D0();
    if (value != 0) {
        if (*(int*)((char*)obj + 0x2e8) == 3) {
            sub_005423A0((unsigned int)obj);
            value = (int)sub_00542670((unsigned int)obj);
        }
    }
    return;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_ExitVehicle::vfunc_02 (0x0053CA60, 217 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks the associated object and conditionally resets a controller.
// ============================================================================
// bin: pc
// va: 0x0053CA60
// what: Checks the associated object and conditionally resets a controller.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0053CA60.cpp --va 0x0053CA60 --bin pc --match 'sub_0053CA60' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x0012D030 (sub_0012D030): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as sub_001100E0 (Proto 0x001100E0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0053CA60 (Proto 0x0012D030, 216 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005859A0();
    int sub_005755D0();
    int sub_00636650();
    int sub_00637370(int);
};

extern "C" float DAT_00763FFC;

class Class_0053CA60
{
public:
    bool sub_0053CA60(int a1, int a2);
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

bool Class_0053CA60::sub_0053CA60(int a1, int a2)
{
    int r_eax, r_edi, r_esi, t1;

    r_esi = (int)this;
    r_eax = ((Object*)a2)->sub_005755D0();
    if(!r_eax)return true;
    r_edi = ((Object*)r_eax)->sub_00636650();
    if (*(float*)(r_edi + 644) < DAT_00763FFC) {
        r_eax = m_Field08;
        if (r_eax != 6) {
            if (!r_eax) goto L_C6;
            if (r_eax == 7) {
                r_esi = 1;
                do {
                    r_eax = ((Object*)r_edi)->sub_00637370(r_esi);
                    if (r_eax) {
                        ((Object*)r_eax + 744)->sub_005859A0();
                    }
                    r_esi += 1;
                } while (r_esi < 6);
                r_eax = 1;
                return r_eax;
            }
            if (r_eax == 8) {
                r_esi = 0;
                do {
                    r_eax = ((Object*)r_edi)->sub_00637370(r_esi);
                    if (r_eax) {
                        ((Object*)r_eax + 744)->sub_005859A0();
                    }
                    r_esi += 1;
                } while (r_esi < 6);
                r_eax = 1;
                return r_eax;
            }
            r_eax = ((Object*)r_edi)->sub_00637370(r_eax);
            if (!r_eax) goto L_D1;
            ((Object*)r_eax + 744)->sub_005859A0();
            r_eax = 1;
            return r_eax;
        }
L_C6:
        ((Object*)a2 + 744)->sub_005859A0();
    }
L_D1:
L_D2:
    r_eax = 1;
    return r_eax;
}

