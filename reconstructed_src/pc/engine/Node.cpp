// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Node.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::Node::vfunc_07 (0x00643EF0, 42 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::Node::vfunc_07 (Proto 0x001F8B90), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00643EF0
// what: Calls a method on each of the fight node's children, then runs the branch's base version.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
};

struct C_006454f0 { void sub_006454F0(); };

extern "C" void __fastcall sub_00643EF0(char* value, int unused)
{
    int value2 = *(int*)((char*)(int)value + 0x2c);
    int index = 0;
    if (value2 > 0) {
        do {
            ((VObject*)*(int*)((char*)*(int*)((char*)(int)value + 0x30) + index * 4))->Unk_0F();
            ++index;
        } while (index < value2);
    }
    ((C_006454f0*)(int)value)->sub_006454F0();
    return;
}

// ============================================================================
// [VERIFIED] fight::Node::vfunc_10 (0x00643F20, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::Node::vfunc_10 (Proto 0x001F8BC0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00643F20
// what: Releases each of the fight node's children in reverse order, empties the list, then runs the branch's base version.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

struct C_00645520 { void sub_00645520(); };

extern "C" void __fastcall sub_00643F20(char* value, int unused)
{
    int count = *(int*)((char*)(int)value + 0x2c) - 1;
    if (count >= 0) {
        do {
            ((VObject*)*(int*)((char*)*(int*)((char*)(int)value + 0x30) + count * 4))->Unk_01();
            --count;
        } while (count >= 0);
    }
    *(int*)((char*)(int)value + 0x2c) = 0;
    ((C_00645520*)(int)value)->sub_00645520();
    return;
}

// ============================================================================
// [VERIFIED] fight::Node::vfunc_08 (0x00643F50, 58 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::Node::vfunc_08 (Proto 0x001F8BF0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Node::vfunc_08 (Proto 0x00643F50, 58 bytes)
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
    virtual void vfunc_08();
    virtual void vfunc_09(int);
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
    virtual void vfunc_28(int);
};

extern "C" void __cdecl sub_006455B0(void);

namespace fight {

class Node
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
    virtual bool vfunc_08();
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
    int m_Field30; // +0x30
};

bool Node::vfunc_08()
{
    int r_ebp, r_ebx, t2;

    sub_006455B0();
    r_ebp = m_Field2C;
    r_ebx = 0;
    if (r_ebp > 0) {
        do {
            t2 = *(int*)(m_Field30 + (r_ebx * 4));
            if (*(int*)(m_Field30 + (r_ebx * 4))) {
                ((Object*)t2)->vfunc_28((int)this);
                ((Object*)t2)->vfunc_09((int)this);
            }
            r_ebx += 1;
        } while (r_ebx < r_ebp);
    }
    return true;
}

}

// ============================================================================
// [VERIFIED] fight::Node::vfunc_09 (0x00643F90, 43 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::Node::vfunc_09 (Proto 0x001F8C30), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Node::vfunc_09 (Proto 0x00643F90, 43 bytes)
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10(int);
};

namespace fight {

class Node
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
    virtual bool vfunc_09();
    void sub_006455E0();
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
    int m_Field30; // +0x30
};

bool Node::vfunc_09()
{
    int r_esi;

    r_esi = m_Field2C;
    r_esi -= 1;
    if (r_esi >= 0) {
        do {
            ((Object*)*(int*)(m_Field30 + (r_esi * 4)))->vfunc_10((int)this);
            r_esi -= 1;
        } while (r_esi >= 0);
    }
    sub_006455E0();
    return true;
}

}

// ============================================================================
// [VERIFIED] fight::Node::vfunc_11 (0x00643FC0, 84 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns this object when the local check and every nonnull child's virtual check pass, otherwise returns zero.
// ============================================================================
// bin: pc
// va: 0x00643FC0
// what: Returns this object when the local check and every nonnull child's virtual check pass, otherwise returns zero.
// tool: gpt-6.1-sol
// how: read

struct Obj_00643FC0 {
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
    virtual bool v22(int);
};

class Class_00643FC0 {
public:
    char m_pad00[0x2C];
    int m_Field2C;
    int m_Field30;
    int sub_00643FC0(int a1);
    bool sub_006454D0(int);
};

int Class_00643FC0::sub_00643FC0(int a1)
{
    bool bl = true;
    if (sub_006454D0(a1)) {
        int edi = 0;
        if (m_Field2C > 0) {
            do {
                int p = ((int*)m_Field30)[edi];
                if (p && !((Obj_00643FC0*)p)->v22(a1)) {
                    bl = false;
                }
                edi++;
            } while (edi < m_Field2C);
        }
        if (bl) {
            return (int)this;
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] fight::Node::vfunc_12 (0x00644020, 95 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::Node::vfunc_12 (Proto 0x001F8CC0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00644020
// what: Checks the given value against the fight node and each of its children, setting an output flag to false when a child fails.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct il2c_vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual int s22(int);
};

struct C_006454d0 { int sub_006454D0(unsigned int); };

extern "C" bool __fastcall sub_00644020(char* self, int edx_unused, int a4, int a8)
{
    int t1001;
    int t1003;
    int t1006;
    int t1007;
    int t1010;
    int t1012;
    int t1013;
    int t1014;
    int t1018;
    bool t1022;
    bool t1027;
    bool t1031;
    t1001 = (int)((int)(a4));
    t1003 = (int)((int)(a8));
    t1006 = (int)((int)(self));
    *(unsigned char*)((char*)(t1003)) = (unsigned char)((int)1);
    t1007 = (int)((C_006454d0*)((int)(self)))->sub_006454D0((unsigned int)(t1001));
    if ((unsigned char)(t1007) != (unsigned char)0) {
        t1010 = (int)(*(int*)((char*)(t1006) + 44));
        t1012 = (int)((int)0);
        if (t1010 > (int)0) {
            for (;;) {
                t1013 = (int)(*(int*)((char*)(t1006) + 48));
                t1014 = (int)(*(int*)((char*)(t1013) + (t1012)*4));
                if (t1014 != (int)0 && (t1010 = (int)((il2c_vc0*)(t1014))->s22((int)(t1001)), (unsigned char)(t1010) == (unsigned char)0)) {
                    break;
                }
                t1018 = (int)(*(int*)((char*)(t1006) + 44));
                t1012 = (int)(t1012 + (int)1);
                if (t1012 >= t1018) {
                    t1022 = true;
                    return (bool)(t1022);
                    break;
                }
            }
            *(unsigned char*)((char*)(t1003)) = (unsigned char)((int)0);
        }
        t1027 = true;
        return (bool)(t1027);
    }
    t1031 = false;
    return (bool)(t1031);
}

// ============================================================================
// [VERIFIED] fight::Node::vfunc_03 (0x00644690, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Node::vfunc_03 (0x00644690, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00644250(void);
extern "C" void __cdecl sub_006E9810(int);

namespace fight {

class Node
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Node* vfunc_03(int a1);
};

Node* Node::vfunc_03(int a1)
{
    sub_00644250();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

