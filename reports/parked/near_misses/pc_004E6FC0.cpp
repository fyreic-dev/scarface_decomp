// bin: pc
// va: 0x004E6FC0
// verify: --match '?sub_004E6FC0@@'
// PARKED at 116/122 bytes (/G7; 34 of 35 instructions in place), research swarm study "register arguments (T2)", 15
// December 2026, re-checked for this archive the same day. The static helper of 0x004E7040: relative velocity and
// distance of two objects (--match 'sub_004E6FC0@@').
// Left: one load's place: the game stores `*out` (`fstp [eax]`) before it loads `out2` (`mov ecx,[esp+0x14]`); every
// build hoists the load above the store.
// Exact difference (jumps whose targets only shift left out):
//   +0x57 game: (nothing)
//         ours: mov ecx,[esp+0x14]
//   +0x59 game: mov ecx,[esp+0x14]
//         ours: (nothing)
// Tried, do not repeat: the magnitude through a named float or double, `float&` outputs (caller changed to match), an
// inline Dot, vector operators, separate float locals for t, the dot in a named local, `#pragma optimize`, /G6 and
// /G7, 500 permuter tries.
// what: Works out two objects' relative velocity and the offset from the first to the second: the offset's length into *out and the dot product of the two into *out2.
// tool: gpt-6.1-sol (the matched 0x004E7040 text, whose static helper this is), reworked by Claude Opus 5.5 (research swarm, T2)

struct Vec {float x,y,z;float sub_006605D0();};
struct Record { char pad[8];float speed; };
struct Obj { char pad[100];Vec p;char gap[0x90];unsigned char flags;char gap2[0xb7];Vec v;Record* sub_004D0920(); };
static __declspec(noinline) void sub_004E6FC0(Obj*self,Obj*other,Vec*dest,float*out,float*out2) {
 Vec t;
 t.x=self->v.x-other->v.x;
 t.y=self->v.y-other->v.y;
 t.z=self->v.z-other->v.z;
 dest->x=other->p.x-self->p.x;
 dest->y=other->p.y-self->p.y;
 dest->z=other->p.z-self->p.z;
 float m=dest->sub_006605D0();
 *out=m;
 *out2=t.x*dest->x+t.z*dest->z+t.y*dest->y;
}

struct Config { int pad;float factor;char gap[8];float limit; };
union Arg { Obj* p;float distance; };
struct State {
 Config* cfg;Obj* body;Obj* current;Obj* next;float best;
 void sub_004E7040(Obj*);
};
void State::sub_004E7040(Obj* candidate) {
 struct Frame { float dot,speed;Vec v; } f;
 if(!cfg) return;
 if(!body) return;
 if(body==candidate) return;
 if(body->flags&2) return;
 Record* r=body->sub_004D0920();
 if(!r) return;
 f.speed=r->speed;
 float distance=0;
 f.dot=0;
 sub_004E6FC0(body,candidate,&f.v,&distance,&f.dot);
 bool good=distance<=cfg->limit && f.speed*cfg->factor<=f.dot;
 bool nearer=!next || distance<best;
 if((!next && current==candidate) || (good && nearer)) {
 next=candidate;best=distance;
 }
}
