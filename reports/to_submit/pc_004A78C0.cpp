// bin: pc
// va: 0x004A78C0
// what: Copy-constructs n elements of 0xC bytes from src into dst (through 0x004A7870) and returns the end of dst.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004A78C0_T { char b[0xC]; };
extern "C" void __cdecl sub_004A7870(Class_004A78C0_T* dst, const Class_004A78C0_T* src);
Class_004A78C0_T* __cdecl sub_004A78C0(const Class_004A78C0_T* src, unsigned n, Class_004A78C0_T* dst) { for (; n; --n, ++src, ++dst) sub_004A7870(dst, src); return dst; }
