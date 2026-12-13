// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SlotAssignOpNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 3 functions matched (33.33%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SlotAssignOpNode::vfunc_05 (0x0048F060, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the instruction type after decoding the supplied code.
// ============================================================================
// bin: pc
// va: 0x0048F060
// what: Returns the instruction type after decoding the supplied code.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0048F060.cpp --va 0x0048F060 --bin pc --match sub_0048F060@O
static __declspec(noinline) void sub_0048E950(int code,int* kind,int* val) {
 switch(code) {
 case 0x2b:*kind=2;*val=0x1f;return;
 case 0x2d:*kind=2;*val=0x20;return;
 case 0x2e:*kind=2;*val=0x21;return;
 case 0x2f:*kind=2;*val=0x22;return;
 case 0x25:*kind=1;*val=0x15;return;
 case 0x2a:*kind=1;*val=0x16;return;
 case 0x5e:*kind=1;*val=0x14;return;
 case 0x7c:*kind=1;*val=0x17;return;
 case 0x123:*kind=1;*val=0x1c;return;
 case 0x124:*kind=1;*val=0x1b;return;
 }
}
struct O {char pad[28];int code;int pad2;int val;int kind;int sub_0048F060();};
int O::sub_0048F060() {
 sub_0048E950(code,&kind,&val);
 return kind;
}

