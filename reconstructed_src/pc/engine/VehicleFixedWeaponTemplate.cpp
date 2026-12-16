// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleFixedWeaponTemplate.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleFixedWeaponTemplate::vfunc_00 (0x0062B580, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleFixedWeaponTemplate::vfunc_00 (0x0062B580, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DAB4[];

class VehicleFixedWeaponTemplate
{
public:
    virtual void* vfunc_00();
};

void* VehicleFixedWeaponTemplate::vfunc_00()
{
    return DAT_0082DAB4;
}

// ============================================================================
// [VERIFIED] VehicleFixedWeaponTemplate::vfunc_32 (0x0062B5A0, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0062B5A0
// what: Makes one object: 0x164 bytes from the type's own allocator, built from the two arguments; 0 when
// what: there is no memory.
// tool: Claude Fable 5.2

// VehicleFixedWeaponTemplate::vfunc_32 (PC 0x0062B5A0, 103 bytes)
class Class_0060D310
{
public:
    Class_0060D310(int a1, int a2);
    char m_pad00[0x164];
};

class VehicleFixedWeaponTemplate
{
public:
    Class_0060D310* vfunc_32(int a1, int a2);
};

Class_0060D310* VehicleFixedWeaponTemplate::vfunc_32(int a1, int a2)
{
    return new Class_0060D310(a1, a2);
}

// ============================================================================
// [VERIFIED] VehicleFixedWeaponTemplate::vfunc_01 (0x0062BF70, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleFixedWeaponTemplate::vfunc_01 (0x0062BF70, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B590(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleFixedWeaponTemplate
{
public:
    virtual void vfunc_00();
    virtual VehicleFixedWeaponTemplate* vfunc_01(int a1);
};

VehicleFixedWeaponTemplate* VehicleFixedWeaponTemplate::vfunc_01(int a1)
{
    sub_0062B590();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleFixedWeaponTemplate::vfunc_31 (0x0062BF90, 442 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Caches an available matrix and, when a resource name is present, creates a configured resource object and links it to the owner.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0062BF90.cpp --va 0x0062BF90 --bin pc --match sub_0062BF90@Class_0062BF90
// bin: pc
// what: Caches an available matrix and, when a resource name is present, creates a configured resource object and links it to the owner.
// va: 0x0062BF90
// tool: gpt-6.2-sol
// how: read

struct Matrix {
    unsigned long data[16];
};

extern "C" Matrix DAT_007F1BF0;
extern "C" char DAT_0073BB04[], DAT_0073BB10[], DAT_0073BB24[], DAT_0072FC64[];

extern "C" void* __cdecl sub_0043CE00(unsigned int);
__forceinline void* __cdecl operator new(unsigned int size) {
    return sub_0043CE00(size);
}

struct Resource {
    char padding[0xd4];
    void* fieldD4;
};

extern "C" Resource* __cdecl sub_00444540(const char*, int);

struct MatrixSource {
    void sub_004CCF10(int, Matrix*);
};

struct Lookup {
    int sub_004D1850(void*, int);
    MatrixSource* sub_004D0900();
};

struct Class_0060D310 {
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10(int);
    virtual void slot14(int);
    char padding04[0x126];
    unsigned char flags;
    char padding12B[0x35];
    void* field160;

    Class_0060D310(const char*, int);
    void sub_0060D7D0(Resource*);
    void sub_004453D0(const char*, int, const void*);
};

struct Link {
    void* pointer;
    void sub_004BF5B0(void*);
};

struct LinkFields {
    Link child;
    void* owner;
    int field0C;
    Link parent;
};

struct Class_004DB640 {
    int field00;
    LinkFields links;
    Class_004DB640();
};

struct Owner {
    int sub_00636F10(int);
    void sub_00636F40(int, Class_0060D310*);
    void* sub_004D1690();
    void sub_00636590(Class_004DB640*);
};

struct Class_0062BF90 {
    char padding00[0x24];
    void* matrixKey;
    const char* resourceName;
    int field2C;
    int field30;
    unsigned char hasMatrix;
    Matrix matrix;
    void sub_0062BF90(Owner*);
};

void Class_0062BF90::sub_0062BF90(Owner* owner) {
    if (!owner)
        return;
    Lookup* lookup = reinterpret_cast<Lookup*>(reinterpret_cast<char*>(owner) + 0x48);
    if (!lookup)
        return;

    void* key = matrixKey;
    Matrix working = DAT_007F1BF0;
    if (key) {
        int index = lookup->sub_004D1850(key, 1);
        if (index >= 0) {
            MatrixSource* source = lookup->sub_004D0900();
            if (source) {
                source->sub_004CCF10(index, &working);
                hasMatrix = 1;
                matrix = working;
            }
        }
    }

    const char* name = resourceName;
    if (name && *name) {
        Resource* resource = sub_00444540(name, 0);
        Class_0060D310* object = new Class_0060D310(DAT_0072FC64, 13);
        object->flags |= 0x10;
        object->sub_0060D7D0(resource);
        object->sub_004453D0(DAT_0073BB04, 0, DAT_0073BB10);
        object->sub_004453D0(DAT_0073BB24, 0, resource->fieldD4);
        object->slot10(0);
        object->slot14(0);
        if (owner->sub_00636F10(2) == 0)
            owner->sub_00636F40(2, object);
        else
            owner->sub_00636F40(3, object);
        object->field160 = owner->sub_004D1690();
        Class_004DB640* node = new Class_004DB640;
        LinkFields* links = &node->links;
        links->child.sub_004BF5B0(object);
        links->owner = &field2C;
        links->parent.sub_004BF5B0(owner->sub_004D1690());
        owner->sub_00636590(node);
    }
}

