// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SaveGameObject.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SaveGameObject::vfunc_00 (0x00484DF0, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00484DF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00484DF0.cpp --va 0x00484DF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SaveGameObject@@|vfunc_00@SaveGameObject@' --size 64

// unit: same source as xb 0x000C6FA0 (SaveGameObject::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// SaveGameObject::vfunc_00 (0x000C6FA0, 65 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C {
    void sub_004C0290();
};

struct Object {
    void sub_0043C710(int);
    void sub_0043C730();
};

extern "C" int DAT_007C198C;
extern "C" void __cdecl sub_0043CE70(int);

class SaveGameObject {
  public:
    virtual void vfunc_00();
    char m_pad04[0x8];
    Field0C m_Field0C; // +0x0C
    char m_pad0D[0xF];
    int m_Field1C; // +0x1C
};

void SaveGameObject::vfunc_00() {
    int scratch;

    if (m_Field1C) {
        ((Object *)(int)(&scratch))->sub_0043C710(DAT_007C198C);
        sub_0043CE70(m_Field1C);
        m_Field1C = 0;
        ((Object *)(int)(&scratch))->sub_0043C730();
    }
    m_Field0C.sub_004C0290();
}

// ============================================================================
// [VERIFIED] SaveGameObject::vfunc_00 (0x00485990, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// SaveGameObject::vfunc_00 (0x00485990, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00811E10[];

class SaveGameObject
{
public:
    virtual void* vfunc_00();
};

void* SaveGameObject::vfunc_00()
{
    return DAT_00811E10;
}

// ============================================================================
// [VERIFIED] SaveGameObject::vfunc_01 (0x00485A60, 313 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads the save table back from a buffer: the count, the table, then each entry's text, set on its object by a script line.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00485A60.cpp --va 0x00485A60 --bin pc --match 'vfunc_01@SaveGameObject' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00485A60
// what: Reads the save table back from a buffer: the count, the table, then each entry's text, set on its object by a script line.
// how: twin
// unit: same source as xb 0x000C7BA0 (xb_000C7BA0): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

// game-side report (shared, WO8): the same callee as pure3d's, sub_006DED30(message, file, line), pushed line
// first; true when the debugger should stop. The assert form passes its condition's text (0x0C7010: "NULL != pHandler"). Braced breakpoint per founder ruling Q132.
#ifndef NULL
#define NULL 0
#endif
extern "C" bool __cdecl sub_006DED30(const char* message, const char* file, int line);
#define GAMEASSERT(cond, file, line) do { if (!(cond) && sub_006DED30(#cond, (file), (line))) { __asm { int 3 } } } while (0)
#define GAMEREPORT(msg, file, line) do { if (sub_006DED30((msg), (file), (line))) { __asm { int 3 } } } while (0)
#define GAMEASSERTMSG(cond, msg, file, line) do { if (!(cond) && sub_006DED30((msg), (file), (line))) { __asm { int 3 } } } while (0)
#define SAVEGAMEOBJECT_CPP "\\scarface\\code\\engine\\savegame\\SaveGameObject.cpp"

extern "C" void* memcpy(void* dst, const void* src, unsigned int size);
#pragma intrinsic(memcpy)

// An object that can be saved (no type information here).
struct Class_0002ABF0
{
    int m_Field00;               // +0x00
    int m_Key;                   // +0x04
};

// Builds a text from a format (0x9A2B0) and runs a script line (0x702E0).
extern "C" const char* __cdecl sub_004C0D70(const char* format, ...);
extern "C" void __cdecl sub_004922D0(const char* script, int a2, int a3, int a4, int a5);

// The text of a save value (0x2ABF0).
extern "C" const char* __cdecl sub_0002ABF0(Class_0002ABF0* object);

// SaveGameObject and its bases, by the game's run-time type information: GameSetObject at +0x00 (0x30 bytes),
// SaveGameHandler at +0x30 (its own three-slot vtable), 0x54 bytes in all. Shared by the SaveGameObject.cpp files.
class GameSetObject
{
public:
    virtual void GameSetObject_vfunc_00();   // named apart from SaveGameHandler's slot 0, which the code calls
    char m_pad04[0x0C];
    int m_Field10;                   // +0x10
    char m_pad14[0x1C];
};

