// bin: pc
// va: 0x005C23B0
// what: Passes the value given divided by one hundredth of the scale at +0x74 to virtual 14 of the object at +0x6C, and stores the value at +0x70.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_005C23B0_O { virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13();  virtual void vfunc_14(float f); };
class Class_005C23B0 { public: void sub_005C23B0(int v); char pad[0x6C]; Class_005C23B0_O* m_6C; int m_70; short m_74; };
void Class_005C23B0::sub_005C23B0(int v) { m_6C->vfunc_14(v / (m_74 * 0.01f)); m_70 = v; }
