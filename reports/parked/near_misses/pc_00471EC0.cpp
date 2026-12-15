// bin: pc
// va: 0x00471EC0
// verify: --match '?vfunc_06@WorldGeoLoader@renderer@@'
// PARKED at 1980/1982 bytes (/G7; 604 of 606 instructions in place), research swarm study "switches and loops (T8)",
// 15 December 2026, re-checked for this archive the same day. Renderer::WorldGeoLoader::vfunc_06 (--match
// 'vfunc_06@WorldGeoLoader').
// Left: two SIB operand orders in the parts loop: `[esi+edx]` and `[esi+eax+4]` in the game (base = the CSE'd `k*8`,
// index = the begin pointer), the reverse here.
// Exact difference (jumps whose targets only shift left out):
//   +0x6DF game: mov eax,[esi+edx]
//          ours: mov eax,[edx+esi]
//   +0x6F3 game: movzx ecx,word ptr [esi+eax+4]
//          ours: movzx ecx,word ptr [eax+esi+4]
// Tried, do not repeat: `m_Begin[(unsigned short)k]`, char* offsets either order, `k[begin]`, an `unsigned short idx`
// local, the field read into an int local, the primitive into a local, `(i + m_Begin)->` in the accessors: all 1980;
// self = this (this pass): 1980.
// Next: the other steppers of COMPILER_NOTES (research swarm, `[offset + pointer]`): a local for a tested field, a
// non-const local for a constant; the Xbox twin xb 0x00056720 is parked with the same two orders.
// what: Loads a piece of world geometry: finds its drawable, picks a shading technique for every shader in it, marks what kind of piece its name says it is, and sets it up.
// tool: Claude Opus 5.5 (from the bytes)

extern "C" __declspec(dllimport) char* __cdecl strstr(const char* text, const char* part);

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
        DataStream* s = stream;
        s->sub_006EB050(&value, 1, 4, 1);
        return value;
    }
    unsigned char GetUChar()
    {
        unsigned char value;
        DataStream* s = stream;
        s->sub_006EB050(&value, 1, 1, 1);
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

extern "C" void* __cdecl OperatorNew(unsigned int size);      // operator new
extern "C" void* __cdecl OperatorNew_Lib(unsigned int size);
extern "C" unsigned int __cdecl sub_006DC230(const char* name, int);
extern "C" unsigned int __cdecl sub_006683B0(const char* name); // a name's id

extern "C" void __cdecl OperatorDelete(void* p);                 // operator delete

namespace core {
struct IRefCount
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};
}

namespace pure3d { class CompositeDrawable; }

