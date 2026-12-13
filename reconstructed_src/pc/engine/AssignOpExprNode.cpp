// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AssignOpExprNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 3 functions matched (33.33%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AssignOpExprNode::vfunc_05 (0x0048EB60, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Decodes an instruction and returns its kind.
// ============================================================================
// bin: pc
// va: 0x0048EB60
// what: Decodes an instruction and returns its kind.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0048EB60.cpp --va 0x0048EB60 --bin pc --match sub_0048EB60@X
static __declspec(noinline) void sub_0048E950(int code,int* kind,int* value) {
switch(code) {
case 0x2a: *kind=2; *value=0x1f; return;
case 0x2b: *kind=2; *value=0x20; return;
case 0x2d: *kind=2; *value=0x21; return;
case 0x2f: *kind=2; *value=0x22; return;
case 0x25: *kind=1; *value=0x15; return;
case 0x26: *kind=1; *value=0x16; return;
case 0x5e: *kind=1; *value=0x14; return;
case 0x7c: *kind=1; *value=0x17; return;
case 0x123: *kind=1; *value=0x1c; return;
case 0x124: *kind=1; *value=0x1b; return;
}
}
struct X {char pad[32];int code,value,kind; int sub_0048EB60();};
int X::sub_0048EB60() {sub_0048E950(code,&kind,&value); return kind;}

