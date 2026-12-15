// bin: pc
// va: 0x00495F60
// PARKED at 108/123 bytes (/G7; 39 of 42 instructions in place), research swarm study "floats (T7)", 15 December
// 2026, re-checked for this archive the same day. Reads or sets a two-float value from text (mode 1 sscanf, mode 2
// two strings).
// Left: the game stores the second converted value into the temporary after loading the destination pointer and the
// first value (`mov eax,[eax]; push eax` and a later `fstp [esp+0x10]`); cl stores it at once.
// Exact difference (jumps whose targets only shift left out):
//   +0x37 game: (nothing)
//         ours: mov ecx,[eax]
//   +0x3B game: mov eax,[eax]; push eax
//         ours: push ecx
//   +0x4D game: (nothing)
//         ours: fstp dword ptr [esp+0x10]
//   (1 more place(s) like these)
// Tried, do not repeat: both string pointers read before the first call (59 -> 108); a temporary with a constructor,
// a user copy constructor or operator=, named locals, member stores, an inline Set: 12 spellings.
// what: Reads or sets a two-float value from text: mode 1 scans it from one string, mode 2 converts two strings, anything else reports an error.
// tool: claude-opus-5-5 (swarm2 T7), by hand

struct Vector2_00495F60
{
    float x, y;
    Vector2_00495F60() {}
    Vector2_00495F60(float a, float b) : x(a), y(b) {}

};

extern "C" int (__cdecl *DAT_0072F1C8)(const char*, const char*, ...);   // sscanf (import)
extern "C" char DAT_0073A808[];   // scan format
extern "C" char DAT_0073A7DC[];   // error text
extern "C" float __cdecl sub_004C0880(const char* text);
extern "C" void __cdecl sub_004918E0(const char* text);

void __cdecl sub_00495F60(Vector2_00495F60* a1, int a2, const char** a3)
{
    if (a2 == 1) {
        DAT_0072F1C8(a3[0], DAT_0073A808, &a1->x, &a1->y);
    } else if (a2 == 2) {
        const char* sx = a3[0];
        const char* sy = a3[1];
        float x = sub_004C0880(sx);
        *a1 = Vector2_00495F60(x, sub_004C0880(sy));
    } else {
        sub_004918E0(DAT_0073A7DC);
    }
}
