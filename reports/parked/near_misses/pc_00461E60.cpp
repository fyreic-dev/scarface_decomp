// bin: pc
// va: 0x00461E60
// PARKED at 49/56 bytes (/G7; 17 of 18 instructions in place), research swarm study "calls and jumps (T5)", 15
// December 2026, re-checked for this archive the same day. Projects a point through the camera object reached from
// 0x8111D0 (0x67DF60).
// Left: one store: the game stores the copy's y (`mov [esp+8],edx`) one instruction later, after the second pointer
// load.
// Exact difference (jumps whose targets only shift left out):
//   +0x23 game: (nothing)
//         ours: mov [esp+8],edx
//   +0x26 game: mov [esp+8],edx
//         ours: (nothing)
// Tried, do not repeat: (T5) the copy by copy constructor, assignment, field by field, a local for the camera or the
// middle object, an inline getter; `extern` global 45, file-local `static` 49 (the permuter's find); (T0) by-value
// inline helper, operator=, pointer/ref parameter; permuter 400 tries.
// what: Projects a point: copies it and has the camera object (+0x04 of +0x10 of the object at 0x8111D0) work out its screen position (0x67DF60) into the second argument.
// tool: claude (T5 swarm thread)

struct Vec3
{
    float x, y, z;

};

class Class_0067DF60
{
public:
    void sub_0067DF60(Vec3* point, Vec3* result);
};

struct Struct_008111D0_10
{
    char m_pad00[4];
    Class_0067DF60* m_Field04; // +0x04
};

struct Struct_008111D0
{
    char m_pad00[0x10];
    Struct_008111D0_10* m_Field10; // +0x10
};

static Struct_008111D0* DAT_008111D0;

void __cdecl sub_00461E60(Vec3* point, Vec3* result)
{
    Vec3 copy = *point;
    DAT_008111D0->m_Field10->m_Field04->sub_0067DF60(&copy, result);
}
