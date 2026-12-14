// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MortarWeaponStateProp.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MortarWeaponStateProp::vfunc_72 (0x00607740, 128 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00607740
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00607740.cpp --va 0x00607740 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_72@MortarWeaponStateProp@@|vfunc_72@MortarWeaponStateProp@' --size 128

// origin-tool: Claude Opus 5.5

// sub_00607740 (PC 0x00607740, 128 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080AC04;
extern "C" bool __cdecl sub_0060FD30(int, int, int);

class Class_00607740 {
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
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual bool vfunc_74(int, int);
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    bool sub_00607740(bool a1);
    int sub_00575460();
    void sub_0060E090(int);
    void sub_0060E8D0(int, int);
    char m_pad04[0x128];
    int m_Field12C; // +0x12C
    char m_pad130[0x8];
    int m_Field138; // +0x138
    char m_pad13C[0x4];
    int m_Field140; // +0x140
    char m_pad144[0x1C];
    int m_Field160; // +0x160
};

struct Unk_00607740_2 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

bool Class_00607740::sub_00607740(bool a1) {
    if (!a1) {
        if (m_Field138 > 0) {
            if (vfunc_74(0, 0)) {
                sub_0060E8D0(2, 0);
                vfunc_81();
                m_Field12C = ((Unk_00607740_2 *)DAT_0080AC04)->unk2C;
                sub_0060E090(0);
                if (sub_0060FD30(sub_00575460(), (int)this, m_Field160)) {
                    m_Field140 += 1;
                    return true;
                }
            }
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] MortarWeaponStateProp::vfunc_73 (0x006077C0, 176 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks eligibility, updates state and timing, tries a request with selected stored parameters and increments a counter on success.
// ============================================================================
// bin: pc
// va: 0x006077C0
// what: Checks eligibility, updates state and timing, tries a request with selected stored parameters and increments a counter on success.
// tool: gpt-6.1-sol
// how: read

extern "C" char* DAT_0080AC04;
extern "C" bool __cdecl sub_0060FD30(int,void*,int);
struct Self {
virtual void v00()=0;
virtual void v01()=0;
virtual void v02()=0;
virtual void v03()=0;
virtual void v04()=0;
virtual void v05()=0;
virtual void v06()=0;
virtual void v07()=0;
virtual void v08()=0;
virtual void v09()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void v18()=0;
virtual void v19()=0;
virtual void v20()=0;
virtual void v21()=0;
virtual void v22()=0;
virtual void v23()=0;
virtual void v24()=0;
virtual void v25()=0;
virtual void v26()=0;
virtual void v27()=0;
virtual void v28()=0;
virtual void v29()=0;
virtual void v30()=0;
virtual void v31()=0;
virtual void v32()=0;
virtual void v33()=0;
virtual void v34()=0;
virtual void v35()=0;
virtual void v36()=0;
virtual void v37()=0;
virtual void v38()=0;
virtual void v39()=0;
virtual void v40()=0;
virtual void v41()=0;
virtual void v42()=0;
virtual void v43()=0;
virtual void v44()=0;
virtual void v45()=0;
virtual void v46()=0;
virtual void v47()=0;
virtual void v48()=0;
virtual void v49()=0;
virtual void v50()=0;
virtual void v51()=0;
virtual void v52()=0;
virtual void v53()=0;
virtual void v54()=0;
virtual void v55()=0;
virtual void v56()=0;
virtual void v57()=0;
virtual void v58()=0;
virtual void v59()=0;
virtual void v60()=0;
virtual void v61()=0;
virtual void v62()=0;
virtual void v63()=0;
virtual void v64()=0;
virtual void v65()=0;
virtual void v66()=0;
virtual void v67()=0;
virtual void v68()=0;
virtual void v69()=0;
virtual void v70()=0;
virtual void v71()=0;
virtual void v72()=0;
virtual void v73()=0;
virtual bool v74(int,int)=0;
virtual bool v75()=0;
virtual void v76()=0;virtual void v77()=0;virtual void v78()=0;virtual void v79()=0;virtual void v80()=0;virtual void v81()=0;
char p0[0x12c-4];int f12c,f130;char p134[4];int f138;char p13c[4];int f140;char p144[0x1c];int f160;int f164;
void sub_0060E8D0(int,int);void sub_0060E090(int);int sub_00575460();bool sub_006077C0(int);
};
bool Self::sub_006077C0(int arg) {
if(f138>0&&v74(arg,1)) {
sub_0060E8D0(3,0);v81();
if(v75())f130=*(int*)(DAT_0080AC04+0x2c);else f12c=*(int*)(DAT_0080AC04+0x2c);
sub_0060E090(0);
bool ok;
if(f164)ok=sub_0060FD30(sub_00575460(),this,f164);
else ok=sub_0060FD30(sub_00575460(),this,f160);
if(ok){f140+=1;return true;}
}
return false;
}

// ============================================================================
// [VERIFIED] MortarWeaponStateProp::vfunc_04 (0x006079C0, 119 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably computes two derived values from this object's sub-fields and stores them, returning the last one computed.
// ============================================================================
// bin: pc
// va: 0x006079C0
// what: Probably computes two derived values from this object's sub-fields and stores them, returning the last one computed.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006079C0.cpp --va 0x006079C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@MortarWeaponStateProp@@|vfunc_04@MortarWeaponStateProp@' --size 119

// Same machine code as sub_001ED0B0 (0x001ED0B0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007DCE70[];
extern "C" int __cdecl sub_00444540(int, int);
extern "C" void __stdcall sub_0060DE40(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Unk_006079C0 {
    char pad_00[0xF8]; /* off 0x0 */
    int unkF8;         /* off 0xF8 */
    int unkFC;         /* off 0xFC */
};

class Class_006079C0 {
  public:
    int sub_006079C0(int arg0);
    char m_pad00[0x150];      /* off 0x0 */
    Unk_006079C0 *m_Field150; /* off 0x150 */
    char m_pad154[0xC];       /* off 0x154 */
    int m_Field160;           /* off 0x160 */
    int m_Field164;           /* off 0x164 */
};

int Class_006079C0::sub_006079C0(int arg0) {
    int value;

    sub_0060DE40(arg0);
    value = m_Field150->unkF8;
    value = sub_00444540(value, 0);
    value = sub_007027CC(value, 0, (int)DAT_007B8C70, (int)DAT_007DCE70, 0);
    m_Field160 = value;
    value = m_Field150->unkFC;
    if (value) {
        value = sub_00444540(value, 0);
        value = sub_007027CC(value, 0, (int)DAT_007B8C70, (int)DAT_007DCE70, 0);
        m_Field164 = value;
    }
    return value;
}

// ============================================================================
// [VERIFIED] MortarWeaponStateProp::vfunc_01 (0x00607A40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MortarWeaponStateProp::vfunc_01 (0x00607A40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006078B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class MortarWeaponStateProp
{
public:
    virtual void vfunc_00();
    virtual MortarWeaponStateProp* vfunc_01(int a1);
};

MortarWeaponStateProp* MortarWeaponStateProp::vfunc_01(int a1)
{
    sub_006078B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

