// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionStream.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionStream::vfunc_02 (0x006F9C70, 62 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9C70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F9C70.cpp --va 0x006F9C70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@SeqActionStream@audio@@|vfunc_02@SeqActionStream@audio@' --size 62

// unit: same source as xb 0x002DC050 (audio::SeqActionStream::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// audio::SeqActionStream::vfunc_02 (0x002DC050, 65 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

struct Unk_006F9C70 {
    char pad_00[0x38]; /* off 0x0 */
    int unk38;         /* off 0x38 */
};

namespace audio {

class SeqActionStream {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02(int a1, bool a2);
    char m_pad04[0x10];
    int m_Field14; // +0x14
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
    char m_pad20[0x8];
    int m_Field28; // +0x28
};

int SeqActionStream::vfunc_02(int arg0, bool arg1) {
    int result;
    Unk_006F9C70 *src;

    sub_006F57A0(1, arg0);
    if (arg1) {
        m_Field1C = 0;
        m_Field14 = -1;
        m_Field18 = -1;
        m_Field28 = -0x39E3C000;
        return -1;
    }
    src = (Unk_006F9C70 *)arg0;
    result = src->unk38;
    m_Field28 = src->unk38;
    return result;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqActionStream::vfunc_03 (0x006F9CB0, 52 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionStream::vfunc_03 (Proto 0x002A85D0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006F9CB0
// what: If the action's sound stream is in state 2, calls a routine on it, then sets the stream action's state to 4.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_006F16C0(...);
extern "C" void __cdecl sub_006F23B0(...);
struct C_006f57a0 { int sub_006F57A0(unsigned int, unsigned int); };

extern "C" void __fastcall sub_006F9CB0(char* value, int unused, int obj)
{
    int value3;
    int value2 = *(int*)((char*)obj + 0xc);
    if ((int)sub_006F16C0((unsigned int)value2) == 2) {
        value3 = *(int*)((char*)obj + 0xc);
        sub_006F23B0((unsigned int)value3);
    }
    ((C_006f57a0*)(int)value)->sub_006F57A0((unsigned int)4, (unsigned int)obj);
    return;
}

// ============================================================================
// [VERIFIED] audio::SeqActionStream::vfunc_00 (0x006F9E60, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionStream::vfunc_00 (0x006F9E60, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F7BB8[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionStream
{
public:
    virtual SeqActionStream* vfunc_00(int a1);
};

SeqActionStream* SeqActionStream::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7BB8, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionStream::vfunc_01 (0x006FA370, 133 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FA370
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FA370.cpp --va 0x006FA370 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqActionStream@audio@@|vfunc_01@SeqActionStream@audio@' --size 133

// Same machine code as audio::SeqActionStream::vfunc_01 (0x002DC7C0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Updates an audio sequencer stream action: when its stream is ready, refreshes its level and settings and starts it, then finishes the action.
// origin-how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_006F16C0(...);
extern "C" void __cdecl sub_006F16F0(unsigned int, float);
extern "C" void __cdecl sub_006F2380(...);
struct C_006f57a0 {
    int sub_006F57A0(unsigned int, unsigned int);
};
struct C_006f9d20 {
    void sub_006F9D20(unsigned int);
};
struct C_006f9e90 {
    void sub_006F9E90(unsigned int);
};

struct Unk_006FA370 {
    float unk00;      /* off 0x0 */
    int unk04;        /* off 0x4 */
    char pad_08[0x4]; /* off 0x8 */
    int unk0C;        /* off 0xC */
    char pad_10[0x4]; /* off 0x10 */
    int unk14;        /* off 0x14 */
};

struct Unk_006FA370_2 {
    char pad_00[0x1C]; /* off 0x0 */
    float unk1C;       /* off 0x1C */
    int unk20;         /* off 0x20 */
};

struct Unk_006FA370_3 {
    float unk00; /* off 0x0 */
};

struct Unk_006FA370_4 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
};

struct Unk_006FA370_5 {
    char pad_00[0x34]; /* off 0x0 */
    int unk34;         /* off 0x34 */
};

struct Unk_006FA370_6 {
    char pad_00[0x68]; /* off 0x0 */
    float unk68;       /* off 0x68 */
};

extern "C" void __fastcall sub_006FA370(char *self, int edx_unused, int arg0) {
    Unk_006FA370 *obj = (Unk_006FA370 *)arg0;
    int ptr14;
    int ptr24;
    int ptr34;
    int ptr04;
    int ptr20;
    int value;
    int result;

    value = obj->unk0C;
    if (value != 0) {
        result = sub_006F16C0((unsigned int)value);
        if (result == 4 || result == 3) {
            ptr14 = obj->unk14;
            ptr24 = ((Unk_006FA370_4 *)ptr14)->unk24;
            ptr34 = ((Unk_006FA370_5 *)ptr24)->unk34;
            ptr04 = obj->unk04;
            ptr20 = ((Unk_006FA370_2 *)ptr04)->unk20;

            float fval = ((Unk_006FA370_6 *)ptr34)->unk68 * obj->unk00;
            fval = fval * ((Unk_006FA370_3 *)ptr20)->unk00;
            sub_006F16F0((unsigned int)obj->unk0C, fval * ((Unk_006FA370_2 *)ptr04)->unk1C);
            ((C_006f9e90 *)self)->sub_006F9E90((unsigned int)arg0);
            ((C_006f9d20 *)self)->sub_006F9D20((unsigned int)arg0);
            sub_006F2380((unsigned int)obj->unk0C);
        }
        ((C_006f57a0 *)self)->sub_006F57A0((unsigned int)3, (unsigned int)arg0);
        return;
    }
    ((C_006f57a0 *)self)->sub_006F57A0((unsigned int)0, (unsigned int)arg0);
    return;
}

// ============================================================================
// [VERIFIED] audio::SeqActionStream::vfunc_05 (0x006FA400, 580 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances stream states, updates elapsed progress and an interpolated value, applies linked updates, and releases completed actions.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006FA400.cpp --va 0x006FA400 --bin pc --match sub_006FA400@Obj
// bin: pc
// what: Advances stream states, updates elapsed progress and an interpolated value, applies linked updates, and releases completed actions.
// va: 0x006FA400
// tool: gpt-6.2-sol
// how: read

struct Format{unsigned bits;void sub_006F1340();};
extern "C" void sub_006EBD20(Format*,Format*);
extern "C" int sub_006F1490(Format*,int),sub_006F1440(Format*,int);
extern "C" int sub_006F16C0(void*),sub_006F1740(void*);
extern "C" void sub_006F2310(void*);
extern "C" float sub_00700C30(unsigned,int*,int,unsigned,unsigned);

struct Action{virtual void a();virtual int State();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void Update();virtual void Release();};
struct Values{char pad[0x34];float* from;float value;int* middle;float* to;};
struct Input{int pad;Values* values;int pad8;void* source;Action* action;void* Source(){return source;}};
struct Config{char pad[0x14];int length;int Length(){return length;}};
struct Obj{int pad;Config* cfg;int pad8;int state;int pad10;int current,previous,total,status;Format format;
 int Total(){return total;}
 void sub_006FA030(Input*);void sub_006F57A0(int,Input*);void sub_006F9CF0(Input*);void sub_006F9E90(Input*);void sub_006F9D20(Input*);void sub_006FA400(Input*);
};
void Obj::sub_006FA400(Input* input){
 switch(state){
 case 1:
  if(status!=5)sub_006FA030(input);
  if(status==5){
   int s=sub_006F16C0(input->Source());
   if(s!=0){if(s>1 && s<=4)sub_006F57A0(2,input);}
   else sub_006F2310(input->Source());
  }
  break;
 /* @region R0087 */
 case 3:
  switch(sub_006F16C0(input->Source())){
  case 0:case 5:sub_006F57A0(5,input);break;
  case 2:{
   int value=sub_006F1740(input->Source());
   total=current-previous+value;
   Format f;f.sub_006F1340();
   sub_006EBD20(&format,&f);
   int length=sub_006F1490(&f,cfg->Length());
   int elapsed=sub_006F1490(&f,*(volatile int*)&total);
   Values* v=*(Values* volatile*)&input->values;
   volatile unsigned end,start;
   unsigned endBits=*(const volatile unsigned*)v->to;
   unsigned startBits=*(const volatile unsigned*)v->from;
   start=startBits;
   end=endBits;
   int* middle=v->middle;
   v->value=sub_00700C30(start,middle,elapsed,(*(volatile unsigned*)&f.bits>>9)&131071,end);
   sub_006F1440(&f,length);
   sub_006F9CF0(input);sub_006F9E90(input);sub_006F9D20(input);
   if(total>cfg->length){total=0;sub_006F57A0(0,input);}
   break;
  }}
  break;
 /* @endregion */
 case 4:{
  int s=sub_006F16C0(input->Source());
  if(s==0||s==4)sub_006F57A0(2,input);
  break;
 }
 case 5:
  if(status!=0 && status!=5 && input->action){
   input->action->Update();
   if(input->action->State()!=1){input->action->Release();input->action=0;status=0;}
  }else if(!input->Source() || sub_006F16C0(input->Source())==0){status=0;sub_006F57A0(0,input);}
  break;
 }
}

