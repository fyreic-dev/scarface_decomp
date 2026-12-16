// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/NISStreamDataLoader.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISStreamDataLoader::vfunc_06 (0x004413E0, 460 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Allocates a record, hashes the first streamed name as its ID, and reads a second name, four unsigned values, and a float into it.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004413E0.cpp --va 0x004413E0 --bin pc --match sub_004413E0
// bin: pc
// what: Allocates a record, hashes the first streamed name as its ID, and reads a second name, four unsigned values, and a float into it.
// va: 0x004413E0
// tool: floor-recovery
// how: read

void* __cdecl operator new(unsigned);
void __cdecl operator delete(void*);
extern "C" unsigned __cdecl sub_006DC230(const char*,unsigned);
struct Stream {void sub_006EB050(void*,unsigned,unsigned,unsigned);};
template<class T> __forceinline T read(Stream*s){T value;s->sub_006EB050(&value,1,sizeof(T),1);return value;}
struct Loader {char p[0x284];Stream* stream;};
struct Class_00668440_and_005E1BB0 {
 unsigned value;
 Class_00668440_and_005E1BB0(const char*s);
 ~Class_00668440_and_005E1BB0();
 Class_00668440_and_005E1BB0* sub_00668440(const char*);
 void sub_005E1BB0();
};
struct Field {char p[8];void sub_00668370(const Class_00668440_and_005E1BB0&);};
struct Class_004412E0 {unsigned a;Field name;unsigned c,d,e,f;float g;Class_004412E0();};
void __stdcall sub_004413E0(Class_004412E0**out,unsigned*uid,Loader*loader,int unused) {
 char buffer[256]={0};
 Class_004412E0* item=new Class_004412E0;
 unsigned n=read<unsigned char>(loader->stream);
 loader->stream->sub_006EB050(buffer,n,1,1);buffer[n]=0;
 *uid=sub_006DC230(buffer,0);*out=item;
 n=read<unsigned char>(loader->stream);
 loader->stream->sub_006EB050(buffer,n,1,1);buffer[n]=0;
 item->name.sub_00668370(Class_00668440_and_005E1BB0(buffer));
 item->c=read<unsigned>(loader->stream);
 item->d=read<unsigned>(loader->stream);
 item->e=read<unsigned>(loader->stream);
 item->f=read<unsigned>(loader->stream);
 item->g=read<float>(loader->stream);
}

// ============================================================================
// [VERIFIED] NISStreamDataLoader::vfunc_03 (0x005F7A30, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISStreamDataLoader::vfunc_03 (0x005F7A30, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0043D6E0(void);
extern "C" void __cdecl sub_006E9810(int);

class NISStreamDataLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISStreamDataLoader* vfunc_03(int a1);
};

NISStreamDataLoader* NISStreamDataLoader::vfunc_03(int a1)
{
    sub_0043D6E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISStreamDataLoader::vfunc_04 (0x006E9E70, 27 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameGroupLoader::vfunc_04 (Proto 0x001FE150), which was matched first;
// its addresses and names were swapped for this function's.
// NISStreamDataLoader::vfunc_04 (Proto 0x006E9E70, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class NISStreamDataLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1, int a2, int a3, int a4, int a5);
    virtual void vfunc_05();
    virtual void vfunc_06(int, int, int, int);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

void NISStreamDataLoader::vfunc_04(int a1, int a2, int a3, int a4, int a5)
{
    vfunc_06(a1, a2, m_Field10, a5);
}

