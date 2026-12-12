// bin: pc
// va: 0x00474640
// what: Copy-constructs n elements of 0x30 bytes from src into dst (through 0x00474050) and returns the end of dst.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_00474640_T { char b[0x30]; };
extern "C" void __cdecl sub_00474050(Class_00474640_T* dst, const Class_00474640_T* src);
Class_00474640_T* __cdecl sub_00474640(const Class_00474640_T* src, unsigned n, Class_00474640_T* dst) { for (; n; --n, ++src, ++dst) sub_00474050(dst, src); return dst; }
