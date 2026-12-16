// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ResourceManagerFlowClient.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ResourceManager::ResourceManagerFlowClient::vfunc_00 (0x0047FB50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// ResourceManager::ResourceManagerFlowClient::vfunc_00 (0x0047FB50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0047F5E0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace ResourceManager {

class ResourceManagerFlowClient
{
public:
    virtual ResourceManagerFlowClient* vfunc_00(int a1);
};

ResourceManagerFlowClient* ResourceManagerFlowClient::vfunc_00(int a1)
{
    sub_0047F5E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] ResourceManager::ResourceManagerFlowClient::vfunc_02 (0x00480250, 690 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Processes queued work within an adjusted time budget, transfers completed results, removes finished tasks, and runs callbacks and cleanup.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00480250.cpp --va 0x00480250 --bin pc --match sub_00480250@Worker
// bin: pc
// what: Processes queued work within an adjusted time budget, transfers completed results, removes finished tasks, and runs callbacks and cleanup.
// va: 0x00480250
// tool: floor-recovery
// how: read

struct Frame { unsigned pad[4],start,end; };
struct Class_0043C730 { int saved; ~Class_0043C730(); };
struct Class_0043C710_and_0043C730:Class_0043C730 { Class_0043C710_and_0043C730(int); };
struct Budget { unsigned sub_00673C00(); };
struct Task { virtual void f0(); virtual void destroy(); int pad[5]; int state; void *sub_0050C1F0(); void sub_0047D2D0(); };
struct Entry { short a,id; int b; Task *task; };
struct Resource { void sub_006E9A70(void*); void sub_006E9920(); };
struct List { Entry **items; int capacity; short size,pad; void sub_004C02E0(short); };
struct Alloc { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void free(Entry*); };
struct Manager { bool sub_0047D8B0(Frame*,unsigned,int*); };
struct Other { char pad[568]; int busy; void sub_0047BDD0(Frame*); };
struct Final { void sub_005DDAC0(); };
struct Callback { char pad[68]; int state; int p[1]; void (__cdecl *with)(Callback*); void (__cdecl *plain)(); char tail[96]; };
extern "C" {
extern Budget *DAT_0085CE58;
extern unsigned DAT_00811D74;
extern List DAT_00811D48;
extern Alloc *DAT_00811D34;
extern Final *DAT_0082A2C4;
extern Callback DAT_007C1230[2];
extern const float DAT_00738D80;
unsigned sub_006DC000();
Manager *sub_0047CDD0();
Other *sub_0047BDB0();
void sub_005E1BB0(...);
Resource *sub_0047C900(short);
void sub_00438F70();
void sub_00480100();
}
struct Worker { void sub_00480250(Frame*,int,int); };
void Worker::sub_00480250(Frame *frame, int unused1, int unused2) {
    unsigned budget = DAT_0085CE58->sub_00673C00();
    unsigned delta = frame->start - DAT_00811D74;
    if (budget < 25000 && delta > 50000) {
        budget = (unsigned)((float)delta * (float)budget * DAT_00738D80);
        if (budget > 13000) budget = 13000;
    }
    DAT_00811D74 = frame->end;
    unsigned elapsed = 0;
    Frame *data = frame;
    bool more = true;
    while (more && budget > elapsed) {
        unsigned started = sub_006DC000();
        {
            Class_0043C710_and_0043C730 lock(15);
            int result = 0;
            more = sub_0047CDD0()->sub_0047D8B0(data, budget - elapsed, &result);
            sub_005E1BB0(13);
            sub_0047BDB0()->sub_0047BDD0(data);
            if (sub_0047BDB0()->busy) more = false;
        }
        for (int i = DAT_00811D48.size - 1; i >= 0; --i) {
            Entry *e = DAT_00811D48.items[(short)i];
            if (e->task->state == 4) {
                short id = e->id;
                Resource *r = sub_0047C900(id);
                void *p = e->task->sub_0050C1F0();
                if (r && p) {
                    Class_0043C710_and_0043C730 lock(15);
                    r->sub_006E9A70(p);
                }
                sub_00438F70();
                e->task->sub_0047D2D0();
                if (r) r->sub_006E9920();
                DAT_00811D48.sub_004C02E0(i);
                e->task->destroy();
                e->task = 0;
                DAT_00811D34->free(e);
                data = *(Frame * volatile *)&frame;
            } else {
                if (e->task->state == 3) e->task->sub_0047D2D0();
                if (e->task->state == 5) {
                    DAT_00811D48.sub_004C02E0(i);
                    e->task->destroy();
                    e->task = 0;
                    DAT_00811D34->free(e);
                }
            }
        }
        elapsed += sub_006DC000() - started;
    }
    for (int j = 0; j < 2; ++j) {
        Callback *p = &DAT_007C1230[j];
        switch (p->state) {
        case 3: p->plain(); break;
        case 0: p->with(p); break;
        }
    }
    sub_00480100();
    DAT_0082A2C4->sub_005DDAC0();
    sub_005E1BB0();
}