namespace content {
class LoadInventory
{
public:
    // What the store's search is handed: it says whether a found object is a T.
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

// What a shader says about its material.
struct Material
{
    char m_pad00[0x14];
    signed char m_Field14;      // +0x14
    unsigned char m_Kind;       // +0x15
    unsigned char m_Flags;      // +0x16
    bool sub_00458AE0();
};

class Shader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();            // +0x1C
    virtual void vfunc_08();
    virtual Material* vfunc_09();      // +0x24
    void sub_00703300(int technique);  // picks how it is drawn
};

// A primitive's shader list entry, 0x10 bytes.
struct ShaderEntry
{
    Shader* shader;
    char m_pad04[0x0C];
};

template <class T> struct List
{
    T* m_Begin;
    T* m_End;
    unsigned int Size() const { return m_End - m_Begin; }
};
template <class T> inline T& At(const List<T>* list, unsigned int i) { return list->m_Begin[i]; }

class Primitive
{
public:
    char m_pad00[0x44];
    List<ShaderEntry> m_Shaders;   // +0x44
    unsigned int GetNumShaders() { return m_Shaders.Size(); }
    Shader* GetShader(unsigned int i) { return At(&m_Shaders, i).shader; }
};

// A mesh's primitive list entry, 8 bytes.
struct PrimitiveEntry
{
    Primitive* primitive;
    unsigned short m_Field04;
};

class Mesh
{
public:
    char m_pad00[0x24];
    List<PrimitiveEntry> m_Prims;   // +0x24
    unsigned short GetNumPrimitives() { return (unsigned short)m_Prims.Size(); }
    Primitive* GetPrimitive(unsigned short i) { return At(&m_Prims, i).primitive; }
    unsigned short GetField04(unsigned short i) { return At(&m_Prims, i).m_Field04; }
};

namespace pure3d {
class CompositeDrawable
{
public:
    char m_pad00[0x08];
    int m_Field08;             // +0x08
    char m_pad0C[0x38];
    Mesh* m_Mesh;              // +0x44
};
}

namespace renderer {

class WorldGeoRenderable;

// One part of the renderable, 0x20 bytes (its type information names it renderer::Class_00458C60_and_00458CC0).
class Class_00458C60_and_00458CC0 : public core::IRefCount
{
public:
    Class_00458C60_and_00458CC0();
    ~Class_00458C60_and_00458CC0();   // see the header: a virtual one adds a count == 0 test to new[] that the game does not have
    static void* operator new[](unsigned int size) { return OperatorNew(size); }
    void sub_005DC6A0(WorldGeoRenderable* owner);
    void sub_00458E50(Primitive* primitive, int);
    char m_pad04[0x1C];
};

class WorldGeoRenderable
{
public:
    WorldGeoRenderable();
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
    void sub_00474AC0(int);
    void sub_00473E70(pure3d::CompositeDrawable* drawable, int, int);
    void sub_00473AA0(float);
    char m_pad04[0x7C];
    unsigned char m_Flags80;      // +0x80
    char m_pad81[0x0F];
    unsigned char m_Flags90;      // +0x90
    char m_pad91[0x03];
    Class_00458C60_and_00458CC0* m_Parts;                // +0x94
    int* m_PartFields;            // +0x98
    int m_PartCount;              // +0x9C
};

class Registrar
{
public:
    void sub_0046B5B0(WorldGeoRenderable* renderable);
};

class World
{
public:
    char m_pad00[0x1C];
    Registrar* m_Registrar;   // +0x1C
    bool sub_0041C110();
};

}

extern "C" renderer::World* DAT_008111D0;
extern "C" int DAT_008113A8;

namespace renderer {

class WorldGeoLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(WorldGeoRenderable** object, unsigned int* uid, ChunkFile* file, EntityStore* store);
};

void WorldGeoLoader::vfunc_06(WorldGeoRenderable** object, unsigned int* uid, ChunkFile* file, EntityStore* store)
{
    char name[256];
    file->GetString(name);
    WorldGeoRenderable* renderable = new WorldGeoRenderable;
    renderable->vfunc_06(name);

    char drawableName[256];
    file->GetString(drawableName);
    int type = file->GetUInt();
    unsigned int drawableUid = sub_006683B0(drawableName);
    pure3d::CompositeDrawable* drawable = (pure3d::CompositeDrawable*)
        store->vfunc_04(content::LoadInventory::DynamicCaster<pure3d::CompositeDrawable>(), drawableUid);
    bool clearFlag = false;

    if (type == 3 || type == 5 || type == 6 || type == 7 || type == 8)
    {
        Mesh* mesh = drawable->m_Mesh;
        for (int i = 0; i < mesh->GetNumPrimitives(); i++)
        {
            Primitive* prim = mesh->GetPrimitive(i);
            for (unsigned int j = 0; j < prim->GetNumShaders(); j++)
            {
                Shader* shader = prim->GetShader(j);
                if (type == 5)
                    shader->sub_00703300(0x22);
                else if (type == 6)
                {
                    int c = shader->vfunc_09()->m_Field14;
                    if (c == 2 || c == 3)
                        shader->sub_00703300(0x17);
                    else if (c == 1)
                        shader->sub_00703300(0x18);
                }
                else if (type == 7)
                {
                    int c = shader->vfunc_09()->m_Field14;
                    if (c == 1 && !(shader->vfunc_09()->m_Flags & 2))
                        shader->sub_00703300(0x19);
                }
                else if (shader->vfunc_09()->m_Kind == 0xC || shader->vfunc_09()->m_Kind == 0xD)
                {
                    shader->sub_00703300(0x21);
                    clearFlag = true;
                }
                else if (type == 8)
                    shader->sub_00703300(4);
                else
                {
                    shader->sub_00703300(0x21);
                    clearFlag = true;
                }
            }
        }
    }
    else
    {
        Mesh* mesh = drawable->m_Mesh;
        for (int i = 0; i < mesh->GetNumPrimitives(); i++)
        {
            Primitive* prim = mesh->GetPrimitive(i);
            for (unsigned int j = 0; j < prim->GetNumShaders(); j++)
            {
                Shader* shader = prim->GetShader(j);
                int kind = shader->vfunc_07();
                if (kind == 2 || kind == 4 || kind == 8)
                    shader->sub_00703300(1);
                else if (shader->vfunc_09()->m_Kind == 0xC || shader->vfunc_09()->m_Kind == 0xD)
                {
                    shader->sub_00703300(0x21);
                    clearFlag = true;
                }
                else if (shader->vfunc_09()->m_Kind == 3)
                    shader->sub_00703300(5);
                else if (shader->vfunc_09()->m_Kind == 4)
                    shader->sub_00703300(6);
                else if (shader->vfunc_09()->m_Kind == 8)
                    shader->sub_00703300(0x1D);
                else if (shader->vfunc_09()->m_Kind == 0xB)
                    shader->sub_00703300(3);
                else if (shader->vfunc_09()->m_Kind == 0xA)
                    shader->sub_00703300(0x25);
                else if (shader->vfunc_09()->m_Kind == 7)
                {
                    int c = shader->vfunc_09()->m_Field14;
                    if (c == 2 || c == 3)
                        shader->sub_00703300(0x15);
                    else
                        shader->sub_00703300(0x16);
                }
                else if (shader->vfunc_09()->m_Kind == 1)
                    shader->sub_00703300(0x1A);
                else if (shader->vfunc_09()->m_Kind == 0)
                {
                    if (shader->vfunc_09()->m_Flags & 2)
                    {
                        int c = shader->vfunc_09()->m_Field14;
                        if ((shader->vfunc_09()->m_Flags & 8) && c == 0)
                            shader->sub_00703300(0xD);
                        else if (shader->vfunc_09()->sub_00458AE0())
                        {
                            if (c == 2 || c == 3)
                                shader->sub_00703300(0xE);
                            else
                                shader->sub_00703300(0xC);
                        }
                        else
                            shader->sub_00703300(0xB);
                    }
                    else if (shader->vfunc_09()->sub_00458AE0())
                    {
                        int c = shader->vfunc_09()->m_Field14;
                        if (c == 2 || c == 3)
                            shader->sub_00703300(0xA);
                        else
                            shader->sub_00703300(8);
                    }
                    else
                        shader->sub_00703300(7);
                }
                else if (shader->vfunc_09()->m_Kind == 9)
                {
                    int c = shader->vfunc_09()->m_Field14;
                    if ((shader->vfunc_09()->m_Flags & 8) && c == 0)
                        shader->sub_00703300(0x11);
                    else if (shader->vfunc_09()->sub_00458AE0())
                    {
                        if (c == 2 || c == 3)
                            shader->sub_00703300(0x12);
                        else
                            shader->sub_00703300(0x10);
                    }
                    else
                        shader->sub_00703300(0xF);
                }
                else if (shader->vfunc_09()->m_Kind == 6)
                {
                    if (shader->vfunc_09()->m_Flags & 2)
                        shader->sub_00703300(0x14);
                    else
                        shader->sub_00703300(0x13);
                }
            }
        }
    }

    if (strstr(drawableName, "details_") == drawableName || strstr(drawableName, "cbvlitdecals_") == drawableName)
        renderable->m_Flags90 |= 2;
    else if (strstr(drawableName, "skyline_") == drawableName)
        renderable->m_Flags90 |= 4;
    else if (strstr(drawableName, "shells_") == drawableName || strstr(drawableName, "underwater_") == drawableName)
        renderable->m_Flags90 |= 8;
    else
    {
        if (strstr(drawableName, "low_LOD_") == drawableName)
            renderable->m_Flags90 |= 0x10;
        goto partsDone;
    }

    {
        Mesh* mesh = drawable->m_Mesh;
        int count = mesh->GetNumPrimitives();
        renderable->m_Parts = new Class_00458C60_and_00458CC0[count];
        renderable->m_PartFields = (int*)OperatorNew(count * 4);
        renderable->m_PartCount = count;
        for (int k = 0; k < count; k++)
        {
            renderable->m_Parts[k].sub_005DC6A0(renderable);
            renderable->m_Parts[k].sub_00458E50(mesh->GetPrimitive(k), 0);
            renderable->m_PartFields[k] = mesh->GetField04(k);
        }
    }
partsDone:

    if (drawable->m_Field08 == DAT_008113A8)
        DAT_008111D0->m_Registrar->sub_0046B5B0(renderable);
    renderable->sub_00474AC0(1);
    renderable->sub_00473E70(drawable, 0, 0);
    float distance = 0.0f;
    if (DAT_008111D0->sub_0041C110())
        distance = 3000.0f;
    renderable->sub_00473AA0(distance);
    if (clearFlag)
        renderable->m_Flags80 &= ~1;

    *object = renderable;
    *uid = sub_006DC230(name, 0);
}

}
