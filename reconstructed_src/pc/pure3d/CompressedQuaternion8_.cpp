// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/CompressedQuaternion8_.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::CompressedQuaternionChannel<math::CompressedQuaternion8>::vfunc_03 (0x00671E40, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CompressedQuaternionChannel<math::CompressedQuaternion8>::vfunc_03 (Proto 0x00245FB0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00671E40
// what: Writes the time of the given key of a compressed rotation channel and unpacks its rotation into the output.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00671e70 { int sub_00671E70(unsigned int); };

extern "C" void __fastcall sub_00671E40(char* value, int unused, int value2, int obj, int value3)
{
    int ptr = *(int*)((char*)(int)value + 0x14);
    int value4 = value2;
    value2 = *(short*)((char*)ptr + value4 * 2);
    *(float*)obj = (float)value2;
    ((C_00671e70*)(*(int*)((char*)(int)value + 0x18) + (value4 << 3)))->sub_00671E70((unsigned int)value3);
    return;
}

// ============================================================================
// [VERIFIED] pure3d::CompressedQuaternionChannel<math::CompressedQuaternion8>::vfunc_05 (0x00671F00, 233 B)
// By: xRostro | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds the key interval for a time and adjusts the result according to the sampling mode.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00671F00.cpp --va 0x00671F00 --bin pc --match sub_00671F00@Obj --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
// bin: pc
// va: 0x00671F00
// tool: claude-opus-5-5
// how: twin of sub_006723C0 (0x006723C0) with 8-byte compressed keys and their own decoder
extern "C" const float DAT_0072F994;
struct Quat {float v[4];void sub_00662BA0(const Quat*,const Quat*,float);};
struct Handle {int value[2];void sub_00671E70(Quat*);};
struct Obj {int p0,mode;char p8[8];int count;short*keys;Handle*data;__declspec(noinline) bool sub_0066F060(float,int*,int*);void sub_00671F00(float,Quat*);};
void Obj::sub_00671F00(float time,Quat*out){
 int first,second;
 if(sub_0066F060(time,&first,&second)&&mode){
  double delta=time-keys[first];
  if(delta==DAT_0072F994){data[first].sub_00671E70(out);return;}
  time=(float)(delta/(keys[second]-keys[first]));
  Handle*handles=data;
  Quat a,b;
  handles[first].sub_00671E70(&a);
  handles[second].sub_00671E70(&b);
  out->sub_00662BA0(&a,&b,time);
 }else data[first].sub_00671E70(out);
}
bool Obj::sub_0066F060(float time,int*first,int*second){
 short*d=keys;
 if((float)d[0]>=time){*second=0;*first=0;return false;}
 int n=count;
 if(!((float)d[n-1]>time)){*second=n-1;*first=n-1;return false;}
 unsigned high=n-1,low=0,mid=(high+low)>>1;
 int k=(int)time;
 for(;;){
  if(d[mid]>k)high=mid-1;
  else if(k<d[mid+1]){*first=mid;*second=mid+1;return true;}
  else if(d[mid]<k)low=mid+1;
  else high=mid-1;
  mid=(high+low)>>1;
 }
}

// ============================================================================
// [VERIFIED] pure3d::CompressedQuaternionChannel<math::CompressedQuaternion8>::vfunc_00 (0x006726E0, 43 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// pure3d::CompressedQuaternionChannel<math::CompressedQuaternion8>::vfunc_00 (PC 0x006726E0, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007693A8[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_006705F0(void);

namespace math { class CompressedQuaternion8; }

namespace pure3d { 
template <class T0> class CompressedQuaternionChannel
{
public:
    virtual CompressedQuaternionChannel<math::CompressedQuaternion8>* vfunc_00(int a1);
    void sub_00670CF0();
};
}

template <> pure3d::CompressedQuaternionChannel<math::CompressedQuaternion8>* pure3d::CompressedQuaternionChannel<math::CompressedQuaternion8>::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_007693A8;
    sub_006705F0();
    sub_00670CF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

