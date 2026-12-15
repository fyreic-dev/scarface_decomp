// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/Mix.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::Mix::vfunc_12 (0x006F6060, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryAllocatorMalloc::vfunc_12 (0x0028D100), which was matched first;
// its addresses and names were swapped for this function's.
// audio::Mix::vfunc_12 (0x006F6060, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00811DA8;

namespace audio {

class Mix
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
    virtual int vfunc_12();
};

int Mix::vfunc_12()
{
    return DAT_00811DA8;
}

}

// ============================================================================
// [VERIFIED] audio::Mix::vfunc_06 (0x006F6580, 288 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Validates the stream version, reads two stored values, and creates and loads the requested number of child objects.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006F6580.cpp --va 0x006F6580 --bin pc --match sub_006F6580@12
// bin: pc
// what: Validates the stream version, reads two stored values, and creates and loads the requested number of child objects.
// va: 0x006F6580
// tool: gpt-6.1-sol
// how: read

extern "C" { extern char DAT_00735DBC[]; int __cdecl sub_006DC190(const char*,int); void* __cdecl sub_006EDF50(unsigned); bool __cdecl sub_006F33D0(int,unsigned*); }
struct String { char p[12]; void sub_006EB7A0(const char*,int); const char* sub_006EB6D0(); void sub_006EBBD0(); String(const char* p,int n) { sub_006EB7A0(p,n); } ~String() { sub_006EBBD0(); } };
struct Name { int key; Name(const String& s) { const char* text=((String&)s).sub_006EB6D0(); key=sub_006DC190(text,0); } };
struct Parent { char p[0x30]; unsigned a,b; };
struct Class_006F62E0 { virtual bool load(int); char p[52]; Class_006F62E0(const Name&,Parent*); static void* operator new(unsigned n){return sub_006EDF50(n);} static void operator delete(void*); };
extern "C" bool __fastcall sub_006F6580(Parent* s,int,int stream) {
unsigned version, count;
if(!sub_006F33D0(stream,&version) || version!=1) return false;
if(!sub_006F33D0(stream,&s->a)) return false;
if(!sub_006F33D0(stream,&s->b)) return false;
if(!sub_006F33D0(stream,&count)) return false;
for(unsigned i=0;i<count;++i) {
Class_006F62E0* obj=new Class_006F62E0(Name(String(DAT_00735DBC,1)),s);
if(!obj->load(stream)) return false;
}
return true;
}

// ============================================================================
// [VERIFIED] audio::Mix::vfunc_05 (0x006F66A0, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::Mix::vfunc_05 (0x002D7990), which was matched first;
// its addresses and names were swapped for this function's.
// audio::Mix::vfunc_05 (0x006F66A0, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006F6430(void);

namespace audio {

class Mix
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
    virtual void vfunc_06(int);
};

void Mix::vfunc_05(int a1)
{
    sub_006F6430();
    vfunc_06(a1);
}

}

// ============================================================================
// [VERIFIED] audio::Mix::vfunc_03 (0x006F66C0, 74 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs derived and base cleanup and optionally frees the object through its allocator.
// ============================================================================
// bin: pc
// va: 0x006F66C0
// what: Runs derived and base cleanup and optionally frees the object through its allocator.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_006F66C0.cpp --va 0x006F66C0 --bin pc --match sub_006F66C0@Obj
extern "C" char DAT_00772E38[];
struct A {void sub_006F6430();void sub_006ED0C0();};
struct Base{int x;};
struct Global{int pad;Base base;__forceinline Base* get(){return this?&base:0;}};
extern "C" Global* DAT_00811DA8;
extern "C" void __cdecl sub_006EE890(void*,void*);
struct Obj{void*vt;Obj*sub_006F66C0(int);};
Obj*Obj::sub_006F66C0(int flags){
 vt=DAT_00772E38;((A*)this)->sub_006F6430();((A*)this)->sub_006ED0C0();
 if(flags&1)sub_006EE890(DAT_00811DA8->get(),this);return this;
}

