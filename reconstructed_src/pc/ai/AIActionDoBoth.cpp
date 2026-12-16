// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionDoBoth.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionDoBoth::vfunc_05 (0x0052B350, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably snaps a small signed level value to one of two fixed levels.
// ============================================================================
// bin: pc
// va: 0x0052B350
// what: Probably snaps a small signed level value to one of two fixed levels.
// tool: claude-haiku
class Class_0052B350 {
public:
    void sub_0052B350();
    char m_pad00[0x10];
    signed char m_Field10;
};

void Class_0052B350::sub_0052B350() {
    signed char rem = (signed char)(m_Field10 % 3);
    signed char t = (signed char)(rem + 3);
    int q = t / 3;
    m_Field10 = (signed char)(q * 3 + 1);
}

// ============================================================================
// [VERIFIED] AIActionDoBoth::vfunc_03 (0x0052B570, 477 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Polls two actions, records their statuses, calls a handler for zero results, and returns a combined status according to the mode.
// ============================================================================
// bin: pc
// va: 0x0052B570
// what: Polls two actions, records their statuses, calls a handler for zero results, and returns a combined status according to the mode.
// tool: antigravity:gemini-4-neon-high
// how: read

class AIAction {
public:
    void sub_00529510();
    int sub_00529520();
};

class Class_0052B570 {
public:
    char pad00[8];
    AIAction* m_action1;
    AIAction* m_action2;
    signed char m_state;
    char pad11[3];
    unsigned char m_mode;

    int sub_0052B570();
};

int Class_0052B570::sub_0052B570() {
    int result = 1;
    if (m_mode == 2) {
        result = m_action1->sub_00529520();
        if (result == 1 && m_state % 3 == 1) {
            AIAction* a2 = m_action2;
            int s2 = a2->sub_00529520();
            m_state = (signed char)((m_state / 3) * 3 + s2);
            if (s2 == 0) {
                a2->sub_00529510();
            }
        }
    } else if (m_mode == 0) {
        if (m_state / 3 == 1) {
            AIAction* a1 = m_action1;
            int s1 = a1->sub_00529520();
            m_state = (signed char)(s1 * 3 + m_state % 3);
            if (s1 == 0) {
                a1->sub_00529510();
            }
        }
        if (m_state % 3 == 1) {
            AIAction* a2 = m_action2;
            int s2 = a2->sub_00529520();
            m_state = (signed char)((m_state / 3) * 3 + s2);
            if (s2 == 0) {
                a2->sub_00529510();
            }
        }
        if (m_state / 3 == 2 || m_state % 3 == 2) {
            result = 2;
        } else if (m_state / 3 == 0 && m_state % 3 == 0) {
            result = 0;
        }
    } else {
        if (m_state / 3 == 1) {
            AIAction* a1 = m_action1;
            int s1 = a1->sub_00529520();
            m_state = (signed char)(s1 * 3 + m_state % 3);
            if (s1 == 0) {
                a1->sub_00529510();
            }
        }
        if (m_state % 3 == 1) {
            AIAction* a2 = m_action2;
            int s2 = a2->sub_00529520();
            m_state = (signed char)((m_state / 3) * 3 + s2);
            if (s2 == 0) {
                a2->sub_00529510();
            }
        }
        if (m_state / 3 == 2 && m_state % 3 == 2) {
            result = 2;
        } else if (m_state / 3 == 0 || m_state % 3 == 0) {
            result = 0;
        }
    }
    return result;
}

