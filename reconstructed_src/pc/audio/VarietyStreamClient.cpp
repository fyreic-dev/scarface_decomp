// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/VarietyStreamClient.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VarietyStreamClient::vfunc_00 (0x004B9F10, 244 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Handles a stream event for a variety client by forwarding it to the stream manager with a request code; for the load events a failed request is retried with a s
// ============================================================================
// bin: pc
// va: 0x004B9F10
// what: Handles a stream event for a variety client by forwarding it to the stream manager with a request code; for the load events a failed request is retried with a second code and the object reset when that succeeds.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_004B9F10.cpp --va 0x004B9F10 --bin pc --match 'vfunc_00@VarietyStreamClient@'

class VarietyStreamClient;

struct Object_004B9F10
{
    void sub_004B6980(int);
};

struct Manager_004B9F10
{
    bool sub_004B9E80(VarietyStreamClient*, Object_004B9F10*, int);
};

extern "C" Manager_004B9F10* DAT_0081D640;

class VarietyStreamClient
{
public:
    virtual bool vfunc_00(int event, Object_004B9F10* data);
    virtual void vfunc_01(int, int);
};

bool VarietyStreamClient::vfunc_00(int event, Object_004B9F10* data)
{
    Object_004B9F10* object = 0;
    if (data) {
        object = data;
    }
    bool result;
    switch (event) {
    case 0:
        result = DAT_0081D640->sub_004B9E80(this, object, 0);
        if (!result && DAT_0081D640->sub_004B9E80(this, object, 0)) {
            object->sub_004B6980(0);
        }
        return result;
    case 1:
        result = DAT_0081D640->sub_004B9E80(this, object, 1);
        if (!result && DAT_0081D640->sub_004B9E80(this, object, 5)) {
            object->sub_004B6980(0);
        }
        return result;
    case 7:
        result = DAT_0081D640->sub_004B9E80(this, object, 2);
        if (!result && DAT_0081D640->sub_004B9E80(this, object, 5)) {
            object->sub_004B6980(0);
        }
        return result;
    case 9:
        return DAT_0081D640->sub_004B9E80(this, object, 4);
    case 10:
        return DAT_0081D640->sub_004B9E80(this, object, 6);
    case 11:
        return DAT_0081D640->sub_004B9E80(this, object, 7);
    }
    return true;
}

// ============================================================================
// [VERIFIED] VarietyStreamClient::vfunc_01 (0x004BA300, 193 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004BA300
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004BA300.cpp --va 0x004BA300 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@VarietyStreamClient@@|vfunc_01@VarietyStreamClient@' --size 193

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004BA300 (PC 0x004BA300, 193 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004B9E00(int, int, int);
    void sub_004BA220(int, int);
};

extern "C" int DAT_0081D640;
extern "C" void __cdecl sub_0043CE70(int);

class Class_004BA300 {
  public:
    void sub_004BA300(int arg0, int arg1);
};

void Class_004BA300::sub_004BA300(int arg0, int arg1) {
    int value = 0;
    if (arg1) {
        value = arg1;
    }
    switch (arg0) {
    case 1:
        ((Object *)DAT_0081D640)->sub_004B9E00((int)this, value, 1);
        return;
    case 9:
        ((Object *)DAT_0081D640)->sub_004B9E00((int)this, value, 4);
        return;
    case 7:
        ((Object *)DAT_0081D640)->sub_004B9E00((int)this, value, 2);
        return;
    case 10:
    case 11:
        ((Object *)DAT_0081D640)->sub_004BA220((int)this, value);
        return;
    case 13:
        sub_0043CE70((int)this);
    case 8:
        ((Object *)DAT_0081D640)->sub_004B9E00((int)this, value, 3);
    default:
        break;
    }
}

