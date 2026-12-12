// bin: pc
// va: 0x004BF770
// what: Returns the vector given, normalised.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

namespace math { struct Vector { float x, y, z; float NormalizeSafe(); }; }
math::Vector __cdecl sub_004BF770(math::Vector v) { v.NormalizeSafe(); return v; }
