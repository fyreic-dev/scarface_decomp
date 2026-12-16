// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ZonePkgLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::ZonePkgLoader::vfunc_06 (0x00472680, 660 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads a zone package: its name, then each piece of world geometry it lists, which it looks up and sets up.
// ============================================================================
// bin: pc
// va: 0x00472680
// verify: python portal/verify.py pc_00472680.cpp --bin pc --va 0x00472680 --match "?sub_00472680@ZonePkgLoader@renderer@@"
// what: Loads a zone package: its name, then each piece of world geometry it lists, which it looks up and sets up.
// tool: Claude Opus 5.5 (parked near miss 659/660; closed by swarm2 T6: `self = this` sets the [offset+data] operand order, Renderable named Class_00474BA0, operator new/delete on Class_006E9810)

class DataStream
{
public:
    void sub_006EB050(void* buffer, int count, int size, int swap) throw();
};

class ChunkFile
{
public:
    bool sub_006EB110();                // chunks remain
    unsigned int sub_006EB150();        // begins the next chunk; its id
    void sub_006EB300();                // ends the chunk
    unsigned int sub_006EB350();        // the current chunk's id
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
void* __cdecl OperatorNew(unsigned int size);
extern "C" unsigned int __cdecl sub_006DC230(const char* name, int);   // a name's uid
extern "C" unsigned int __cdecl sub_006683B0(const char* name);        // a name's id

struct Vector
{
    float x, y, z;
};

class EntityStore;

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
class ObjectLoader : public core::IRefCount
{
public:
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(content::LoadObject** object, unsigned int* uid, ChunkFile* file, ::EntityStore* store);
};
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

class LoaderList
{
public:
    content::ObjectLoader* sub_006EA150(unsigned int chunk);
};
extern "C" LoaderList* DAT_0085CE58;

class EntityStore
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04(const content::LoadInventory::Caster& caster, unsigned int key); // +0x10: finds an object
};

template <class T> inline T* Find(EntityStore* store, const char* name)
{
    unsigned int key = sub_006683B0(name);
    return (T*)store->vfunc_04(content::LoadInventory::DynamicCaster<T>(), key);
}

template <class T> class Array
{
public:
    Array() : m_Data(0), m_Count(0) {}
    void sub_00468D60(int count, const T& value);   // resizes, filling with value
    T* m_Data;
    int m_Count;
};


namespace renderer {

class WorldGeoRenderable : public core::IRefCount
{
};

class Class_006E9810
{
public:
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    static void operator delete(void* memory);
};

class Class_00474BA0 : public content::LoadObject, public Class_006E9810
{
public:
    Class_00474BA0(int a1);
    char m_pad04[0x50];
    int m_Field54;                        // +0x54
    char m_pad58[0x2C];
};

class ZonePkgRenderable : public Class_00474BA0
{
public:
    ZonePkgRenderable() : Class_00474BA0(0)
    {
        m_Field54 = 0x8000;
    }
    Array<WorldGeoRenderable*> m_Pieces;  // +0x84
    char m_pad8C[4];
};

class ZonePkgLoader : public content::ObjectLoader
{
public:
    void sub_00471C10(ChunkFile* file, WorldGeoRenderable* piece);
    virtual void sub_00472680(ZonePkgRenderable** object, unsigned int* uid, ChunkFile* file, EntityStore* store);
};

void ZonePkgLoader::sub_00472680(ZonePkgRenderable** object, unsigned int* uid, ChunkFile* file, EntityStore* store)
{
    ZonePkgLoader* self = this;
    char name[255] = "";
    file->GetString(name);
    *uid = sub_006DC230(name, 0);
    ZonePkgRenderable* package = new ZonePkgRenderable;
    package->vfunc_06(name);
    int count = file->GetUInt();
    package->m_Pieces.sub_00468D60(count, 0);
    for (int i = count; i > 0; --i)
        file->GetString(name);
    int index = 0;
    while (file->sub_006EB110()) {
        file->sub_006EB150();
        if (file->sub_006EB350() == 0x8800009) {
            name[0] = 0;
            file->GetString(name);
            WorldGeoRenderable* piece = Find<WorldGeoRenderable>(store, name);
            if (piece) {
                package->m_Pieces.m_Data[index] = 0;
                WorldGeoRenderable*& slot = package->m_Pieces.m_Data[index];
                piece->vfunc_00();
                if (slot)
                    slot->vfunc_01();
                slot = piece;
                self->sub_00471C10(file, package->m_Pieces.m_Data[index]);
            }
            ++index;
        }
        file->sub_006EB300();
    }
    *object = package;
}

}

