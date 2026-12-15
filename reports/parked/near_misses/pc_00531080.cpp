// bin: pc
// va: 0x00531080
// PARKED at 51/120 bytes (/G7; 48 of 51 instructions in place; 111 bytes built), research swarm study "calls and
// jumps (T5)", 15 December 2026, re-checked for this archive the same day. Class_00531080: is the id in the list,
// else may it be added (0x530CB0).
// Left: the game computes the list size twice (`mov edx,[ecx+0x30]; sub edx,[ecx+0x2c]; sar edx,2` again after the
// loop); ours reuses the loop's count (9 bytes shorter, so everything after shifts).
// Exact difference (jumps whose targets only shift left out):
//   +0x2E game: mov edx,[ecx+0x30]; sub edx,[ecx+0x2c]; sar edx,2
//         ours: (nothing)
//   (5 jump(s) whose targets only shift)
// Tried, do not repeat: a local count, the size in the loop condition, permuter 500 tries; the inline Contains with
// `bool found` and the named id local are right; self = this (this pass): no change.
// what: Returns true when the id at +0x10 of a1 is already in the list at +0x2C; otherwise, if the list has room (+0x20), the limit at +0x24 allows it and the time has come (+0x1C against 0x80AC04's +0x2C), returns 0x530CB0(a1 + 100, 24.0); false otherwise.
// tool: claude (T5 swarm thread)

extern "C" char* DAT_0080AC04;

struct Struct_00531080_Arg { char pad[0x10]; int m_Field10; };

class Class_00531080
{
public:
    char pad[0x1C];
    int m_Field1C;
    unsigned int m_Field20;
    unsigned int m_Field24;
    bool m_Field28;
    int* m_Field2C;
    int* m_Field30;
    bool sub_00530CB0(void* a1, float a2);
    bool sub_00531080(Struct_00531080_Arg* a1, int a2);
    bool Contains(int id)
    {
        bool found = false;
        for (int i = 0; i < m_Field30 - m_Field2C; i++) {
            if (m_Field2C[i] == id) {
                found = true;
                break;
            }
        }
        return found;
    }

};

bool Class_00531080::sub_00531080(Struct_00531080_Arg* a1, int a2)
{
    bool result = false;
    int id = a1->m_Field10;
    if (Contains(id))
        return true;
    if ((unsigned int)(m_Field30 - m_Field2C) < m_Field20
        && (!m_Field28 || *(unsigned int*)(DAT_0080AC04 + 0x28) < m_Field24)) {
        result = false;
        if (*(int*)(DAT_0080AC04 + 0x2C) - m_Field1C >= 0)
            result = sub_00530CB0((char*)a1 + 100, 24.0f);
    }
    return result;
}
