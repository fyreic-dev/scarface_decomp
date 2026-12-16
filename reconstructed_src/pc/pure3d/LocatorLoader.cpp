// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/LocatorLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::LocatorLoader::vfunc_06 (0x0069B8B0, 384 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Loads a named fog object with a color and optional four-value settings from child chunks, then outputs it and a value derived from its name.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069B8B0.cpp --va 0x0069B8B0 --bin pc --match sub_0069B8B0
// bin: pc
// what: Loads a named fog object with a color and optional four-value settings from child chunks, then outputs it and a value derived from its name.
// va: 0x0069B8B0
// tool: claude-opus
// how: read

extern "C" void* __cdecl OperatorNew_Lib(unsigned int);
extern "C" unsigned int __cdecl sub_006DC230(const char*, int);

struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; Vec4() {} Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} };

struct Stream {
    void sub_006EB050(void* buf, int count, int size, int swap);
    unsigned char GetUChar() { unsigned char v; sub_006EB050(&v, 1, 1, 1); return v; }
    int GetInt() { int v; sub_006EB050(&v, 1, 4, 1); return v; }
};

struct ChunkFile {
    char pad[0x284];
    Stream* stream;
    bool sub_006EB110();
    unsigned int sub_006EB150();
    void sub_006EB300();
    void GetPString(char* buf) {
        unsigned char len = stream->GetUChar();
        stream->sub_006EB050(buf, len, 1, 1);
        buf[len] = 0;
    }
};

namespace pure3d {
class Entity {
public:
    Entity() throw();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void SetName(const char*);
    int m_4;
    int m_8;
};
}

class Fog : public pure3d::Entity {
public:
    static void* operator new(unsigned int n) { return OperatorNew_Lib(n); }
    Fog() { m_18.x = m_18.y = m_18.z = 0.0f; m_18.w = 1.0f; }
    virtual void v0();
    void SetColour(Vec3 c) { m_c.x = c.x; m_c.y = c.y; m_c.z = c.z; }
    void SetValues(const Vec4& c) { m_18 = c; }
    Vec3 m_c;
    Vec4 m_18;
};

void __stdcall sub_0069B8B0(void** obj, unsigned int* uid, ChunkFile* f, int depth)
{
    char name[256];
    f->GetPString(name);
    f->stream->GetInt();
    Vec3 v;
    f->stream->sub_006EB050(&v, 3, 4, 1);
    Fog* fog = new Fog;
    fog->SetName(name);
    fog->SetColour(v);
    while (f->sub_006EB110()) {
        if (f->sub_006EB150() == 0x14001) {
            float c[4];
            f->stream->sub_006EB050(c, 4, 4, 1);
            fog->SetValues(Vec4(c[0], c[1], c[2], c[3]));
        }
        f->sub_006EB300();
    }
    *obj = fog;
    *uid = sub_006DC230(name, 0);
}

