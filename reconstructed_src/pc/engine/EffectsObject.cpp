// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/EffectsObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] EffectsObject::vfunc_00 (0x005E7F70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// EffectsObject::vfunc_00 (0x005E7F70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AEE0[];

class EffectsObject
{
public:
    virtual void* vfunc_00();
};

void* EffectsObject::vfunc_00()
{
    return DAT_0082AEE0;
}

// ============================================================================
// [VERIFIED] EffectsObject::vfunc_01 (0x005E8330, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// EffectsObject::vfunc_01 (0x005E8330, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E7F00(void);
extern "C" void __cdecl sub_0043CE70(int);

class EffectsObject
{
public:
    virtual void vfunc_00();
    virtual EffectsObject* vfunc_01(int a1);
};

EffectsObject* EffectsObject::vfunc_01(int a1)
{
    sub_005E7F00();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] EffectsObject::vfunc_04 (0x005E8C60, 285 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates the base mode, resolves a missing object reference, and, when enabled, replaces a resource and passes it a data block from a table search.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E8C60.cpp --va 0x005E8C60 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_005E8C60@Self
// bin: pc
// what: Updates the base mode, resolves a missing object reference, and, when enabled, replaces a resource and passes it a data block from a table search.
// va: 0x005E8C60
// tool: claude-opus
// how: read

struct Blk { int d[16]; };
struct Obj { char pad[0x28]; int f28; int f2c; };
extern "C" int __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_00444540(int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);
extern "C" void __cdecl sub_00462340(int*);
extern "C" int __cdecl sub_00465840(int, int, int);
extern "C" void __cdecl sub_004623D0(int, Blk*);
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007D9B90[];
extern "C" char DAT_007D9BB0[];
struct Ent { char pad[0x34]; Blk blk; };
struct Tbl { char pad[0x30]; Ent** arr; char pad2[4]; short count; Ent* Get(short i){ return arr[i]; } };
struct Mgr { char pad[0x40]; Tbl* tbl; };
extern "C" Mgr* DAT_00822AF8;
extern "C" Ent* DAT_00825A78;
struct Dc { void sub_004BF5B0(int); };
struct Self {
  char pad[0xa8]; int m_a8; char pad1[0xdc-0xac]; int m_dc; unsigned char m_e0; char p3[3]; int m_e4; int m_e8;
  void sub_004430D0(int);
  void sub_005E8C60(int);
};
void Self::sub_005E8C60(int a1){
  Blk S;
  sub_004430D0(a1);
  if (m_a8) {
    int* pf = &m_dc;
    if (!sub_00443A00(*pf)) {
      int fa8 = m_a8;
      int r = sub_00444540(fa8, 0);
      int x = sub_007027CC(r, 0, (int)DAT_007B8C70, (int)DAT_007D9B90, 0);
      ((Dc*)pf)->sub_004BF5B0(x);
    }
  }
  if (m_e0) {
    int fe4 = m_e4;
    int r = sub_00444540(fe4, 0);
    Obj* t = (Obj*)sub_007027CC(r, 0, (int)DAT_007B8C70, (int)DAT_007D9BB0, 0);
    if (t) {
      int* dst = &m_e8;
      if (*dst) sub_00462340(dst);
      int rv = sub_00465840(t->f28, t->f2c, 1);
      *dst = rv;
      Tbl* tb = DAT_00822AF8->tbl;
      int n = tb->count;
      for (int i = 0; i < n; i++) {
        Ent* e = tb->Get(i);
        if (DAT_00825A78 && e == DAT_00825A78) { S = e->blk; break; }
      }
      sub_004623D0(rv, &S);
    }
  }
}

// ============================================================================
// [VERIFIED] EffectsObject::vfunc_09 (0x005E8D80, 962 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates object flags using timers, height and active spheres, and applies player transforms to configured linked objects.
// ============================================================================
// bin: pc
// va: 0x005E8D80
// what: Updates object flags using timers, height and active spheres, and applies player transforms to configured linked objects.
// tool: gpt-6.2-sol
// how: read

struct Vec3 { float x, y, z; };
namespace math {
struct Matrix {
    float m[16];
    void sub_00660C90(const Vec3* v);
    void sub_006608C0();
    void sub_00661800(const Vec3* v);
};
}
struct Unk { void sub_00661800(const Vec3* v); };
struct Obj;
struct Mgr { Obj* sub_004BF5D0(int v); };
struct Obj2 { char pad[0x74]; void* f74; void* f78; };
struct ObjList { char pad0[0x30]; Obj** items; char pad1[4]; short count; };
struct Level { char pad[0x40]; ObjList* list; };
typedef bool (__fastcall *VFn)(void*);

#define FLD(p, off, T) (*(T*)((char*)(p) + (off)))

extern "C" {
double __cdecl sqrt(double);
void sub_00462340(void** p);
void sub_00462370(void* o, const math::Matrix* m);
void sub_004623D0(void* o, const math::Matrix* m);
void sub_004624B0(void* o, int zero, int v);
Obj2* sub_00443A00(int);
extern Level* DAT_00822af8;
extern Obj* DAT_00825a78;
extern unsigned int DAT_0082adf0;
extern int DAT_0082ff0c;
extern Mgr DAT_0082ff08;
extern float DAT_007495e8;
}

struct Obj {
    void sub_005E8D80(int unused);
    void sub_005E8AF0(Obj* o, const Vec3* v);
    float sub_005E0130();
    Vec3* sub_00572480(int);
    Vec3* sub_00574A50();
};

void Obj::sub_005E8D80(int unused)
{
    register long n;
    register Vec3 w;
    float r;
    bool flag;
    math::Matrix m;
    ObjList* l;

    if (FLD(this, 0xe0, char)) {
        void* p = FLD(this, 0xe8, void*);
        if (p) {
            l = DAT_00822af8->list;
            n = l->count;
            for (int i = 0; i < n; i++) {
                Obj* o = l->items[(short)i];
                if (DAT_00825a78 && o == DAT_00825a78) {
                    m = *(math::Matrix*)((char*)o + 0x34);
                    break;
                }
            }
            sub_00462370(p, &m);
        }
    } else {
        if (FLD(this, 0xe8, void*)) sub_00462340((void**)((char*)this + 0xe8));
    }

    /* @region R0092 */
    r = 0.0f;
    Obj* esi = DAT_0082ff08.sub_004BF5D0(DAT_0082ff0c);
    flag = esi && (*(VFn*)(*(char**)esi + 0xb8))(esi);
    if (flag) r = esi->sub_005E0130();

    /* @endregion */
    /* @region R0117 */
    l = DAT_00822af8->list;
    n = l->count;
    for (int i = 0; i < n; i++) {
        Obj* o = l->items[(short)i];
        if (FLD(o, 0x3a1, char) && FLD(o, 0x3a4, int) > FLD(this, 0xb8, int))
            FLD(o, 0x3a1, char) = 0;
        Vec3 v = *(Vec3*)((char*)o + 0x64);
        /* @endregion */
        /* @region R0147 */
        register char dl = 0;
        if (flag && v.y < r) dl = 1;
        if (!FLD(o, 0x3a1, char) && !dl) {
            for (int j = 0; j < FLD(this, 0xb0, int); j++) {
                char* e = FLD(this, 0xac, char*) + j * 0x30;
                if (e[0x2c]) {
                    double dx = ((float*)e)[0] - v.x;
                    double dy = ((float*)e)[1] - v.y;
                    double dz = ((float*)e)[2] - v.z;
                    float d = (float)sqrt(dz * dz + dy * dy + dx * dx);
                    if (d <= ((float*)e)[3]) {
                        FLD(o, 0x3a1, char) = 1;
                        FLD(o, 0x3a4, int) = 0;
                    }
                }
            }
        }
    }

    /* @endregion */
    /* @region R01C3 */
    if (FLD(this, 0xcc, char) || FLD(this, 0xcd, char) ||
        (FLD(this, 0xce, char) && DAT_0082adf0 % 0xf0 == 0)) {
        l = DAT_00822af8->list;
        n = l->count;
        for (int i = 0; i < n; i++) {
            Obj* o = l->items[(short)i];
            if (DAT_00825a78 && o == DAT_00825a78) {
                /* @endregion */
                /* @region R0244 */
                Vec3 v = *o->sub_00574A50();
                v.x *= -1.0f;
                v.z *= -1.0f;
                if (FLD(this, 0xcc, char)) sub_005E8AF0(o, &v);
                w = *o->sub_00572480(3);
                void* es;
                /* @endregion */
                /* @region R02C1 */
                if (FLD(this, 0xce, char)) {
                    if (sub_00443A00(FLD(this, 0xdc, int))) {
                        es = sub_00443A00(FLD(this, 0xdc, int))->f78;
                        sub_00443A00(FLD(this, 0xdc, int));
                        m.sub_006608C0();
                        m.sub_00661800(&v);
                        m.sub_00660C90(&w);
                        if (es) {
                            sub_004623D0(es, &m);
                            sub_004624B0(es, 0, FLD(this, 0xc4, int));
                        }
                    }
                }
                /* @endregion */
                /* @region R0338 */
                if (FLD(this, 0xcd, char)) {
                    if (sub_00443A00(FLD(this, 0xdc, int))) {
                        sub_00443A00(FLD(this, 0xdc, int));
                        es = sub_00443A00(FLD(this, 0xdc, int))->f74;
                        m.sub_006608C0();
                        m.sub_00661800(&v);
                        m.sub_00660C90(&w);
                        if (es) {
                            sub_004623D0(es, &m);
                            sub_004624B0(es, 0, FLD(this, 0xc8, int));
                        }
                    }
                }
                /* @endregion */
                return;
            }
        }
    }
}

