// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AnimationLoaderObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AnimationLoaderObject::vfunc_00 (0x0056DA00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationLoaderObject::vfunc_00 (0x0056DA00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00825920[];

class AnimationLoaderObject
{
public:
    virtual void* vfunc_00();
};

void* AnimationLoaderObject::vfunc_00()
{
    return DAT_00825920;
}

// ============================================================================
// [VERIFIED] AnimationLoaderObject::vfunc_01 (0x0056DA80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationLoaderObject::vfunc_01 (0x0056DA80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0056DA10(void);
extern "C" void __cdecl sub_0043CE70(int);

class AnimationLoaderObject
{
public:
    virtual void vfunc_00();
    virtual AnimationLoaderObject* vfunc_01(int a1);
};

AnimationLoaderObject* AnimationLoaderObject::vfunc_01(int a1)
{
    sub_0056DA10();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AnimationLoaderObject::vfunc_04 (0x0056DAD0, 245 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes the object, creates a tracked resource slot and callback, submits its numbered text properties, and releases the resource.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0056DAD0.cpp --va 0x0056DAD0 --bin pc --match sub_0056DAD0@Obj
// bin: pc
// what: Initializes the object, creates a tracked resource slot and callback, submits its numbered text properties, and releases the resource.
// va: 0x0056DAD0
// tool: gemini-4 (high effort)
// how: read

struct Obj;

struct Pool {
    int m_00;
    Obj** cur;
    Obj** end;
    void Push(Obj* o);
};

struct Mgr2 {
    int m_00;
    int sub_004F1D90();
};

struct Obj {
    char pad_00[0x20];
    unsigned short m_20;
    char pad_22[2];
    char m_24;
    void sub_004444D0(int a);
    char* sub_00444310(char* buf, int n);
    void sub_0056DAD0(int arg);
};

inline void Pool::Push(Obj* o) {
    Obj** old = cur;
    if (old < end) {
        cur = old + 1;
        if (old) *old = o;
    }
}

extern "C" Mgr2* DAT_00822c18;
extern "C" Pool* DAT_0082591c;
extern "C" int DAT_007cf2a8;
extern "C" int DAT_007cf2ac;
extern "C" char DAT_007361c0;
extern "C" char DAT_00747740;
extern "C" char DAT_007fcdc8;
extern "C" int (*DAT_0072f200)(char*, const char*, int);
extern "C" int sub_0047E700(int);
extern "C" int sub_0047F040(int, const char*, int);
extern "C" int sub_004B4400();
extern "C" unsigned short sub_0047FCE0(int, int, int);
extern "C" void sub_0047F3C0(unsigned short, void*, int);
extern "C" void sub_0047FD90(unsigned short, char*);
extern "C" void sub_004801D0(unsigned short);
extern "C" void sub_0056DA30();

void Obj::sub_0056DAD0(int arg) {
    this->sub_004444D0(arg);
    int v = DAT_00822c18->sub_004F1D90();
    if (sub_0047E700(v) == 0) {
        sub_0047F040(v, &DAT_007361c0, 0x80);
    }
    int r = sub_004B4400();
    unsigned short w = sub_0047FCE0(DAT_007cf2a8, DAT_007cf2ac, r);
    sub_0047F3C0(w, (void*)sub_0056DA30, 0);
    this->m_20 = w;
    DAT_0082591c->Push(this);
    int (*fmt)(char*, const char*, int) = DAT_0072f200;
    int i = 0;
    char* buf = &DAT_007fcdc8;
    fmt(buf, &DAT_00747740, i);
    char* p = this->sub_00444310(buf, i);
    while (p && *p) {
        sub_0047FD90(w, p);
        i++;
        fmt(buf, &DAT_00747740, i);
        p = this->sub_00444310(buf, 0);
    }
    this->m_24 = 0;
    sub_004801D0(w);
}

// ============================================================================
// [VERIFIED] AnimationLoaderObject::vfunc_14 (0x0056DCA0, 156 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Removes this object from a sorted shared list, notifies a service, and releases an eligible resource while clearing its flag.
// ============================================================================
// bin: pc
// va: 0x0056DCA0
// what: Removes this object from a sorted shared list, notifies a service, and releases an eligible resource while clearing its flag.
// tool: gpt-6.1-sol
// how: read

struct Self;
struct Range{Self** volatile begin;Self** volatile end;};
struct Service{void sub_0040A580();int sub_004F1D90();};
struct Obj{bool sub_006E98D0();};
extern "C" Range*DAT_0082591C;
extern "C" Service*DAT_00822C18;
extern "C" int __cdecl sub_0046A550(const void*,const void*);
extern "C" void*(__cdecl *DAT_0072F1D8)(const void*,const void*,unsigned,unsigned,int(__cdecl*)(const void*,const void*));
extern "C" Service* __stdcall sub_0040A540(int);
extern "C" Obj*sub_0047E700(int);
extern "C" void sub_0047FB70(int);
struct Self{char pad[0x24];bool flag;void sub_0056DCA0();};
void Self::sub_0056DCA0(){
 Self*self=this;
 Self**last=DAT_0082591C->end;
 Self**first=DAT_0082591C->begin;
 Self**found=(Self**)DAT_0072F1D8(&self,first,last-first,4,sub_0046A550);
 sub_0040A540(5)->sub_0040A580();
 Self***endPtr=(Self***)&DAT_0082591C->end;
 Self**end=*endPtr;
 Self**src=found+1;
 Self**dst=found;
 if(src!=end){int diff=(char*)dst-(char*)src;do{*(Self**)((char*)src+diff)=*src;++src;}while(src!=end);}
 --*endPtr;
 int value=DAT_00822C18->sub_004F1D90();
 Obj*p=sub_0047E700(value);
 if(p&&p->sub_006E98D0()){sub_0047FB70(value);flag=false;}
}

