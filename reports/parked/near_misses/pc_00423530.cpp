// bin: pc
// va: 0x00423530
// PARKED at 425/451 bytes (/G7; 134 of 146 instructions in place), research swarm study "register arguments (T2)", 15
// December 2026, re-checked for this archive the same day. Caller of the register-argument callee 0x00421700 (the
// table at 0x800998).
// Left: the count bump `add [eax+0x10],1` and the load of 0x801774 are scheduled after the table reload in the game;
// then the scratch registers of three table reads rotate (EAX/ECX/EDX).
// Exact difference (jumps whose targets only shift left out):
//   +0xD4 game: (nothing)
//         ours: mov ecx,[0]; mov edx,[ecx]; mov eax,[edi+edx]; add dword ptr [eax+0x10],1
//   +0xD9 game: mov ecx,[eax]; mov eax,[edi+ecx]; add dword ptr [eax+0x10],1; mov edx,[0x801774]; ...
//         ours: push eax
//   +0x100 game: mov eax,[ecx]; mov edx,[edi+eax]; mov eax,[edx+0x14]
//          ours: mov edx,[ecx]; mov eax,[edi+edx]; mov eax,[eax+0x14]
//   (1 more place(s) like these)
// Tried, do not repeat: the table global file-local `static` (R10), an `int` counter with a `short` accessor (R11), a
// reference-returning accessor (R12, 140 -> 292), a named local for one call's argument (425); 5 accessor spellings,
// named locals, `++`/`+=`, 2,000 + 1,500 permuter tries.
// what:
// tool: Claude Opus 5.5 (research swarm, T2)

void sub_005E1BB0();
struct Guard { char c; Guard(int n){((void(__cdecl*)(int))sub_005E1BB0)(n);} ~Guard(){((void(__cdecl*)())sub_005E1BB0)();}};
struct Part{void sub_00409CF0(int);};
struct Vec{float x,y,z;};
struct Seg{Vec a,b;};
struct Other;
struct Ent{char pad[0x2c];Other* m_2C;short m_30;short m_32;};
struct Other{char pad[0xf0];Ent* m_F0;};
struct Item{int m_00;int m_04;int m_08;int m_0C;int m_10;Ent* m_14;};
struct Table{Item** items;int m_04;short count; Item*& At(short i){return items[i];}};
static Table* DAT_00800998;
extern "C" int sub_006683B0(const char*);
struct Rec{char pad[0x34];unsigned char m_34;};
struct Obj{virtual void vfunc_00();virtual void vfunc_01();virtual void vfunc_02();virtual void vfunc_03();virtual void vfunc_04();virtual void vfunc_05();virtual void vfunc_06(int);
 int pad;Part part;int m_0C;int m_10; Obj* sub_0041FE00(int);void sub_00420020(int);void sub_00420110(int);void sub_00420180(int);void sub_004200C0(Seg*);void sub_00420480(Ent*);Rec* sub_0041FE50();};
// ScopedHeap, written under the name that carries its destructor's address
struct Class_0043C730{Class_0043C730(int a1){sub_0043C710(a1);} void sub_0043C710(int); ~Class_0043C730(); char m_pad00[4];};
struct Class_00420510{int v[2];Class_00420510(Obj*);};
typedef Class_00420510 Wrapper;
extern "C" int DAT_00801774;
extern "C" int sub_004205D0(int);
extern "C" void* sub_006E97E0(int,int);
extern "C" void* sub_0043CE20(int,int);
inline void* operator new(unsigned n,int heap){return sub_0043CE20(n,heap);}
extern "C" int sub_006DC360(int);
struct Entry { char pad[8]; short m_08; short sub_004C02D0(); void sub_004C04D0(Obj*); };
extern "C" Entry* DAT_008009A0[];
struct Class_004B4250 { Class_004B4250(int a1){((void(__cdecl*)(int))sub_005E1BB0)(a1);} ~Class_004B4250(){((void(__cdecl*)())sub_005E1BB0)();} char m_pad00[4]; };
static __declspec(noinline) void sub_00421700(Obj* p,int a) {
 Class_004B4250 g(9);
 if(p) {
  int id=p->m_10;
  if(id>=0 && id<56) {
   short n=DAT_008009A0[id]->m_08;
   if(n < DAT_008009A0[id]->sub_004C02D0()) {
    Entry* e=DAT_008009A0[id];
    e->sub_004C04D0(p);
    p->sub_00420110(a);
    p->sub_00420180(a);
   }
  }
 }
}

Wrapper* sub_00421790(int a1,int a2,int a3,int a4){
 Guard g(9);
 int id=sub_004205D0(a2);
 if(id>=0 && id<56){
    Obj* mem=(Obj*)sub_006E97E0(36,DAT_00801774);
    if(mem)id=(int)mem->sub_0041FE00(id);else id=0;
    Obj* p=(Obj*)id;
    p->part.sub_00409CF0(a1);
    int saved=sub_006DC360(DAT_00801774);
    p->sub_00420020(a3);
    sub_006DC360(saved);
    sub_00421700(p,a4);
    return new(DAT_00801774)Wrapper(p);
 }
 return 0;
}
Wrapper* sub_00423530(const char* name,bool take,int a3){
 Guard g(9);
 Other* other=0;
 int count=DAT_00800998->count;
 int key=sub_006683B0(name);
 for(int i=0;i<count;i++){
  if(DAT_00800998->At(i)->m_08==key){
    Obj* mem=(Obj*)sub_006E97E0(36,DAT_00801774);
    Obj* p=mem?mem->sub_0041FE00(DAT_00800998->At(i)->m_0C):0;
    p->part.sub_00409CF0(DAT_00800998->At(i)->m_08);
    DAT_00800998->At(i)->m_10++;
    int saved=sub_006DC360(DAT_00801774);
    if(take){
      Ent* e=DAT_00800998->At(i)->m_14;
      other=e->m_2C;
      e->m_32=0;
      e->m_2C=0;
    }
    Ent* ent=DAT_00800998->At(i)->m_14;
    p->sub_00420480(ent);
    if(other){
      Rec* r=p->sub_0041FE50(); r->m_34|=1;
      Ent* e=DAT_00800998->At(i)->m_14;
      other->m_F0=e;
      e->m_32=1;
      e->m_2C=other;
    }
    sub_006DC360(saved);
    sub_00421700(p,a3);
    return new(DAT_00801774)Wrapper(p);
  }
 }
 return 0;
}
