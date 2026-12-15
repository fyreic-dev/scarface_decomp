// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/LightLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::LightLoader::vfunc_06 (0x0069B1A0, 1352 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads a named ambient, point, or directional light from chunk data and applies its colour, position, attenuation, and decay settings.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069B1A0.cpp --va 0x0069B1A0 --bin pc --match sub_0069B1A0@Class_0069B1A0
// bin: pc
// what: Loads a named ambient, point, or directional light from chunk data and applies its colour, position, attenuation, and decay settings.
// va: 0x0069B1A0
// tool: gemini-4 (high effort)
// how: read

extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);
extern "C" int __cdecl sub_006DC230(const char* name, int arg);

struct Vec3 {
    float x, y, z;
};

struct Stream {
    bool sub_006EB050(void* dst, int a, int size, int count);
};

struct ChunkFile {
    char pad[0x284];
    Stream* m_Stream;
    bool sub_006EB110();
    void sub_006EB150();
    unsigned int sub_006EB350();
    void sub_006EB300();

    unsigned char GetUChar() {
        unsigned char val;
        m_Stream->sub_006EB050(&val, 1, 1, 1);
        return val;
    }
    int GetInt() {
        int val;
        m_Stream->sub_006EB050(&val, 1, 4, 1);
        return val;
    }
    unsigned int GetUInt() {
        unsigned int val;
        m_Stream->sub_006EB050(&val, 1, 4, 1);
        return val;
    }
    float GetFloat() {
        float val;
        m_Stream->sub_006EB050(&val, 1, 4, 1);
        return val;
    }
    void GetPString(char* dst) {
        unsigned char len = GetUChar();
        m_Stream->sub_006EB050(dst, len, 1, 1);
        dst[len] = 0;
    }
    void GetData(void* dst, int count, int size) {
        m_Stream->sub_006EB050(dst, count, size, 1);
    }
};

struct Light {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(const char* name);
    virtual void v1C();
    virtual void v20();
    virtual void v24(float x, float y, float z);
    virtual void v28(Vec3* pos);

    char pad04[0xA];
    bool m_Flag0E;
    char pad0F[5];
    unsigned int m_Colour14;

    void sub_00688C20(unsigned int c);
    void sub_00688C80(bool b);
    void sub_0068A6F0(int t);
    void sub_00688E10(Vec3* a, Vec3* b);
    void sub_00688CC0(float r);
    void sub_00517CE0(int m);
};

struct DirectionalLight : public Light {
    DirectionalLight* sub_006892A0();
    void sub_00689310(float x, float y, float z);
};

struct PointLight : public Light {
    PointLight* sub_006894F0();
    void sub_00689580(float a, float b, float c);
};

struct AmbientLight : public Light {
    AmbientLight* sub_00689450();
};

struct Class_0069B1A0 {
    void sub_0069B1A0(Light** outLight, int* outUid, ChunkFile* file, void* store);
};

void Class_0069B1A0::sub_0069B1A0(Light** outLight, int* outUid, ChunkFile* file, void* store) {
    char name[256];
    file->GetPString(name);
    *outUid = sub_006DC230(name, 0);

    file->GetInt();
    int lightType = file->GetInt();
    unsigned int colour = file->GetUInt();
    float attenA = file->GetFloat();
    float attenB = file->GetFloat();
    float attenC = file->GetFloat();
    bool enabled = (file->GetInt() != 0);

    Vec3 dir;
    dir.x = 0.0f;
    dir.y = -1.0f;
    dir.z = 0.0f;
    Vec3 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int decayType = 0;
    Vec3 decayMin;
    decayMin.x = 0.0f;
    decayMin.y = 0.0f;
    decayMin.z = 0.0f;
    Vec3 decayMax;
    decayMax.x = 0.0f;
    decayMax.y = 0.0f;
    decayMax.z = 0.0f;
    float decayRotY = 0.0f;
    bool flag = false;
    int shadeMode = 0;
    Light* light = 0;

    while (file->sub_006EB110()) {
        file->sub_006EB150();
        unsigned int id = file->sub_006EB350();
        switch (id) {
            case 0x13001:
                file->GetData(&dir, 3, 4);
                break;
            case 0x13002:
                file->GetData(&pos, 3, 4);
                break;
            case 0x13003:
                file->GetFloat();
                file->GetFloat();
                file->GetFloat();
                file->GetFloat();
                break;
            case 0x13006:
                switch (file->GetInt()) {
                    case 1: decayType = 1; break;
                    case 2: decayType = 2; break;
                    case 3: decayType = 3; break;
                    default: decayType = 0; break;
                }
                file->GetData(&decayMin, 3, 4);
                file->GetData(&decayMax, 3, 4);
                while (file->sub_006EB110()) {
                    file->sub_006EB150();
                    if (file->sub_006EB350() == 0x13007) {
                        decayRotY = file->GetFloat();
                    }
                    file->sub_006EB300();
                }
                break;
            case 0x13004:
                flag = (file->GetInt() == 1);
                break;
            case 0x13008:
                switch (file->GetInt()) {
                    case 1: shadeMode = 1; break;
                    case 2: shadeMode = 2; break;
                    default: shadeMode = 0; break;
                }
                break;
        }
        file->sub_006EB300();
    }

    switch (lightType) {
        case 0: {
            void* mem = OperatorNew_Lib(0x54);
            AmbientLight* l = mem ? ((AmbientLight*)mem)->sub_00689450() : 0;
            l->v18(name);
            l->sub_00688C20(colour);
            l->m_Colour14 = colour;
            l->v28(&pos);
            l->sub_00688C80(enabled);
            l->sub_0068A6F0(decayType);
            l->sub_00688E10(&decayMin, &decayMax);
            l->sub_00688CC0(decayRotY);
            l->sub_00517CE0(shadeMode);
            light = l;
            break;
        }
        case 1: {
            void* mem = OperatorNew_Lib(0x64);
            PointLight* l = mem ? ((PointLight*)mem)->sub_006894F0() : 0;
            l->v18(name);
            l->sub_00688C20(colour);
            l->m_Colour14 = colour;
            l->v24(pos.x, pos.y, pos.z);
            l->sub_00688C80(enabled);
            l->sub_00689580(attenA, attenB, attenC);
            l->sub_0068A6F0(decayType);
            l->sub_00688E10(&decayMin, &decayMax);
            l->m_Flag0E = flag;
            l->sub_00688CC0(decayRotY);
            l->sub_00517CE0(shadeMode);
            light = l;
            break;
        }
        case 2: {
            void* mem = OperatorNew_Lib(0x60);
            DirectionalLight* l = mem ? ((DirectionalLight*)mem)->sub_006892A0() : 0;
            l->v18(name);
            l->sub_00688C20(colour);
            l->m_Colour14 = colour;
            l->v28(&pos);
            l->sub_00689310(dir.x, dir.y, dir.z);
            l->sub_00688C80(enabled);
            l->sub_0068A6F0(decayType);
            l->sub_00688E10(&decayMin, &decayMax);
            l->m_Flag0E = flag;
            l->sub_00688CC0(decayRotY);
            l->sub_00517CE0(shadeMode);
            light = l;
            break;
        }
    }
    *outLight = light;
}

