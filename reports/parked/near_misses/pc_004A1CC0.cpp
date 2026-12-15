// bin: pc
// va: 0x004A1CC0
// verify: --match '??1CharacterSoundPlayer@@'
// PARKED at 228/229 bytes (/G7; 78 of 78 instructions in place), research swarm study "destructors and constructors
// (T4)", 15 December 2026, re-checked for this archive the same day. CharacterSoundPlayer's destructor (frees its
// voice slot, releases its sound, unlinks itself).
// Left: one jump target: the game's `this == single.owner` path jumps to the slot's null test (`jmp +0x67`), ours
// threads past it (`jmp +0x6B`).
// Exact difference (only jump targets):
//   +0x38 game: jmp 0x67
//         ours: jmp 0x6b
// Tried, do not repeat: (T4) an inline FindSlot returning `&single`, a slot variable, the address as a parameter,
// `DAT + i`, a static const pointer, permuter 150; (T6) `int`/`unsigned` index, `__forceinline`, a result local, a
// pointer local for the main slot, `if (Slot* s = ...)`, an inline `Release(s)`, autosteer; (T0) while-loop, `e = 0`
// in the else, permuter 300. Needs `unsigned int i` and `__forceinline` for the rest.
// Next: see COMPILER_NOTES open puzzle: when cl threads a known-constant pointer past a null test (0x00498D20 closed
// with a result variable, this one did not).
// what: CharacterSoundPlayer's destructor: finds the voice slot this player owns (the single one, else one of two), frees it, releases its sound at +0x18, deletes its sequence at +0x1C, unlinks itself from the list of players, then runs SoundPlayerHandle's destructor.
// tool: Claude Opus 5.5

struct VoiceSlot                        // 0x4C bytes
{
    char m_pad00[0x30];
    void* m_Owner;                      // +0x30
    char m_pad34[0x18];
};

extern "C" VoiceSlot DAT_0081CC48;      // the single slot
extern "C" VoiceSlot DAT_0081CC98[2];   // the other two
extern "C" void* DAT_0081CC40;          // the last player in the list

void __cdecl sub_004A16A0(VoiceSlot* slot);
void __cdecl sub_004A1600(VoiceSlot* slot);
void __cdecl sub_004A5480(void* block);

__forceinline VoiceSlot* FindSlot(void* owner)
{
    if (owner == DAT_0081CC48.m_Owner)
        return &DAT_0081CC48;
    for (unsigned int i = 0; i < 2; i++) {
        if (owner == DAT_0081CC98[i].m_Owner)
            return &DAT_0081CC98[i];
    }
    return 0;
}

class Object
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();            // drops a reference
};

template <class T> inline void Release(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

class Class_004A5C70
{
public:
    ~Class_004A5C70();
    static void operator delete(void* block) { sub_004A5480(block); }
    char m_pad00[0x4];
};

namespace SoundManager {
class SoundPlayerHandle
{
public:
    virtual ~SoundPlayerHandle() {}
    SoundPlayerHandle* m_Prev;          // +0x04
    SoundPlayerHandle* m_Next;          // +0x08
};
}

class CharacterSoundPlayer : public SoundManager::SoundPlayerHandle
{
public:
    virtual ~CharacterSoundPlayer();
    char m_pad0C[0xC];
    Object* m_Field18;                  // +0x18
    Class_004A5C70* m_Field1C;          // +0x1C
};

CharacterSoundPlayer::~CharacterSoundPlayer()
{
    VoiceSlot* slot = FindSlot(this);
    if (slot) {
        sub_004A16A0(slot);
        sub_004A1600(slot);
    }
    Release(m_Field18);
    if (m_Field1C) {
        delete m_Field1C;
        m_Field1C = 0;
    }
    if (m_Prev)
        m_Prev->m_Next = m_Next;
    if (m_Next)
        m_Next->m_Prev = m_Prev;
    else
        DAT_0081CC40 = m_Prev;
    m_Prev = 0;
    m_Next = 0;
}
