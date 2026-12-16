// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/DefaultChannelHandler.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DefaultChannelHandler::vfunc_04 (0x00670080, 69 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::DefaultChannelHandler::vfunc_04 (Proto 0x00244250), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00670080
// what: Returns true when the given chunk id is one of the animation channel types this handler reads.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" bool __stdcall sub_00670080(int value)
{
    bool result;
    switch ((unsigned int)(value + -1184000)) {
      case 10:
      case 11:
      case 12:
      case 13:
      case 15:
      case 16:
        result = false;
        return result;
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 14:
      case 17:
      case 18:
      case 19:
      case 20:
        return (bool)true;
      default:
        result = false;
        return result;
    }
}

// ============================================================================
// [VERIFIED] pure3d::DefaultChannelHandler::vfunc_06 (0x006700D0, 328 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Computes an eight-byte-aligned header size and four-byte-aligned data size from the type and width.
// ============================================================================
// bin: pc
// va: 0x006700D0
// what: Computes an eight-byte-aligned header size and four-byte-aligned data size from the type and width.
// tool: gemini-4 (high effort)
// how: read

extern "C" void __stdcall sub_006700D0(int* out,int* size,int type,unsigned short width){
 *out=0;
 int d=0,e=0;
 switch(type){
 case 0x121101:
  e=width;d=e+e;e<<=1;*out=28;goto twice;
 case 0x121102:
  e=width;*out=44;d=e+e;goto twice;
 case 0x121103:
  e=width;d=e+e;*out=44;e<<=1;goto twice;
 case 0x121104:
  e=width;d=e+e;e=e*3;*out=28;goto twice;
 case 0x121105:
  e=width;d=e+e;*out=28;e<<=4;goto done;
 case 0x121112:
  e=width;d=e+e;*out=28;e=e*3;goto once;
 case 0x121114:
  e=width;d=e+e;e=e*3;*out=28;goto done;
 case 0x121108:
  e=width;d=e+e;e=((e-1)>>5)*4+4;*out=28;goto done;
 case 0x121111:
  e=width;d=e+e;e<<=1;*out=28;goto twice;
 case 0x121100: e=width;d=e+e;*out=28;goto twice;
 case 0x121106: e=width;d=e+e;*out=28;goto twice;
 case 0x121107: e=width;d=e+e;*out=28;goto twice;
 case 0x121109: e=width;d=e+e;*out=28;goto twice;
 case 0x12110e: e=width;d=e+e;*out=28;goto twice;
 case 0x121113:
  e=width;d=e+e;*out=28;
 twice:e+=e;
 once:e+=e;
 }
done:
 int s=*out;
 e+=3;e&=-4;s+=7;s&=-8;d+=3;
 *out=s;d&=-4;*size=e+d;
}

// ============================================================================
// [VERIFIED] pure3d::DefaultChannelHandler::vfunc_05 (0x00673410, 345 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Dispatches to a handler based on the input object type code and returns its result, or zero for an unrecognized code.
// ============================================================================
// bin: pc
// va: 0x00673410
// what: Dispatches to a handler based on the input object type code and returns its result, or zero for an unrecognized code.
// tool: gpt-6.2-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00673410.cpp --va 0x00673410 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_00673410

// unit: same source as xb 0x00273420 (sub_00273420): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_00673410 (0x00273420, 347 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_006EB350();
};

class Class_00673410
{
public:
    int sub_00673410(int a1, int a2, int a3);
    int sub_00671200(int, int, int);
    int sub_00671330(int, int, int);
    int sub_00671460(int, int, int);
    int sub_00671590(int, int, int);
    int sub_00671A00(int, int, int);
    int sub_00671B30(int, int, int);
    int sub_00671C60(int, int, int);
    int sub_006729A0(int, int, int);
    int sub_00673260(int, int, int);
};

int Class_00673410::sub_00673410(int a1,int a2,int a3)
{
    int result=0;
    switch(((Object*)a1)->sub_006EB350()) {
    case 0x12110e: result=sub_00671200(a1,a2,a3); break;
    case 0x121100: result=sub_00671330(a1,a2,a3); break;
    case 0x121101: result=sub_00671460(a1,a2,a3); break;
    case 0x121102:
    case 0x121103:
    case 0x121104: result=sub_00671590(a1,a2,a3); break;
    case 0x121105:
    case 0x121111:
    case 0x121112:
    case 0x121113:
    case 0x121114: result=sub_006729A0(a1,a2,a3); break;
    case 0x121106: result=sub_00671A00(a1,a2,a3); break;
    case 0x121107: result=sub_00673260(a1,a2,a3); break;
    case 0x121108: result=sub_00671B30(a1,a2,a3); break;
    case 0x121109: result=sub_00671C60(a1,a2,a3); break;
    }
    return result;
}

