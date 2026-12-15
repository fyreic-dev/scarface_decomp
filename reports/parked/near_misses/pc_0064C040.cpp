// bin: pc
// va: 0x0064C040
// PARKED at 146/152 bytes (/G7; 49 of 55 instructions in place), research swarm study "floats (T7)", 15 December
// 2026, re-checked for this archive the same day. A sort comparator by view-space depth (nearer first).
// Left: the registers of the second of two identical `view->vfunc_15(&e->m4C, &v)->sub_006610F0()` calls: the game
// uses EAX for the vtable and EDX/ECX for the addresses, cl EDX/EAX both times.
// Exact difference (jumps whose targets only shift left out):
//   +0x20 game: mov eax,[esi]; lea edx,[esp+0xc]; push edx
//         ours: mov edx,[esi]; lea eax,[esp+0xc]; push eax
//   +0x2D game: call dword ptr [eax+0x3c]
//         ours: call dword ptr [edx+0x3c]
//   +0x39 game: lea ecx,[esp+0x18]; push ecx
//         ours: lea eax,[esp+0x18]; push eax
// Tried, do not repeat: 6 spellings and 150 permuter tries.
// what: A sort comparator: orders two objects by the depth of their positions in view space (nearer first), equal within 0.0001.
// tool: claude-opus-5-5 (swarm2 T7), by hand

inline float Abs(float value)
{
    *(int*)&value &= 0x7FFFFFFF;
    return value;
}

struct Vector_0064C040
{
    float x, y, z;
    void sub_006610F0();
};

struct Entity_0064C040 { char m_pad00[0x4C]; Vector_0064C040 m_Field4C; };

struct View_0064C040
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14();
    virtual Vector_0064C040* vfunc_15(const Vector_0064C040* a1, Vector_0064C040* a2);
};

struct Scene_0064C040 { char m_pad00[0x18]; View_0064C040* m_Field18; };

class Manager_0064C040
{
public:
    Scene_0064C040* sub_004979A0();
};

extern "C" Manager_0064C040* DAT_00831690;

int __cdecl sub_0064C040(const void* a1, const void* a2)
{
    Entity_0064C040* ea = *(Entity_0064C040**)a1;
    Entity_0064C040* eb = *(Entity_0064C040**)a2;
    View_0064C040* view = DAT_00831690->sub_004979A0()->m_Field18;
    Vector_0064C040 va, vb;
    view->vfunc_15(&ea->m_Field4C, &va)->sub_006610F0();
    view->vfunc_15(&eb->m_Field4C, &vb)->sub_006610F0();
    if (Abs(va.z - vb.z) <= 0.0001f) return 0;
    if (va.z < vb.z) return 1;
    return -1;
}
