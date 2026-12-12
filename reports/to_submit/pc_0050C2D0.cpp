// verify: python portal/verify.py reports/to_submit/pc_0050C2D0.cpp --va 0x0050C2D0 --bin pc --match '?sub_0050C2D0@'
// bin: pc
// va: 0x0050C2D0
// what: Returns the object the handle at +0x30 refers to, as a CharacterObject, or null.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class ScriptObject { public: virtual ~ScriptObject(); };
class CharacterObject : public ScriptObject { public: virtual ~CharacterObject(); };
extern "C" ScriptObject* __cdecl sub_00443A30(int handle, int flags);
template<class T> inline T* Lookup(int h) { ScriptObject* o = sub_00443A30(h, 0); return dynamic_cast<T*>(o); }
class Class_0050C2D0 { public: CharacterObject* sub_0050C2D0(); char pad[0x30]; int m_30; };
CharacterObject* Class_0050C2D0::sub_0050C2D0() { return Lookup<CharacterObject>(m_30); }
