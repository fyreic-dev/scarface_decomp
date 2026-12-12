// bin: pc
// va: 0x00584120
// what: Runs the step for the current stage at +8: 0 runs 0x005827B0 then 0x00582930, 1 runs 0x00583660, 4 runs 0x00582930.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_00584120 { public: void sub_00584120(); void sub_005827B0(); void sub_00582930(); void sub_00583660(); int m_00, m_04, m_08; };
void Class_00584120::sub_00584120() { switch (m_08) { case 0: sub_005827B0(); case 4: sub_00582930(); break; case 1: sub_00583660(); break; } }
