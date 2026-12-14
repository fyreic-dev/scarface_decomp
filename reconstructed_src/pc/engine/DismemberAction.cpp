// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DismemberAction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DismemberAction::vfunc_08 (0x00418240, 61 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00418240
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00418240.cpp --va 0x00418240 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@DismemberAction@@|vfunc_08@DismemberAction@' --size 61

// unit: byte twin of xb 0x000E4290 (DismemberAction::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// DismemberAction::vfunc_08 (0x000E4290, 61 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual int vfunc_39();
    void sub_005732C0();
};

extern "C" int DAT_00825A78;
extern "C" void __cdecl sub_004630D0(int);

struct Unk_00418240 {
    char pad_00[0x50]; /* off 0x0 */
    int unk50;         /* off 0x50 */
};

class DismemberAction {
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
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

void DismemberAction::vfunc_08() {
    Object *target;
    int value;

    target = (Object *)((Unk_00418240 *)m_Field0C)->unk50;
    if (target) {
        if (DAT_00825A78 && (int)target == DAT_00825A78) {
            value = target->vfunc_39();
            if (value) {
                sub_004630D0(value);
            }
            ((Object *)((Unk_00418240 *)m_Field0C)->unk50)->sub_005732C0();
            return;
        }
    }
}

// ============================================================================
// [VERIFIED] DismemberAction::vfunc_12 (0x004189C0, 538 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Applies a requested vector to a resolved object once and passes selected linked indices to a handler, returning false for node type six.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004189C0.cpp --va 0x004189C0 --bin pc --match sub_004189C0@Task
// bin: pc
// what: Applies a requested vector to a resolved object once and passes selected linked indices to a handler, returning false for node type six.
// va: 0x004189C0
// tool: gpt-6.1-sol
// how: read

extern "C" {extern float DAT_007495E8;void __cdecl sub_00463050(void*,unsigned,int);}
struct Vec {float x,y,z;Vec& operator=(const Vec&r){x=r.x;y=r.y;z=r.z;return *this;}void sub_00660720(const Vec&);void sub_00660640();};
struct Node {int sub_0041F5A0();void sub_0041D070(Vec*);};
struct Sink {void sub_006C81F0(const Vec&);};
struct Component {char pad[0x150];unsigned char flags;Sink* sub_004ACDE0();};
struct Links {char p[0x24];unsigned short* next;};
struct Owner {char pad[8];Links* links;};
struct Graph {char pad[12];unsigned count;unsigned sub_006684A0(unsigned);};
struct Extra {char pad[12];Owner** owner;char pad10[0x12c];Graph* graph;};
struct Actor {char pad[0x60];Vec pos;char pad6c[0x10c];Extra* extra;};
struct Object {
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void* v9c();char pad4[0x50];Vec pos;char pad60[0x68];Component* comp;
void sub_0060A4F0();void sub_0060A450();

};
extern "C" {Object* __cdecl sub_00443A00(unsigned);extern Object* DAT_00825A78;}
struct Task {int a,b;Node* node;Actor* actor;unsigned id,id2;bool done;char pad19[3];unsigned key1,key2;bool sub_004189C0(int);};
bool Task::sub_004189C0(int unused){
struct {unsigned end;Owner* owner;Vec v,params;} scratch;
if(done||!actor)return true;
if(node->sub_0041F5A0()==6)return false;
if(sub_00443A00(id)){
Component* comp=sub_00443A00(id)->comp;
if(comp){
Sink* sink=comp->sub_004ACDE0();
node->sub_0041D070(&scratch.v);scratch.v.sub_00660720(actor->pos);
node->sub_0041D070(&scratch.params);
if(scratch.params.x==DAT_007495E8){
scratch.v=DAT_00825A78->pos;scratch.v.y+=scratch.params.y;scratch.v.sub_00660640();scratch.v.x*=scratch.params.z;scratch.v.y*=scratch.params.z;scratch.v.z*=scratch.params.z;
}
if(sink){sink->sub_006C81F0(scratch.v);sub_00443A00(id)->sub_0060A4F0();sub_00443A00(id)->sub_0060A450();comp->flags&=0xfe;done=true;}
}
}
Extra* extra=actor->extra;
if(extra){
Graph* graph=extra->graph;
scratch.owner=*extra->owner;
if(graph&&scratch.owner){
void* target=sub_00443A00(id2)->v9c();
unsigned begin=graph->sub_006684A0(key1);
scratch.end=graph->sub_006684A0(key2);
if(node->sub_0041F5A0()==5){
for(unsigned i=begin;i<graph->count;i++)sub_00463050(target,i,0);
}else if(begin!=0xffff&&scratch.end!=0xffff&&target){
unsigned end=scratch.end;while(end!=begin){sub_00463050(target,end,0);end=scratch.owner->links->next[end];}
}
}
}
return true;
}

// ============================================================================
// [VERIFIED] DismemberAction::vfunc_03 (0x00418BE0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DismemberAction::vfunc_03 (0x00418BE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004183F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class DismemberAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DismemberAction* vfunc_03(int a1);
};

DismemberAction* DismemberAction::vfunc_03(int a1)
{
    sub_004183F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

