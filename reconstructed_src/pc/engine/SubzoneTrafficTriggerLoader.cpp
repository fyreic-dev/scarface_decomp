// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SubzoneTrafficTriggerLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SubzoneTrafficTriggerLoader::vfunc_06 (0x00602AE0, 255 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates a record from a processed string and three integers, narrows the last two to 16 bits, and appends it if the pool has space.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00602AE0.cpp --va 0x00602AE0 --bin pc --match sub_00602AE0
// bin: pc
// what: Creates a record from a processed string and three integers, narrows the last two to 16 bits, and appends it if the pool has space.
// va: 0x00602AE0
// tool: floor-recovery
// how: read

extern "C" void _ReadWriteBarrier();
extern "C" void* __cdecl OperatorNew(unsigned);
struct Class_0043C730{int x;void sub_0043C710(int);void sub_0043C730();Class_0043C730(int n){sub_0043C710(n);}~Class_0043C730(){sub_0043C730();}};
struct Reader{void sub_006EB050(void*,int,int,int);};
struct Input{char pad[0x284];Reader* reader;};
struct Rec{unsigned a,b;unsigned short c[2];};
struct Pool{char pad[0x24];Rec** end;Rec** cap;};
extern "C" Pool* DAT_0082C020;
extern "C" void __cdecl sub_004C1150(Input*,char*,int);
extern "C" unsigned __cdecl sub_004990F0(const char*,int);
void __stdcall sub_00602AE0(int a,int b,Input* input,int d){
 Class_0043C730 guard(9);char buf[256];unsigned temp;
 Rec* rec=(Rec*)OperatorNew(12);
 sub_004C1150(input,buf,256);
 rec->b=sub_004990F0(buf,0);
 input->reader->sub_006EB050(&temp,1,4,1);rec->a=temp;
 for(int i=0;i<2;++i){Reader* r=input->reader;_ReadWriteBarrier();r->sub_006EB050(&temp,1,4,1);rec->c[i]=(unsigned short)temp;}
 Pool* p=DAT_0082C020;if(p->end<p->cap){Rec** dst=p->end++;if(dst)*dst=rec;}
}

