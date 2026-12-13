// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionRepeatUntilFailure.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionRepeatUntilFailure::vfunc_01 (0x0052B920, 77 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles two status codes and records whether the second persists after an update.
// ============================================================================
// bin: pc
// va: 0x0052B920
// what: Handles two status codes and records whether the second persists after an update.
// how: read
// tool: gpt-6.1-sol
struct P {virtual void v0();virtual int status();void sub_00529510();};
struct O{char pad[8];P*p;unsigned char flag:1;unsigned char rest:7;int sub_0052B920();};
int O::sub_0052B920(){
 flag=0;
 int r=p->status();
 if(r==0)p->sub_00529510();
 else if(r==2){p->sub_00529510();flag=(p->status()==r);r=1;}
 return r;
}

// ============================================================================
// [VERIFIED] AIActionRepeatUntilFailure::vfunc_03 (0x0052B970, 41 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the object's state, converting a special state to ready unless a blocking flag is set.
// ============================================================================
// bin: pc
// va: 0x0052B970
// what: Returns the object's state, converting a special state to ready unless a blocking flag is set.
// tool: claude-haiku
class Obj_00529500 {
public:
    int sub_00529520();
    int sub_00529510();
};

class Class_0052B970 {
public:
    char m_pad00[0x8];
    Obj_00529500* m_Field08;
    int m_Field0C;
    int sub_0052B970();
};

int Class_0052B970::sub_0052B970() {
    int r = 1;
    if (!(m_Field0C & 1)) {
        r = m_Field08->sub_00529520();
        if (r == 2) {
            m_Field08->sub_00529510();
            r = 1;
        }
    }
    return r;
}

