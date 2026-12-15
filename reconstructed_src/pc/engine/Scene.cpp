// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Scene.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_01 (0x00468AC0, 81 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Assigns the object's owner field and stores a counted reference in the first empty list slot.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00468AC0.cpp --va 0x00468AC0 --bin pc --match sub_00468AC0@Self
// bin: pc
// what: Assigns the object's owner field and stores a counted reference in the first empty list slot.
// va: 0x00468AC0
// tool: claude-haiku
// how: read

struct Obj { virtual void AddRef(); virtual void Release(); char pad[0x78]; int f7c; };
template<class T> struct RefPtr { T* p;
  RefPtr& operator=(T* q){ q->AddRef(); if(p) p->Release(); p=q; return *this; }
  operator T*() const { return p; } };
template<class T> struct Vec { T* m_begin; T* m_end; int size() const { return m_end - m_begin; } T& operator[](int i){ return m_begin[i]; } };
struct Self {
  int p0;
  Vec< RefPtr<Obj> > list;
  int pc, p10;
  int f14;
  void sub_00468AC0(Obj* arg);
};
void Self::sub_00468AC0(Obj* arg) {
  arg->f7c = f14;
  int n = list.size();
  for (int i = 0; i < n; i++) {
    if (!list[i]) { list[i] = arg; return; }
  }
}

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_02 (0x00468B20, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds a pointer in the array, releases it and clears its slot.
// ============================================================================
// bin: pc
// va: 0x00468B20
// what: Finds a pointer in the array, releases it and clears its slot.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00468B20.cpp --va 0x00468B20 --bin pc --match 'sub_00468B20'
// unit: byte twin of xb 0x0004D770 (sub_0004D770): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00468B20 (0x0004D770, 94 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

struct Unk_00468B20_2 {
    int unk00; /* off 0x0 */
};

class Class_00468B20 {
  public:
    char m_pad00[0x4];
    void sub_00468B20(int a1);
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

void Class_00468B20::sub_00468B20(int a1) {
    int count, index, base, entry, value;

    index = (int)this;
    count = m_Field08;
    count -= m_Field04;
    index = 0;
    count >>= 2;
    if (0 >= count)
        goto L_5A;
    value = a1;
    base = *(volatile int *)&m_Field04;
    entry = base;
L_20:
    if (((Unk_00468B20_2 *)entry)->unk00 != value) {
        index++;
        entry += 4;
        if (index < count)
            goto L_20;
        return;
    }
    value = index * 4;
    index = ((Unk_00468B20_2 *)(base + value))->unk00;
    if (index) {
        ((Object *)index)->vfunc_01();
        ((Unk_00468B20_2 *)(base + value))->unk00 = 0;
    }
    index = m_Field04;
    ((Unk_00468B20_2 *)(value + index))->unk00 = 0;
L_5A:;
}

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_03 (0x00468B80, 127 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, temporarily changes a global mode, invokes matching flagged entries, and restores the previous mode.
// ============================================================================
// bin: pc
// va: 0x00468B80
// what: When enabled, temporarily changes a global mode, invokes matching flagged entries, and restores the previous mode.
// tool: gpt-6.1-sol
// how: read

struct VG_00468B80
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(int); virtual unsigned char v87();
};

struct VE_00468B80
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    char pad04[0x50];
    unsigned int m54;
    char pad58[0x28];
    unsigned char m80;
};

extern "C" VG_00468B80* DAT_00831684;

class Class_00468B80
{
public:
    char m_pad00[4];
    void sub_00468B80();
    VE_00468B80** m_Field04;
    VE_00468B80** m_Field08;
    int m_Field0C;
    unsigned char m_Field10;
    char m_pad11[7];
    unsigned int m_Field18;
};

void Class_00468B80::sub_00468B80()
{
    if (!m_Field10) {
        return;
    }
    unsigned int slot;
    VG_00468B80* g = DAT_00831684;
    *(unsigned char*)&slot = g->v87();
    DAT_00831684->v86(0);
    int n = ((int)m_Field08 - (int)m_Field04) >> 2;
    for (int i = 0; i < n; i++) {
        VE_00468B80* e = m_Field04[i];
        if (e && (e->m54 & m_Field18) && (e->m80 & 0x10)) {
            e->v11();
        }
    }
    g = DAT_00831684;
    g->v86(slot);
}

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_04 (0x00468C00, 79 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00468C00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00468C00.cpp --va 0x00468C00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@Scene@renderer@@|vfunc_04@Scene@renderer@' --size 79

// unit: same source as xb 0x0004D700 (renderer::Scene::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// renderer::Scene::vfunc_04 (0x0004D700, 79 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00468C00 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int);
    char pad_04[0x50];   /* off 0x4 */
    int unk54;           /* off 0x54 */
    char pad_58[0x28];   /* off 0x58 */
    unsigned char unk80; /* off 0x80 */
};

namespace renderer {

class Scene {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    int m_Field04; // +0x04
    int m_Field08; // +0x08
    char m_pad0C[0x4];
    bool m_Field10; // +0x10
    char m_pad11[0x7];
    int m_Field18; // +0x18
};

void Scene::vfunc_04(int a1) {
    Unk_00468C00 *obj;
    int count;
    int index;

    if (m_Field10) {
        count = (m_Field08 - m_Field04) >> 2;
        for (index = 0; index < count; index++) {
            obj = ((Unk_00468C00 **)m_Field04)[index];
            if (obj) {
                if ((obj->unk80 & 16) && (m_Field18 & obj->unk54)) {
                    obj->vfunc_09(a1);
                }
            }
        }
    }
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_00 (0x00468F70, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::Scene::vfunc_00 (0x00468F70, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00468DD0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace renderer {

class Scene
{
public:
    virtual Scene* vfunc_00(int a1);
};

Scene* Scene::vfunc_00(int a1)
{
    sub_00468DD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

