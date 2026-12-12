// bin: pc
// va: 0x004989A0
// what: Reads a string: a length byte, then that many characters, then terminates it.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class MemStream { public: virtual void vfunc_00(); virtual bool vfunc_01(unsigned size, void* buf); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void vfunc_07(char* s); };
void MemStream::vfunc_07(char* s) { unsigned char len; vfunc_01(1, &len); vfunc_01(len, s); s[len] = 0; }