class SaveGameHandler
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(char* buffer);   // reads the saved table back
    virtual void vfunc_02(char* buffer);   // writes the table out
    int m_Field04;                   // +0x34 of SaveGameObject
    int m_Field08;                   // +0x38
};

class SaveGameObject : public GameSetObject, public SaveGameHandler
{
public:
    // One row of the save table: 0x11 bytes.
    struct Entry
    {
        char m_Name[0x10];           // +0x00
        signed char m_Length;        // +0x10
    };

    // The collected objects: a growing array (16 bytes; its constructor is 0x997E0).
    struct List
    {
        void sub_000999A0();         // frees the array
        void sub_00099880(short capacity);   // makes room
        Class_0002ABF0** m_Items;    // +0x00
        int m_Heap;                  // +0x04: the heap it allocates from (-1: the current one)
        short m_Count;               // +0x08
        short m_Capacity;            // +0x0A
        short m_Grow;                // +0x0C
        short m_Field0E;             // +0x0E
    };

    virtual void vfunc_01(char* buffer);
    virtual void vfunc_02(char* buffer);
    bool sub_0002C6B0(List* list);   // collects the objects to save
    bool sub_000C8790(bool collect);

    List m_List;                     // +0x3C
    Entry* m_Table;                  // +0x4C: 0x15E rows
    int m_Count;                     // +0x50
};

void SaveGameObject::vfunc_01(char* buffer)
{
    GAMEASSERTMSG(m_Table != NULL, "SAVE TABLE IS NULL", SAVEGAMEOBJECT_CPP, 0xC4);
    m_Count = *(int*)buffer;
    buffer += 4;
    memcpy(m_Table, buffer, 0x15E * sizeof(Entry));
    buffer += 0x15E * sizeof(Entry);
    GAMEASSERTMSG(m_Count < 0x15E, "INVALID BUFFER COUNT: INCREASE!!!", SAVEGAMEOBJECT_CPP, 0xD4);
    for (int i = 0; i < m_Count; i++)
    {
        int length = m_Table[i].m_Length;
        GAMEASSERTMSG(length > 0 && length < 0x20, "OFFSET ISSUES?", SAVEGAMEOBJECT_CPP, 0xD8);
        char text[0x20];
        int id = m_Field10;
        memcpy(text, buffer, length);
        text[length] = 0;
        sub_004922D0(sub_004C0D70("SGS_SetData( %i, \"%s\", \"%s\" );", id, m_Table[i].m_Name, text), 0, 0, 0, -1);
        buffer += 0x20;
    }
}

// ============================================================================
// [VERIFIED] SaveGameObject::vfunc_01 (0x004864A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SaveGameObject::vfunc_01 (0x004864A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004859A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class SaveGameObject
{
public:
    virtual void vfunc_00();
    virtual SaveGameObject* vfunc_01(int a1);
};

