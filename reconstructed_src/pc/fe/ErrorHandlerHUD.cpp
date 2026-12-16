// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ErrorHandlerHUD.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_00 (0x005C3840, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ErrorHandlerHUD::vfunc_00 (0x005C3840, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008290E4[];

class ErrorHandlerHUD
{
public:
    virtual void* vfunc_00();
};

void* ErrorHandlerHUD::vfunc_00()
{
    return DAT_008290E4;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_35 (0x005C3850, 180 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Registers or removes two event listeners when the base handler leaves work to do.
// ============================================================================
// bin: pc
// va: 0x005C3850
// what: Registers or removes two event listeners when the base handler leaves work to do.
// how: read
// tool: gpt-6.1-sol
struct Listener{int value;};
struct Event{void sub_00430920(int,Listener*,int);void sub_004309D0(int,Listener*);};
extern "C" Event* __cdecl sub_00430570();
struct Base{char pad[0x64];bool sub_005A3AF0(int,int,int);};
struct Obj:Base,Listener{bool sub_005C3850(int,int,int);};
bool Obj::sub_005C3850(int a,int b,int c){
 if(sub_005A3AF0(a,b,0))return true;
 Event* event=sub_00430570();
 if((unsigned char)a){
  event->sub_00430920(225,this,0);
  event->sub_00430920(226,this,0);
 }else{
  event->sub_004309D0(226,this);
  event->sub_004309D0(225,this);
 }
 return false;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_04 (0x005C3910, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ErrorHandlerHUD::vfunc_04 (0x001941E0), which was matched first;
// its addresses and names were swapped for this function's.
// ErrorHandlerHUD::vfunc_04 (0x005C3910, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082A2A8;
extern "C" void __stdcall sub_005A38A0(int);

class ErrorHandlerHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    char m_pad04[0x64];
    int m_Field68; // +0x68
};

void ErrorHandlerHUD::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    m_Field68 = DAT_0082A2A8;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_01 (0x005C3A80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ErrorHandlerHUD::vfunc_01 (0x005C3A80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C3820(void);
extern "C" void __cdecl sub_0043CE70(int);

class ErrorHandlerHUD
{
public:
    virtual void vfunc_00();
    virtual ErrorHandlerHUD* vfunc_01(int a1);
};

ErrorHandlerHUD* ErrorHandlerHUD::vfunc_01(int a1)
{
    sub_005C3820();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_00 (0x005C3B40, 683 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores event values, handles pending dialogs, gates presses on game and UI state, and clears the error screen on release after a blocked press.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C3B40.cpp --va 0x005C3B40 --bin pc --match sub_005C3B40@Target
// bin: pc
// what: Stores event values, handles pending dialogs, gates presses on game and UI state, and clears the error screen on release after a blocked press.
// va: 0x005C3B40
// tool: gpt-6.2-sol
// how: read

struct Manager {int sub_005DAD20(int);};
extern "C" Manager* sub_005D9BA0();
struct Event {int a,b,value;};
struct Window {char p[0x60];unsigned char flags; bool sub_005CC150(int);};
struct UI {char p[0x58];unsigned char flags;Window*sub_005A52B0(int);Window*sub_005A53C0();};
struct State {char p[0x44];int mode,old,p4c,status;};
struct World {char p[0x270];int state;};
struct Lock {char p[0x90];bool locked;};
struct Overlay {char p[0x162];bool a,b;char pad[4];int state;bool sub_005A9840(int);};
struct Settings {int sub_00430580(int,int);};
struct Game {bool sub_004F1CA0();bool sub_004F1C80(int);};
struct Modal {char pad[0x10];int active;bool sub_004F7680();void sub_004F75F0(int);};
struct Other {bool sub_0055F0B0();};
struct Parent {void sub_005C3A00(int,int);};
extern "C" Settings*sub_00430570();
extern "C" bool sub_004F1D60();
extern "C" Game*DAT_00822C18;
extern "C" Overlay*DAT_00827514;
extern "C" State*DAT_0080AC04;
extern "C" UI*DAT_00827508;
extern "C" Modal*DAT_00823508;
extern "C" World*DAT_0080ECF4;
extern "C" Other*DAT_008251A8;
extern "C" Lock*DAT_008234F4;
extern "C" bool DAT_00822C1C;
__forceinline bool Allowed(Game*game,Overlay*overlay,State*state,UI*ui,Settings*settings,Modal*modal,World*world,Other*other,Window* volatile& window){if(state->status!=1)return false;
int mode=state->mode;
if(mode!=0x40&&mode!=0x80)return false;
if(world->state && mode==0x40 && state->old==mode)return false;
if(DAT_008234F4->locked)return false;
if(ui->sub_005A52B0(0x4e)->flags&8)return false;
if(!(ui->sub_005A52B0(0x48)->flags&8)){Window* w=window;if(w&&w->sub_005CC150(2))return false;}
unsigned char flags=ui->flags;
if(flags&0x80)return false;
if((flags&0x40)&&!(ui->sub_005A53C0()->flags&0x10)&&overlay&&!overlay->b&&!overlay->a)return false;
if(overlay&&(overlay->sub_005A9840(0)||overlay->state!=-1))return false;
if(settings->sub_00430580(0x9a,0)==1)return false;
if(!sub_004F1D60()||game->sub_004F1CA0()||DAT_00822C1C)return false;
if(game->sub_004F1C80(2)&&settings->sub_00430580(0x9b,0)==1)return false;
if(modal&&modal->active&&!modal->sub_004F7680())return false;
if(other&&other->sub_0055F0B0()&&!game->sub_004F1C80(1))return false;
return true;}
struct Target {int a;Manager* volatile m;int token;bool c,d;short pad;int value,event;bool blocked;void sub_005C3B40(int,Event*);};
void Target::sub_005C3B40(int type,Event*ev) {
/* @region R0000 */
Manager* manager=sub_005D9BA0(); m=manager; if(!manager)return;
if(type==0xe1){int v=ev->value;if(d){token=m->sub_005DAD20(token);d=false;}value=v;c=true;d=false;event=0xe1;return;}
/* @endregion */
/* @region R0060 */
if(type==0xe2){
bool down=ev->value==1;
Game*game=DAT_00822C18;Overlay*overlay=DAT_00827514;State*state=DAT_0080AC04;UI*ui=DAT_00827508;
Settings*settings=sub_00430570();Window* volatile w=0; Modal*modal=DAT_00823508;World*world=DAT_0080ECF4;Other*other=DAT_008251A8;
if(ui){ui->sub_005A52B0(0x4e);w=ui->sub_005A52B0(0x4b);}
/* @endregion */
if(down && !Allowed(game,overlay,state,ui,settings,modal,world,other,w)){blocked=true;return;}
if(!down){
if(blocked){blocked=false;DAT_00823508->sub_004F75F0(0);}
return;
}
((Parent*)((char*)this-0x64))->sub_005C3A00(0xe2,ev->value);
}
}

// ============================================================================
// [VERIFIED] ErrorHandlerHUD::vfunc_54 (0x005C3DF0, 571 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C3DF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C3DF0.cpp --va 0x005C3DF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_54@ErrorHandlerHUD@@|vfunc_54@ErrorHandlerHUD@' --size 571

// sub_005C3DF0 (PC 0x005C3DF0, 571 bytes)

extern "C" int DAT_0080AC04;
extern "C" int DAT_0080ECF4;
extern "C" int DAT_00822C18;
extern "C" unsigned char DAT_00822C1C;
extern "C" int DAT_008234F4;
extern "C" int DAT_00823508;
extern "C" int DAT_008251A8;
extern "C" int DAT_00827508;
extern "C" int DAT_00827514;
extern "C" int __cdecl sub_00430570(void);
extern "C" int __cdecl sub_004F1D60(void);

struct Unk_005C3DF0_1 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int sub_004F1CA0();
    int sub_004F1C80(int);
};

struct Unk_005C3DF0_2 {
    char pad_00[0x162];   /* off 0x0 */
    unsigned char unk162; /* off 0x162 */
    unsigned char unk163; /* off 0x163 */
    char pad_164[0x4];    /* off 0x164 */
    int unk168;           /* off 0x168 */
    int sub_005A9840(int);
};

struct Unk_005C3DF0_3 {
    char pad_00[0x58];   /* off 0x0 */
    unsigned char unk58; /* off 0x58 */
    int sub_005A52B0(int);
    int sub_005A53C0();
};

struct Unk_005C3DF0_4 {
    char pad_00[0x60];   /* off 0x0 */
    unsigned char unk60; /* off 0x60 */
    int sub_005CC150(int);
};

struct Unk_005C3DF0_5 {
    char pad_00[0x44]; /* off 0x0 */
    int unk44;         /* off 0x44 */
    int unk48;         /* off 0x48 */
    char pad_4C[0x4];  /* off 0x4c */
    int unk50;         /* off 0x50 */
};

struct Unk_005C3DF0_6 {
    char pad_00[0x270]; /* off 0x0 */
    int unk270;         /* off 0x270 */
};

struct Unk_005C3DF0_7 {
    char pad_00[0x90];   /* off 0x0 */
    unsigned char unk90; /* off 0x90 */
};

struct Unk_005C3DF0_8 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
    int sub_004F7680();
    void sub_004F75F0(int);
};

struct Unk_005C3DF0_9 {
    int sub_0055F0B0();
};

struct Unk_005C3DF0_10 {
    int sub_00430580(int, int);
};

struct Unk_005C3DF0_11 {
    int sub_005CC150(int);
};

class Class_005C3DF0 {
  public:
    char pad_00[0x70];   /* off 0x0 */
    unsigned char unk70; /* off 0x70 */
    char pad_71[0xb];    /* off 0x71 */
    bool unk7C;          /* off 0x7c */
    int sub_005C3DF0(int a1);
    int sub_005C3A00(int, int);
    int sub_005C3AA0();
    int sub_005C3930();
};

int Class_005C3DF0::sub_005C3DF0(int a1) {
    int ptr_q, ptr_r, ptr_this, ptr_t3, ptr_t2, ptr_a, result, ptr_p, ptr_b, ptr_m, ptr_s, ptr_t2v, ptr_t3v;

    result = DAT_00822C18;
    ptr_b = DAT_00827514;
    ptr_s = DAT_00827508;
    ptr_m = DAT_0080AC04;
    ptr_this = (int)this;
    ptr_a = result;
    result = sub_00430570();
    ptr_p = DAT_0080ECF4;
    ptr_t2v = DAT_00823508;
    ptr_t3v = DAT_008251A8;
    ptr_q = result;
    ptr_r = 0;
    ptr_t2 = ptr_t2v;
    ptr_t3 = ptr_t3v;
    if (ptr_s) {
        ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(78);
        result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(75);
        ptr_r = result;
    }
    /* the gate checks: break leaves the block and skips to the tail */
    for (;;) {
        result = ptr_this;
        if (!((Class_005C3DF0 *)result)->unk7C)
            break;
        if (((Unk_005C3DF0_5 *)ptr_m)->unk50 != 1)
            break;
        result = ((Unk_005C3DF0_5 *)ptr_m)->unk44;
        if (result != 64) {
            if (result != 128)
                break;
        }
        if (((Unk_005C3DF0_6 *)ptr_p)->unk270) {
            if (result == 64 && ((Unk_005C3DF0_5 *)ptr_m)->unk48 == result)
                break;
        }
        if (((Unk_005C3DF0_7 *)DAT_008234F4)->unk90)
            break;
        if (((Unk_005C3DF0_3 *)ptr_s)->unk58 & 192) {
            result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A53C0();
            if (!(((Unk_005C3DF0_4 *)result)->unk60 & 16) && ptr_b && !((Unk_005C3DF0_2 *)ptr_b)->unk163 &&
                !((Unk_005C3DF0_2 *)ptr_b)->unk162)
                break;
        }
        if (((Unk_005C3DF0_3 *)ptr_s)->unk58 & 128)
            break;
        if (ptr_b) {
            result = ((Unk_005C3DF0_2 *)ptr_b)->sub_005A9840(0);
            if ((unsigned char)result)
                break;
            if (((Unk_005C3DF0_2 *)ptr_b)->unk168 != -1)
                break;
        }
        result = ((Unk_005C3DF0_10 *)ptr_q)->sub_00430580(154, 0);
        if (result)
            break;
        result = sub_004F1D60();
        if (!((unsigned char)result))
            break;
        ptr_m = ptr_a;
        result = ((Unk_005C3DF0_1 *)ptr_m)->sub_004F1CA0();
        if ((unsigned char)result)
            break;
        if (DAT_00822C1C != ((unsigned char)result))
            break;
        if (((Unk_005C3DF0_1 *)ptr_m)->unk08)
            break;
        result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(78);
        ptr_b = 8;
        if (((Unk_005C3DF0_4 *)result)->unk60 & 8)
            break;
        result = ((Unk_005C3DF0_3 *)ptr_s)->sub_005A52B0(72);
        if (!(((Unk_005C3DF0_4 *)result)->unk60 & 8)) {
            if (ptr_r) {
                result = ((Unk_005C3DF0_11 *)ptr_r)->sub_005CC150(2);
                if ((unsigned char)result)
                    break;
            }
        }
        result = ((Unk_005C3DF0_1 *)ptr_m)->sub_004F1C80(2);
        if ((unsigned char)result) {
            result = ((Unk_005C3DF0_10 *)ptr_q)->sub_00430580(155, 0);
            if (result == 1)
                break;
        }
        ptr_s = ptr_t2;
        if (ptr_s) {
            if (((Unk_005C3DF0_8 *)ptr_s)->unk10) {
                result = ((Unk_005C3DF0_8 *)ptr_s)->sub_004F7680();
                if (!((unsigned char)result))
                    break;
            }
        }
        if (ptr_t3) {
            result = ((Unk_005C3DF0_9 *)ptr_t3)->sub_0055F0B0();
            if ((unsigned char)result) {
                result = ((Unk_005C3DF0_1 *)ptr_m)->sub_004F1C80(1);
                if (!((unsigned char)result))
                    break;
            }
        }
        if (ptr_s) {
            ((Unk_005C3DF0_8 *)ptr_s)->sub_004F75F0(1);
        }
        ((Class_005C3DF0 *)ptr_this)->unk7C = false;
        result = ((Class_005C3DF0 *)ptr_this)->sub_005C3A00(226, 1);
        break;
    }
    if (((Class_005C3DF0 *)ptr_this)->unk70) {
        result = ((Class_005C3DF0 *)ptr_this)->sub_005C3AA0();
        if (!((unsigned char)result)) {
            result = ((Class_005C3DF0 *)ptr_this)->sub_005C3930();
        }
    }
    return result;
}

