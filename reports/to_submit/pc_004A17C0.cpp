// bin: pc
// va: 0x004A17C0
// what: Clears every bit in the completed-conversations bit set at +0x0C.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

#include <string.h>
struct Class_004A17C0_Bits { unsigned count; unsigned words[1]; };
class CompletedConversationsTracker {
public:
    virtual void vfunc_00();
    char pad[8];
    Class_004A17C0_Bits* m_0C;
};
void CompletedConversationsTracker::vfunc_00()
{
    Class_004A17C0_Bits* b = m_0C;
    unsigned n = (b->count + 31) >> 5;
    for (unsigned i = 0; i < n; i++) b->words[i] = 0;
}
