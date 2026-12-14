// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, om/EntityLoader.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::EntityLoader::vfunc_03 (0x006EC670, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// om::EntityLoader::vfunc_03 (0x006EC670, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073523C[];
extern "C" char DAT_007F6474[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace om {

class EntityLoader
{
public:
    virtual EntityLoader* vfunc_03(int a1);
};

EntityLoader* EntityLoader::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0073523C;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F6474, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] om::EntityLoader::vfunc_04 (0x006EC6A0, 245 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Builds a stream context, reads a type name, resolves its 64-bit key through a factory, loads the result, and writes object and value outputs.
// ============================================================================
// bin: pc
// va: 0x006EC6A0
// what: Builds a stream context, reads a type name, resolves its 64-bit key through a factory, loads the result, and writes object and value outputs.
// tool: gpt-6.1-sol
// how: read

extern "C" int __cdecl sub_006EDCA0();
extern "C" void sub_0047C680();
struct Data {int v[4];};
struct Reader {
 char storage[36];
 void sub_006EDEA0(void*);
 void sub_006EDB60();
};
struct Bridge {void* p;int flags;void sub_006EDCB0(Reader*,bool);};
struct Context {Bridge* bridge;Data* data;void (*cb)();};
struct Text {char storage[12];void sub_006EB6A0();const char* sub_006EB6D0();void sub_006EBBD0();};
extern "C" void __cdecl sub_006ECC20(Context*,Text*);
extern "C" __int64 __cdecl sub_006DC130(const char*,int,int);
struct Result {
 virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6(Context*);
 char pad[20];int val;
};
struct Factory {virtual void f0();virtual Result* f1(__int64*);};
struct Obj {int a,b;Factory* factory;void sub_006EC6A0(Result**,int*,void*,int,int);};
void Obj::sub_006EC6A0(Result** out,int* val,void* stream,int,int) {
 int a=sub_006EDCA0();
 int b=sub_006EDCA0();
 int c=sub_006EDCA0();
 int d=sub_006EDCA0();
 Data data={{d,c,b,a}};
 Reader reader;
 reader.sub_006EDEA0(stream);
 Bridge bridge;
 bridge.sub_006EDCB0(&reader,false);
 Context ctx={&bridge,&data,sub_0047C680};
 __int64 id=0;
 Text text;
 text.sub_006EB6A0();
 sub_006ECC20(&ctx,&text);
 const char* p=text.sub_006EB6D0();
 id=sub_006DC130(p,0,0);
 text.sub_006EBBD0();
 Result* r=factory->f1(&id);
 r->f0();
 r->f6(&ctx);
 *out=r;
 *val=r->val;
 reader.sub_006EDB60();
}

