// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ShaderLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShaderLoader::vfunc_06 (0x0067EBD0, 1352 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Loads a shader: its name and kind, then its parameters (textures, switches such as lighting and blend
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0067EBD0.cpp --va 0x0067EBD0 --bin pc --match 'sub_0067EBD0@'
// bin: pc
// va: 0x0067EBD0
// what: Loads a shader: its name and kind, then its parameters (textures, switches such as lighting and blend
// what: mode, numbers, colours, vectors and matrices), and builds it.
// tool: Claude Opus 5.5

class DataStream
{
public:
    void sub_006EB050(void* buffer, int count, int size, int swap);
};

class ChunkFile
{
public:
    bool sub_006EB110();                // chunks remain
    unsigned int sub_006EB150();        // begins the next chunk; its id
    void sub_006EB300();                // ends the chunk
    char m_pad000[0x284];
    DataStream* stream;                 // +0x284

    unsigned int GetUInt()
    {
        unsigned int value;
        stream->sub_006EB050(&value, 1, 4, 1);
        return value;
    }
    float GetFloat()
    {
        float value;
        stream->sub_006EB050(&value, 1, 4, 1);
        return value;
    }
    unsigned char GetUChar()
    {
        unsigned char value;
        stream->sub_006EB050(&value, 1, 1, 1);
        return value;
    }
    void GetData(void* buffer, int count, int size)
    {
        stream->sub_006EB050(buffer, count, size, 1);
    }
    void GetString(char* buffer)
    {
        int size = GetUChar();
        GetData(buffer, size, 1);
        buffer[size] = 0;
    }
};

extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);
extern "C" unsigned int __cdecl sub_006DC230(const char* name, int);   // a name's uid
extern "C" unsigned int __cdecl sub_006683B0(const char* name);        // a name's id
void* __cdecl sub_006DC390(int heap, unsigned int size);
void __cdecl FreeMemory(void* memory);

struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float m[4][4];
};

namespace content {
class LoadInventory
{
public:
    class Caster
    {
    public:
        virtual void* Cast(void* object) = 0;
    };
    template <class T> class DynamicCaster : public Caster
    {
    public:
        virtual void* Cast(void* object);
    };
};
}

class EntityStore
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04(const content::LoadInventory::Caster& caster, unsigned int key); // +0x10: finds an object
};

namespace pure3d {

template <class T> inline T* Find(EntityStore* store, const char* name)
{
    unsigned int key = sub_006683B0(name);
    return (T*)store->vfunc_04(content::LoadInventory::DynamicCaster<T>(), key);
}

// What draws with a shader's settings.
class ShaderImplementation
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(unsigned int param, void* texture);          // +0x14
    virtual void vfunc_06(unsigned int param, int value);              // +0x18
    virtual void vfunc_07(unsigned int param, float value);            // +0x1C
    virtual void vfunc_08(unsigned int param, unsigned int colour);    // +0x20
    virtual void vfunc_09(unsigned int param, const Vector* value);    // +0x24
    virtual void vfunc_10(unsigned int param, const Matrix* value);    // +0x28
};

class Texture
{
public:
    virtual void vfunc_00();
    char m_pad04[0x8];
    void* m_Implementation;               // +0x0C
};

class Shader
{
public:
    Shader* sub_0067E920(const char* kind, const char* source);   // the constructor
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
    void sub_0067E850(int mode);               // sets its blend mode
    void sub_0067E8B0(bool on);                // turns its alpha test on or off
    char m_pad04[0x8];
    ShaderImplementation* m_Implementation;    // +0x0C
    Texture* m_Texture;                        // +0x10
    unsigned char m_Field14;                   // +0x14
    unsigned char m_Field15;                   // +0x15
    unsigned char m_Flag0 : 1;                 // +0x16
    unsigned char m_Lit : 1;
    unsigned char m_Flag2 : 1;
    unsigned char m_AlphaTest : 1;
};

class ShaderLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void sub_0067EBD0(Shader** object, unsigned int* uid, ChunkFile* file, EntityStore* store);
};

void ShaderLoader::sub_0067EBD0(Shader** object, unsigned int* uid, ChunkFile* file, EntityStore* store)
{
    char name[256];
    file->GetString(name);
    file->GetUInt();
    char kind[256];
    file->GetString(kind);
    file->GetUInt();
    file->GetUInt();
    file->GetUInt();
    file->GetUInt();
    void* memory = Shader::operator new(0x18);
    Shader* shader = memory ? ((Shader*)memory)->sub_0067E920(kind, 0) : 0;
    while (file->sub_006EB110()) {
        switch (file->sub_006EB150()) {
        case 0x11001: {
            if (shader)
                shader->vfunc_01();
            char sourceName[256];
            file->GetString(sourceName);
            unsigned int size = file->GetUInt();
            char* source = (char*)sub_006DC390(1, size + 1);
            file->GetData(source, size, 1);
            source[size] = 0;
            memory = Shader::operator new(0x18);
            shader = memory ? ((Shader*)memory)->sub_0067E920(kind, source) : 0;
            FreeMemory(source);
            break;
        }
        case 0x11002: {
            unsigned int param = file->GetUInt();
            char textureName[256];
            file->GetString(textureName);
            Texture* texture = Find<Texture>(store, textureName);
            if (texture) {
                shader->m_Texture = texture;
                shader->m_Implementation->vfunc_05(param, texture->m_Implementation);
            }
            break;
        }
        case 0x11003: {
            unsigned int param = file->GetUInt();
            int value = file->GetUInt();
            if (param == 'TIL') {
                bool on = value != 0;
                shader->m_Implementation->vfunc_06('TIL', on);
                shader->m_Lit = on;
            } else if (param == 'MULA') {
                bool on = value != 0;
                shader->m_Implementation->vfunc_06('MULA', on);
                shader->m_Flag2 = on;
            } else if (param == 'DMLB')
                shader->sub_0067E850(value);
            else if (param == 'TSTA')
                shader->sub_0067E8B0(value != 0);
            else if (param == 'VBCM') {
                if (shader->m_Field15 == 3 && value)
                    shader->m_Field15 = 4;
                shader->m_Implementation->vfunc_06('VBCM', value);
            } else
                shader->m_Implementation->vfunc_06(param, value);
            break;
        }
        case 0x11004: {
            unsigned int param = file->GetUInt();
            float value = file->GetFloat();
            shader->m_Implementation->vfunc_07(param, value);
            break;
        }
        case 0x11005: {
            unsigned int param = file->GetUInt();
            unsigned int colour = file->GetUInt();
            if (param != 'IBMA')
                shader->m_Implementation->vfunc_08(param, colour);
            if (param == 'FFID')
                shader->m_Implementation->vfunc_08('IBMA', colour);
            break;
        }
        case 0x11006: {
            unsigned int param = file->GetUInt();
            Vector value;
            file->GetData(&value, 3, 4);
            shader->m_Implementation->vfunc_09(param, &value);
            break;
        }
        case 0x11007: {
            unsigned int param = file->GetUInt();
            Matrix value;
            file->GetData(&value, 16, 4);
            shader->m_Implementation->vfunc_10(param, &value);
            break;
        }
        }
        file->sub_006EB300();
    }
    shader->vfunc_06(name);
    *object = shader;
    *uid = sub_006DC230(name, 0);
}

}

