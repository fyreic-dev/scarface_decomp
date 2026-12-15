// bin: pc
// va: 0x00442580
// PARKED at 110/122 bytes (/G6; 46 of 52 instructions in place), research swarm study "switches and loops (T8)", 15
// December 2026, re-checked for this archive the same day. GameSet: finds an object by name, depth first.
// Left: the game is /G7 (`add esi,1`) but keeps `name` in EBP and spills the count; /G7 here gives the count EBP and
// re-reads `name` (12/122), /G6 gives the game's registers (110/122) but `inc esi` and rotated scratch registers in
// the loop.
// Exact difference (jumps whose targets only shift left out):
//   +0x36 game: mov ecx,[edi+0x30]
//         ours: mov edx,[edi+0x30]
//   +0x40 game: movsx eax,si; mov edx,[ecx+eax*4]
//         ours: movsx ecx,si; mov eax,[edx+ecx*4]
//   +0x4D game: push edx
//         ours: push eax
//   (1 more place(s) like these)
// Tried, do not repeat: a local copy of the name, a `short count`, an inline GetMember(short); self = this (this
// pass): no change.
// what: Finds an object by name in a game set: first among its own entries, then in each member that is itself a game set (depth first).
// tool: claude-opus-5-5 (swarm2 T8)

class ScriptObject
{
public:
    virtual void vfunc_00();
};

extern "C" ScriptObject* __cdecl sub_00443A30(const char* name, int table);

class GameSet : public ScriptObject
{
public:
    ScriptObject* sub_00442580(const char* name);
    char m_pad04[0xC];
    int m_Table;               // +0x10
    char m_pad14[0x1C];
    ScriptObject** m_Members;  // +0x30
    char m_pad34[0x4];
    short m_Count;             // +0x38
};

ScriptObject* GameSet::sub_00442580(const char* name)
{
    if (name == 0)
        return 0;
    ScriptObject* found = sub_00443A30(name, m_Table);
    if (found == 0) {
        int count = m_Count;
        for (int i = 0; i < count; i++) {
            GameSet* set = dynamic_cast<GameSet*>(m_Members[(short)i]);
            if (set) {
                found = set->sub_00442580(name);
                if (found)
                    break;
            }
        }
    }
    return found;
}
