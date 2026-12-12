// bin: pc
// va: 0x004DCDC0
// what: Sets the flag at +0x0C to the value given when the word at +0x08 is non-zero, otherwise clears it.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004DCDC0 {
public:
    void sub_004DCDC0(bool value);
    char pad[8];
    int m_08;
    bool m_0C;
};
void Class_004DCDC0::sub_004DCDC0(bool value) { m_0C = m_08 ? value : false; }
