// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_Shoot.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_Shoot::vfunc_01 (0x00543100, 50 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Records a field from the argument object when a flag is set and asks it to switch to state 4 if the value is below 4.
// ============================================================================
// bin: pc
// va: 0x00543100
// what: Records a field from the argument object when a flag is set and asks it to switch to state 4 if the value is below 4.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00543100.cpp --va 0x00543100 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_Shoot@AICommandMods@@|vfunc_01@Mod_Shoot@AICommandMods@' --size 50

class Unk_00543100 {
  public:
    void sub_00577040(int, int);
    char pad_00[0xAC]; /* off 0x0 */
    int unkAC;         /* off 0xAC */
};

class Class_00543100 {
  public:
    void sub_00543100(int arg0, int arg1);
    char m_pad00[0x8]; // +0x00
    int m_Field08;     // +0x08
    bool m_Field0C;    // +0x0C
};

void Class_00543100::sub_00543100(int arg0, int arg1) {
    if (m_Field0C) {
        Unk_00543100 *ptr = (Unk_00543100 *)arg1;
        int value = ptr->unkAC;
        m_Field08 = value;
        if (value < 4) {
            ptr->sub_00577040(4, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_Shoot::vfunc_03 (0x00543140, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards a stored value to an external routine when the argument's state is 4, otherwise returns this object.
// ============================================================================
// bin: pc
// va: 0x00543140
// what: Forwards a stored value to an external routine when the argument's state is 4, otherwise returns this object.
// tool: claude-haiku
extern "C" int __stdcall sub_00577040(int, int);

class Class_00543140
{
public:
    int sub_00543140(int a1, int a2);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    unsigned char m_Field0C; // +0x0C
};

int Class_00543140::sub_00543140(int a1, int a2)
{
    if (m_Field0C) {
        if (*(int*)(a2 + 0xac) == 4) {
            a1 = m_Field08;
            a2 = 0;
            return sub_00577040(a1, a2);
        }
    }
    return (int)this;
}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_Shoot::vfunc_02 (0x00544170, 1036 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Maintains an actor's selected target using its current state, view region, nearby candidates, and special fallback targets.
// ============================================================================
// bin: pc
// va: 0x00544170
// what: Maintains an actor's selected target using its current state, view region, nearby candidates, and special fallback targets.
// tool: gpt-6-astra
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00544170.cpp --va 0x00544170 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

namespace math { struct Vector {float x,y,z; Vector sub_004012A0(const Vector&) const;float sub_00401880() const;}; }
struct Actor;struct Control;
struct Actor {char pad[0x64];math::Vector pos;char p70[0x3c];int kind;int mode;
 Control* sub_00574010();bool sub_005729B0();Actor* sub_00575CE0();bool sub_0060E2F0(const math::Vector&);
 bool sub_00610E00();Actor* sub_005724F0();
};
struct Control {
 Actor* sub_004FB7D0();int sub_004FAC30();int sub_004FACB0(int);int sub_004FAE30(int);void sub_004FAEC0(int);
 bool sub_004FE480();Actor* sub_004FE4A0();int sub_004FA2A0();int sub_004FECD0(Actor*);
 bool sub_004FF030(Actor*);void sub_004FB760(Actor*);void sub_004FF480(Actor*);void sub_004FF6C0(Actor*,int,int);
};
struct List {char p[0x30];Actor** data;int unknown;short count;};
struct Root {char p[0x40];List* list;};
extern "C" {extern Root* DAT_00822AF8;extern char DAT_007B8CBC[],DAT_007B8C70[],DAT_007B8DD4[];extern const float DAT_00732B88;
 extern unsigned DAT_00824D28;extern float DAT_00824D24;
 void* sub_00443A30(int,int);Actor* sub_007027CC(void*,int,void*,void*,int);Actor* sub_006112E0();bool sub_005143A0(Actor*);
}
struct Self {char p[12];bool enabled,seek;bool sub_00544170(int,Actor*);};
bool Self::sub_00544170(int unused,Actor* actor){
 Control* c=actor->sub_00574010();
 if(enabled){
 Actor* old=c->sub_004FB7D0();int slot=c->sub_004FAC30();int type=c->sub_004FACB0(slot);Actor* other=0;
 if(type==4||type==5){int handle=c->sub_004FAE30(slot);void* object=sub_00443A30(handle,0);other=sub_007027CC(object,0,DAT_007B8C70,DAT_007B8CBC,0);c->sub_004FAEC0(slot);}
 if(actor->sub_005729B0()){
 Actor* area=actor->sub_00575CE0();math::Vector* origin=&actor->sub_00575CE0()->pos;
 Actor* target=c->sub_004FB7D0();
 if(!target || !target->kind || !area->sub_0060E2F0(target->pos) || (c->sub_004FE480() && c->sub_004FE4A0()==target && c->sub_004FA2A0()>5000 && c->sub_004FECD0(target)<-5000)){
 List* list=DAT_00822AF8->list;Actor* found=0;int count=list->count;
 for(int i=0;i<count;++i){
 Actor* a=list->data[(short)i];
 if(a!=actor && a!=target && a->kind!=0 && c->sub_004FF030(a)){
 const math::Vector& position=a->pos;
 if(area->sub_0060E2F0(position)){
 if(origin->sub_004012A0(position).sub_00401880()<DAT_00732B88)found=a;
 break;
 }
 }
 }
 c->sub_004FB760(found);
 }
 c->sub_004FF480(c->sub_004FB7D0());
 }else{
 if(!old){
 if(other && other->kind>0){c->sub_004FB760(other);c->sub_004FF480(other);}
 }else if(other && other!=old){
 if(!old->kind || (c->sub_004FECD0(old)<-4000 && c->sub_004FECD0(other)>=0))old=other;
 c->sub_004FB760(old);c->sub_004FF480(old);
 }else{
 if(old->kind>0)c->sub_004FF480(old);else{c->sub_004FB760(0);c->sub_004FF480(0);}
 }
 if(seek && !c->sub_004FB7D0()){
 float nearest=3.402823466e+38F;Actor* found=0;List* list=DAT_00822AF8->list;int count=list->count;
 for(int i=0;i<count;++i){
 Actor* a=list->data[(short)i];
 if(a!=actor && (a->kind==4||a->kind==5) && c->sub_004FF030(a)){
 float x=a->pos.x-actor->pos.x,y=a->pos.y-actor->pos.y,z=a->pos.z-actor->pos.z;
 float d=z*z+y*y+x*x;
 if(!(DAT_00824D28&1)){DAT_00824D28|=1;DAT_00824D24=2500.0f;}
 if(d<DAT_00824D24 && d<nearest){nearest=d;found=a;}
 }
 }
 if(found){c->sub_004FB760(found);c->sub_004FF480(found);}
 }
 }
 if(!c->sub_004FB7D0() && actor->mode==1){
 Actor* special=sub_006112E0();
 if(special->sub_00610E00()){
 Actor* entity=special->sub_005724F0();
 if(entity){
 if(sub_007027CC(entity,0,DAT_007B8DD4,DAT_007B8CBC,0)){
 if(entity->kind>0){c->sub_004FB760(entity);c->sub_004FF480(entity);}
 }else if(!sub_005143A0(entity))c->sub_004FF6C0(entity,0,1);
 }
 }
 }
 }else{c->sub_004FB760(0);c->sub_004FF480(0);}
 return true;
}

