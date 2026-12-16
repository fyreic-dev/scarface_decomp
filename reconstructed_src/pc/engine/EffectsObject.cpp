// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/EffectsObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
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

