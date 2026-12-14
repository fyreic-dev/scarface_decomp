// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/IntNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] IntNode::vfunc_04 (0x0048E470, 162 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Appends a type-dependent three-word instruction using stored fields and returns the updated buffer index.
// ============================================================================
// bin: pc
// va: 0x0048E470
// what: Appends a type-dependent three-word instruction using stored fields and returns the updated buffer index.
// tool: gpt-6.1-sol
// how: read

struct Self{char pad[0x10];unsigned short m10,m12,m14;unsigned sub_0048E470(unsigned short*,unsigned short,int);};
unsigned Self::sub_0048E470(unsigned short*buf,unsigned short i,int kind){
 switch(kind){
 case 1:buf[i++]=0x45;buf[i++]=m12;buf[i++]=m10;break;
 case 2:buf[i++]=0x46;goto tail;
 case 3:buf[i++]=0x48;
 tail:buf[i++]=0;buf[i++]=m14;break;
 }
 return i;
}

// ============================================================================
// [VERIFIED] IntNode::vfunc_03 (0x0048FA30, 116 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Dispatches on a mode argument: mode 3 fills a buffer and stores a computed result, mode 2 stores a lookup, zero returns zero.
// ============================================================================
// bin: pc
// va: 0x0048FA30
// what: Dispatches on a mode argument: mode 3 fills a buffer and stores a computed result, mode 2 stores a lookup, zero returns zero.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_0048FA30.cpp --va 0x0048FA30 --bin pc --match 'sub_0048FA30'
// unit: byte twin of xb 0x0006E580 (sub_0006E580): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Object {
    int sub_0048D180(float);
    int sub_0048F890(int, int, int);
};

struct Unk_0048FA30 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
};

extern "C" char DAT_007331C8[];
extern "C" int DAT_00815060;
extern "C" int DAT_00815170;
extern "C" void __cdecl sub_0048A320(int, int, int, int);

class Class_0048FA30 {
  public:
    int sub_0048FA30(int arg0);
    char m_pad00[0x10]; /* off 0x0 */
    int m_Field10;      /* off 0x10 */
    int m_Field14;      /* off 0x14 */
};

int Class_0048FA30::sub_0048FA30(int arg0) {
    if (!arg0) {
        return 0;
    }
    if (arg0 == 3) {
        Unk_0048FA30 *ptr = (Unk_0048FA30 *)DAT_00815170;
        int *field08 = &ptr->unk08;
        Object *obj = (Object *)DAT_00815170;
        sub_0048A320((int)field08, 256, (int)DAT_007331C8, m_Field10);
        m_Field14 = obj->sub_0048F890((int)field08, 1, 0);
        return 3;
    }
    if (arg0 == 2) {
        m_Field14 = ((Object *)DAT_00815060)->sub_0048D180((float)m_Field10);
    }
    return 3;
}

