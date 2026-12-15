// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Bank.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::Bank::vfunc_03 (0x006482D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Bank::vfunc_03 (0x006482D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006482C0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace fight {

class Bank
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Bank* vfunc_03(int a1);
};

Bank* Bank::vfunc_03(int a1)
{
    sub_006482C0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] fight::Bank::vfunc_11 (0x006482F0, 66 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::Bank::vfunc_11 (Proto 0x001FB680), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006482F0
// what: When the fight bank accepts the given value, asks each of its entries and returns the first non-zero answer.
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
    virtual int Unk_0B(int);
};

struct C_006454d0 { int sub_006454D0(unsigned int); };

extern "C" int __fastcall sub_006482F0(char* value, int unused, int value2)
{
    int result;
    if ((unsigned char)(int)((C_006454d0*)(int)value)->sub_006454D0((unsigned int)value2) == 0) {
        return 0;
    }
    int value3 = *(int*)((char*)(int)value + 0x20);
    int index = 0;
    if (value3 > 0) {
        do {
            result = ((VObject*)*(int*)((char*)*(int*)((char*)(int)value + 0x24) + index * 4))->Unk_0B(value2);
            if (result != 0) {
                return result;
            }
            ++index;
        } while (index < value3);
    }
    result = 0;
    return result;
}

// ============================================================================
// [VERIFIED] fight::Bank::vfunc_12 (0x00648340, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true if the condition holds and any child in the list accepts the given values.
// ============================================================================
// bin: pc
// va: 0x00648340
// what: Returns true if the condition holds and any child in the list accepts the given values.
// tool: claude-haiku
struct VObj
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual bool vfunc_12(int, int);
};

class Class_00648340
{
public:
    bool sub_00648340(int a1, int a2);
    bool sub_006454D0(int a1);
    char m_pad00[0x20];
    int m_Field20; // +0x20
    VObj** m_Field24; // +0x24
};

bool Class_00648340::sub_00648340(int a1, int a2)
{
    if (!sub_006454D0(a1)) {
        return false;
    }
    int n = m_Field20;
    for (int i = 0; i < n; i++) {
        if (m_Field24[i]->vfunc_12(a1, a2)) {
            return true;
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] fight::Bank::vfunc_13 (0x006483A0, 260 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Parses a named declaration, grows its buffer, clears and reads an optional nested list, and returns the reader's error result.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006483A0.cpp --va 0x006483A0 --bin pc --match sub_006483A0@Obj
// bin: pc
// what: Parses a named declaration, grows its buffer, clears and reads an optional nested list, and returns the reader's error result.
// va: 0x006483A0
// tool: gpt-6.1-sol
// how: read

namespace choreo{struct ScriptReader{
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual bool valid();virtual void v5();virtual void v6();virtual void begin(int);virtual void end();virtual void v9();virtual void v10();virtual void readString(int,char*,int,int);virtual void readFloat(int,float*,int);
bool sub_00647E00(int);bool sub_00646620();
};}
extern "C" int DAT_00830868,DAT_0083086c,DAT_007eba78,DAT_007eba7c,DAT_007eba80,DAT_007eba84;
struct List{char pad[12];void sub_00643EC0();void sub_006448F0(int,choreo::ScriptReader*);};
struct Count{int a,value;void sub_00643E60(int);};
struct Obj{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void setName(const char*);
char pad[12];List list;Count count;
void sub_00645A20(choreo::ScriptReader*,int);bool sub_006483A0(choreo::ScriptReader*);};
__forceinline bool check(choreo::ScriptReader*r){if(!r->valid())return false;if(r->sub_00647E00(DAT_00830868))return true;return false;}
bool Obj::sub_006483A0(choreo::ScriptReader*r){
char buffer[256];
if(!check(r))return false;
r->begin(DAT_007eba78);
r->readString(DAT_007eba7c,buffer,256,0);
setName(buffer);
int old=count.value;
float amount=0;
r->readFloat(DAT_007eba84,&amount,0);
r->valid();
count.sub_00643E60(old+(int)amount);
list.sub_00643EC0();
if(r->valid()&&r->sub_00647E00(DAT_0083086c))list.sub_006448F0(DAT_007eba80,r);
sub_00645A20(r,-1);
r->end();
return r->sub_00646620();
}

