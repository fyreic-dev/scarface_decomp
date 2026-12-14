// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_MoveTo.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_MoveTo::vfunc_01 (0x0053D0A0, 75 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_MoveTo::vfunc_01 (0x0012F560), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x0053D0A0
// what: AI command move to: when the character is driving, works out the destination and sends the vehicle there.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_0053ce10 { void sub_0053CE10(unsigned int, unsigned int, unsigned int); };
extern "C" void __cdecl sub_005426B0(...);
extern "C" int __cdecl sub_00542930(...);
struct C_00575620 { int sub_00575620(); };

extern "C" void __fastcall sub_0053D0A0(char* value, int unused, int value2, int obj)
{
    int v_l12[3];
    *(unsigned char*)((char*)(int)value + 0x1e) = 0;
    int value3 = (int)((C_00575620*)obj)->sub_00575620();
    if (value3 == 2) {
        ((C_0053ce10*)(int)value)->sub_0053CE10((unsigned int)value2, (unsigned int)obj, (unsigned int)(int)&v_l12);
        sub_005426B0((unsigned int)obj, (unsigned int)1);
        value3 = (int)sub_00542930((unsigned int)obj, (unsigned int)(int)&v_l12);
    }
    return;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_MoveTo::vfunc_04 (0x0053D0F0, 90 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0053D0F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0053D0F0.cpp --va 0x0053D0F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@Cmd_MoveTo@AICommands@@|vfunc_04@Cmd_MoveTo@AICommands@' --size 90

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0053D0F0 (PC 0x0053D0F0, 90 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    bool sub_004FF3D0(int, int);
    int sub_00574010();
};

class Class_0053D0F0 {
  public:
    int sub_0053D0F0(int a1, int a2);
    void sub_0053CE10(int, int, int);
    char m_pad00[0x18];
    int m_Field18; // +0x18
    char m_pad1C[0x2];
    unsigned char m_Field1E; // +0x1E
};

int Class_0053D0F0::sub_0053D0F0(int a1, int a2) {
    char local_C[12];
    int value;

    value = ((Object *)a2)->sub_00574010();
    sub_0053CE10(a1, a2, (int)(&local_C));
    if (!m_Field1E) {
        if (!((Object *)value)->sub_004FF3D0((int)(&local_C), m_Field18)) {
            return 0;
        }
    }
    return 1;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_MoveTo::vfunc_06 (0x0053D150, 207 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Computes a position and dispatches a configured request in one of two modes.
// ============================================================================
// bin: pc
// va: 0x0053D150
// what: Computes a position and dispatches a configured request in one of two modes.
// how: read
// tool: gpt-6.1-sol
struct Vec {int x,y,z;};
struct Pair {int x,y;void sub_00570980(int,int,float);};
struct Info {Pair pair;int tag;char p[20];void*fn;void*data;int tail;void sub_004FA510();};
struct Out {void sub_00501D00(Vec*,Info*);void sub_00501A30(Vec*,Info*);};
struct Actor {Out*sub_00574010();};
extern "C" Pair* sub_005709A0(Pair*,int,float);
extern "C" float DAT_00763FFC;
extern "C" void sub_004FA480();
struct Self {char p[0x14];float value;int tag;char b1c,b1d;char data[2];void sub_0053CE10(int,Actor*,Vec*);void sub_0053D150(int,Actor*,int);};
void Self::sub_0053D150(int a1,Actor*a2,int a3) {
 Out*out=a2->sub_00574010();
 Pair temp;Vec vec;Info info;
 sub_0053CE10(a1,a2,&vec);
 info.sub_004FA510();
 if(value>DAT_00763FFC)info.pair=*sub_005709A0(&temp,3,value);
 else {temp.sub_00570980(1,0,value);info.pair=temp;}
 info.tag=tag;info.fn=(void*)sub_004FA480;info.data=data;
 if(b1d)out->sub_00501D00(&vec,&info);
 else out->sub_00501A30(&vec,&info);
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_MoveTo::vfunc_07 (0x0053D220, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_MoveTo::vfunc_07 (Proto 0x001137F0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0053D220
// what: Fetches the character's AI controller and passes it with a local 12-byte buffer to another command method.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_0053CE10 { int sub_0053CE10(unsigned int, unsigned int, unsigned int); };
struct C_00574010 { void sub_00574010(); };

extern "C" void __fastcall sub_0053D220(char* value, int unused, int value2, int obj, int unused2)
{
    int v_l12[3];
    ((C_00574010*)obj)->sub_00574010();
    ((C_0053CE10*)(int)value)->sub_0053CE10((unsigned int)value2, (unsigned int)obj, (unsigned int)(int)&v_l12);
    return;
}

