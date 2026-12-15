// bin: pc
// va: 0x004E6850
// PARKED at 246/403 bytes (/G7; 122 of 135 instructions in place; 395 bytes built), research swarm study "register
// arguments (T2)", 15 December 2026, re-checked for this archive the same day. Class_004E6850: drives two parts
// through 0x004E6690 (three register arguments, EDI/ESI/BL).
// Left: the two calls' argument set-up: the game reloads the vehicle from its stack slot (`mov eax,[esp+0x58]; push
// eax`) and pushes in another order; the text argument at +0x14A is the string 0x7F1BF0 in the game; the frame is
// right (0x44).
// Exact difference (jumps whose targets only shift left out):
//   +0xF2 game: mov eax,[ebp+4]; mov ecx,[eax]; mov edx,[ebp]; mov eax,[esp+0x58]
//         ours: mov ecx,[ebp+4]; mov edx,[ecx]; mov eax,[ebp]
//   +0x102 game: push ecx
//          ours: (nothing)
//   +0x104 game: (nothing)
//          ours: push eax; push esi
//   (6 more place(s) like these; 6 jump(s) whose targets only shift)
// Tried, do not repeat: `speed` in its own block so `on` shares its slot (frame 0x44); an inline Fabs through
// `*(int*)&x` (gets `and byte ptr [x+3],7Fh` under /G7 only).
// Next: `cmp [ebp+4],0` against `mov eax; test eax`, and the vehicle passed from its stack slot.
// what:
// tool: Claude Opus 5.5 (research swarm, T2)

#include <math.h>
namespace math {struct Matrix{float m[16];};}
struct Obj {void sub_004DD0E0(float);void sub_004DE9B0(math::Matrix*);bool sub_004DD0A0();void sub_004DD040(bool);void sub_004DD0B0();void sub_004DD0C0(math::Matrix*);void sub_004DD130(int);bool sub_004DD170();int pad[2];};
extern "C" char DAT_007F1BF0[];
struct Param{char pad[16];float limit;char pad2[8];int v;};
struct S{char pad[0x1ac];float speed;char pad2[0x20];int m_1D0;void sub_004D0D00(int,const char*,math::Matrix*);bool sub_004D0800();};
inline float Fabs(float x){*(int*)&x&=0x7fffffff;return x;}
struct Calc{float sub_004E4040(float,int,float);};
static __declspec(noinline) void sub_004E6690(Obj*a,Obj*b,bool flag,S*s,Param*p,int n){
 float f=0;if(!flag)f=1;a->sub_004DD0E0(f);
 math::Matrix m;s->sub_004D0D00(n,DAT_007F1BF0,&m);a->sub_004DE9B0(&m);
 if(flag!=b->sub_004DD0A0()){
  if(flag){b->sub_004DD040(1);b->sub_004DD0B0();b->sub_004DD0C0(&m);b->sub_004DD0E0(1);b->sub_004DD130(p->v);}
  else{b->sub_004DD0E0(0);if(!b->sub_004DD170())b->sub_004DD040(0);}
 }
 if(!flag&&!a->sub_004DD170()){a->sub_004DD0B0();a->sub_004DD0C0(&m);}
 if(b->sub_004DD0A0())b->sub_004DE9B0(&m);
}
struct Class_004E6850 {
 Param* m_00; int* m_04; Obj m_08[2]; Obj m_18[2]; bool m_28;
 void sub_004E6850(S* v, Calc* c);
};
void Class_004E6850::sub_004E6850(S* v, Calc* c) {
 if(!m_00 || !m_04) return;
 bool moving;
 bool fast;
 {
  float speed=v->speed;
  moving=v->sub_004D0800();
  if(speed>0.0f && moving) fast=Fabs(c->sub_004E4040(speed,v->m_1D0,-1.0f))>m_00->limit;
  else fast=false;
 }
 bool on=m_28 && moving;
 if(m_04[0]>=0){
  if(m_08[0].sub_004DD0A0()!=on){
   m_08[0].sub_004DD040(on);
   if(on){
    math::Matrix mat;
    v->sub_004D0D00(m_04[0],DAT_007F1BF0,&mat);
    m_08[0].sub_004DD0B0();
    m_08[0].sub_004DD0C0(&mat);
   }
  }
  sub_004E6690(&m_08[0],&m_18[0],fast,v,m_00,m_04[0]);
 }
 if(m_04[1]>=0){
  if(m_08[1].sub_004DD0A0()!=on){
   m_08[1].sub_004DD040(on);
   if(on){
    math::Matrix mat;
    v->sub_004D0D00(m_04[1],DAT_007F1BF0,&mat);
    m_08[1].sub_004DD0B0();
    m_08[1].sub_004DD0C0(&mat);
   }
  }
  sub_004E6690(&m_08[1],&m_18[1],fast,v,m_00,m_04[1]);
 }

}
