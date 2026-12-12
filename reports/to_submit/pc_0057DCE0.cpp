// verify: python portal/verify.py reports/to_submit/pc_0057DCE0.cpp --va 0x0057DCE0 --bin pc --match '?sub_0057DCE0@'
// bin: pc
// va: 0x0057DCE0
// what: Creates a 0x14-byte 0x0057DA80 object for itself in heap 9 and passes it to 0x00571650.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

extern "C" void* __cdecl AllocateInHeap(unsigned int size, int heap);
inline void* operator new(unsigned int size, int heap) { return AllocateInHeap(size, heap); }
class Class_0057DCE0;
class Class_0057DA80 { public: Class_0057DA80(Class_0057DCE0* o); char pad[0x14]; };
class Class_0057DCE0 { public: void sub_0057DCE0(); void sub_00571650(Class_0057DA80* p); };
void Class_0057DCE0::sub_0057DCE0() { sub_00571650(new (9) Class_0057DA80(this)); }