SaveGameObject* SaveGameObject::vfunc_01(int a1)
{
    sub_004859A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] SaveGameObject::vfunc_02 (0x004864C0, 316 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes the save table into a buffer: the count, the whole table, then each entry's data string in a 32-byte slot; then slot 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004864C0.cpp --va 0x004864C0 --bin pc --match 'vfunc_02@SaveGameObject' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004864C0
// what: Writes the save table into a buffer: the count, the whole table, then each entry's data string in a 32-byte slot; then slot 0.
// how: twin
// unit: same source as xb 0x000C8650 (xb_000C8650): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

// game-side report (shared, WO8): the same callee as pure3d's, sub_006DED30(message, file, line), pushed line
// first; true when the debugger should stop. The assert form passes its condition's text (0x0C7010: "NULL != pHandler"). Braced breakpoint per founder ruling Q132.
#ifndef NULL
#define NULL 0
#endif
extern "C" bool __cdecl sub_006DED30(const char* message, const char* file, int line);
#define GAMEASSERT(cond, file, line) do { if (!(cond) && sub_006DED30(#cond, (file), (line))) { __asm { int 3 } } } while (0)
#define GAMEREPORT(msg, file, line) do { if (sub_006DED30((msg), (file), (line))) { __asm { int 3 } } } while (0)
#define GAMEASSERTMSG(cond, msg, file, line) do { if (!(cond) && sub_006DED30((msg), (file), (line))) { __asm { int 3 } } } while (0)
#define SAVEGAMEOBJECT_CPP "\\scarface\\code\\engine\\savegame\\SaveGameObject.cpp"

extern "C" void* memcpy(void* dst, const void* src, unsigned int size);
extern "C" unsigned int strlen(const char* s);
#pragma intrinsic(memcpy, strlen)

// An object that can be saved (no type information here).
struct Class_00443950
{
    int m_Field00;               // +0x00
    int m_Key;                   // +0x04
};

// The text of a save value (0x2ABF0).
extern "C" const char* __cdecl sub_00443950(Class_00443950* object);

// SaveGameObject and its bases, by the game's run-time type information: GameSetObject at +0x00 (0x30 bytes),
// SaveGameHandler at +0x30 (its own three-slot vtable), 0x54 bytes in all. Shared by the SaveGameObject.cpp files.
class GameSetObject
{
public:
    virtual void GameSetObject_vfunc_00();   // named apart from SaveGameHandler's slot 0, which the code calls
    char m_pad04[0x0C];
    int m_Field10;                   // +0x10
    char m_pad14[0x1C];
};

class SaveGameHandler
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(char* buffer);   // reads the saved table back
    virtual void vfunc_02(char* buffer);   // writes the table out
    int m_Field04;                   // +0x34 of SaveGameObject
    int m_Field08;                   // +0x38
};

class SaveGameObject : public GameSetObject, public SaveGameHandler
{
public:
    // One row of the save table: 0x11 bytes.
    struct Entry
    {
        char m_Name[0x10];           // +0x00
        signed char m_Length;        // +0x10
    };

    // The collected objects: a growing array (16 bytes; its constructor is 0x997E0).
    struct List
    {
        void sub_000999A0();         // frees the array
        void sub_00099880(short capacity);   // makes room
        Class_00443950** m_Items;    // +0x00
        int m_Heap;                  // +0x04: the heap it allocates from (-1: the current one)
        short m_Count;               // +0x08
        short m_Capacity;            // +0x0A
        short m_Grow;                // +0x0C
        short m_Field0E;             // +0x0E
    };

    virtual void vfunc_01(char* buffer);
    virtual void vfunc_02(char* buffer);
    bool sub_0002C6B0(List* list);   // collects the objects to save
    bool sub_000C8790(bool collect);

    List m_List;                     // +0x3C
    Entry* m_Table;                  // +0x4C: 0x15E rows
    int m_Count;                     // +0x50
};

void SaveGameObject::vfunc_02(char* buffer)
{
    GAMEASSERTMSG(m_Table != NULL, "SAVE TABLE IS NULL", SAVEGAMEOBJECT_CPP, 0xF8);
    GAMEASSERTMSG(m_Count < 0x15E, "INVALID BUFFER COUNT: INCREASE!!!", SAVEGAMEOBJECT_CPP, 0xF9);
    *(int*)buffer = m_Count;
    buffer += 4;
    memcpy(buffer, m_Table, 0x15E * sizeof(Entry));
    buffer += 0x15E * sizeof(Entry);
    char* cursor = buffer;
    for (int i = 0; i < m_Count; i++)
    {
        int length = m_Table[i].m_Length;
        GAMEASSERTMSG(length > 0 && length < 0x20, "OFFSET ISSUES?", SAVEGAMEOBJECT_CPP, 0x10B);
        if (length > 0)
        {
            const char* data = sub_00443950(m_List.m_Items[(short)i]);
            int dataLength = strlen(data);
            GAMEASSERTMSG(dataLength > 0 && dataLength < 0x20, "DATA LENGTH EXCEEDS BOUNDS", SAVEGAMEOBJECT_CPP, 0x114);
            memcpy(cursor, data, length);
            cursor += 0x20;
        }
    }
    vfunc_00();
}

