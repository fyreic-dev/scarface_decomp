// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/VertexOffsetExpressionMixerLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::VertexOffsetExpressionMixerLoader::vfunc_06 (0x00690D90, 446 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_00690D90.cpp --bin pc --va 0x00690D90 --size 446 --match 'vfunc_06@VertexOffsetExpressionMixerLoader@pure3d@@|vfunc_06@VertexOffsetExpressionMixerLoader@pure3d@' --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00690D90
// tool: claude-fable-5-2 (original) / OpenAI Codex GPT-6 (PC reference corrections)

// pure3d::VertexOffsetExpressionMixerLoader::vfunc_06, PC build (0x00690D90).
// what: Loads a vertex-offset expression mixer: its name, its expression group and the skin whose
// controller gets it, and hands it back with its name's id.
// PC differences from the Xbox version: no frame pointer, and no exception frame around the new
// (the mixer's constructor is declared as not throwing).

class DataStream
{
public:
    void sub_006EB050(void* buffer, int count, int size, int swap);
};

class ChunkFile
{
public:
    char m_pad000[0x284];
    DataStream* stream; // +0x284

    // Small readers, written in the class so they are inlined.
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

extern "C" void* __cdecl OperatorNew(unsigned int size);
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);
extern "C" unsigned int __cdecl sub_006DC230(const char* name, int);   // a name's uid
extern "C" unsigned int __cdecl sub_006683B0(const char* name);        // a name's id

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
    static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
class ObjectLoader : public core::IRefCount
{
};
}

namespace pure3d {
class Entity : public content::LoadObject
{
public:
    Entity();
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};
}

extern "C" void __cdecl sub_005E1BB0(const char* format, ...);   // a debug print, empty in this build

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

class ExpressionGroup : public Entity
{
};

class Class_00690CC0 : public Entity
{
public:
    Class_00690CC0(ExpressionGroup* group) throw();   // 0x690CC0
    char m_pad0C[0x28];
};

typedef Class_00690CC0 VertexOffsetExpressionMixer;

class ExpressionAnimationController : public core::IRefCount
{
public:
    void sub_0069F620(VertexOffsetExpressionMixer* mixer);
};

class PolySkin : public Entity
{
public:
    char m_pad0C[0x60];
    ExpressionAnimationController* m_Controller;   // +0x6C
};

class VertexOffsetExpressionMixerLoader : public content::ObjectLoader
{
public:
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(VertexOffsetExpressionMixer** object, unsigned int* uid, ChunkFile* file, EntityStore* store);
};

void VertexOffsetExpressionMixerLoader::vfunc_06(VertexOffsetExpressionMixer** object, unsigned int* uid, ChunkFile* file, EntityStore* store)
{
    file->GetUInt();
    char name[256];
    file->GetString(name);
    file->GetUInt();
    char skinName[256];
    file->GetString(skinName);
    char groupName[256];
    file->GetString(groupName);
    unsigned int groupUid = sub_006683B0(groupName);
    ExpressionGroup* group = (ExpressionGroup*)store->vfunc_04(content::LoadInventory::DynamicCaster<ExpressionGroup>(), groupUid);
    if (!group)
        sub_005E1BB0("Warning : can't find expression group '%s' for mixer '%s'\n", groupName, name);
    VertexOffsetExpressionMixer* mixer = new VertexOffsetExpressionMixer(group);
    mixer->vfunc_06(name);
    unsigned int skinUid = sub_006683B0(skinName);
    PolySkin* skin = (PolySkin*)store->vfunc_04(content::LoadInventory::DynamicCaster<PolySkin>(), skinUid);
    if (skin && skin->m_Controller)
        skin->m_Controller->sub_0069F620(mixer);
    *object = mixer;
    *uid = sub_006DC230(name, 0);
}

}

