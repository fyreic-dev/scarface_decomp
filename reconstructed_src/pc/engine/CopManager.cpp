// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CopManager.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CopManager::vfunc_00 (0x0051ADB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CopManager::vfunc_00 (0x0051ADB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0051AD60(void);
extern "C" void __cdecl sub_0043CE70(int);

class CopManager
{
public:
    virtual CopManager* vfunc_00(int a1);
};

CopManager* CopManager::vfunc_00(int a1)
{
    sub_0051AD60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CopManager::vfunc_02 (0x0051AE00, 360 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores the average position of the active list's objects when the list is nonempty.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0051AE00.cpp --va 0x0051AE00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_0051AE00@C
// bin: pc
// what: Stores the average position of the active list's objects when the list is nonempty.
// va: 0x0051AE00
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_0072F994,DAT_00763FFC;extern "C" int DAT_0082FEC4;
extern "C" void sub_005E1BB0(...);
struct V{float x,y,z;V(){}V(float a,float b,float c):x(a),y(b),z(c){}V operator+(const V&o)const{return V(x+o.x,y+o.y,z+o.z);}V&operator=(const V&o){x=o.x;y=o.y;z=o.z;return*this;}V&operator+=(const V&o){x+=o.x;y+=o.y;z+=o.z;return*this;}V operator*(double s)const{float f=(float)s;return V(x*s,y*f,z*f);}};
struct Item{char pad[0x64];V pos;const V&get()const{return pos;}};
struct List{char pad[0x30];Item**data;int p34;short count;};
struct Mgr{List*sub_004BF5D0(int);};extern "C" Mgr DAT_0082FEC0;
struct C{int pad;V value;void sub_0051AE00(int,int,int);};
void C::sub_0051AE00(int,int,int){
 sub_005E1BB0(11);
 List*l=DAT_0082FEC0.sub_004BF5D0(DAT_0082FEC4);int n=l->count;
 if(n>0){V sum(DAT_0072F994,0,0);for(int i=0;i<n;++i)sum+=l->data[(short)i]->get();double inv=DAT_00763FFC/(float)n;value=sum*inv;}
 sub_005E1BB0();
}

