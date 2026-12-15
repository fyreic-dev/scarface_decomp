// bin: pc
// va: 0x005BF240
// PARKED at 375/402 bytes (/G7; 131 of 133 instructions in place), research swarm study "calls and jumps (T5)", 15
// December 2026, re-checked for this archive the same day. Steps a three-state sequence by the state at +0xF4.
// Left: 16 bytes at +0x104: the game loads `this` for 0x5DC0F0 (`mov ecx,[esi+0x138]`) after its arguments and zeroes
// the loop counter before them; ours hoists `mov ecx` to just after the 0x4C05C0 call and puts `xor edi,edi` after
// the pushes.
// Exact difference (jumps whose targets only shift left out):
//   +0x104 game: (nothing)
//          ours: mov ecx,[esi+0x138]
//   +0x10F game: xor edi,edi
//          ours: (nothing)
//   +0x117 game: mov ecx,[esi+0x138]
//          ours: (nothing)
//   (1 more place(s) like these; 1 jump(s) whose targets only shift)
// Tried, do not repeat: the counter and pointer declared in four orders, at the top of the function, the call through
// an inline member, `i - 1` as the argument, the setting split into a local, permuter 300 tries; self = this (this
// pass): no change.
// what: Steps a three-state sequence by the state at +0xF4. State 2: refreshes the time at +0xF8 and moves on (0x5BE640) or ends (0x5BE6D0), clamping +0xFC to +0x100. State 1: 0x5BDF80(+0x104), then reports the 0x74CB68 event to +0xEC if the flag at +0xF0 is on. State 0: starts the timer, tells +0xD0, and when the 0x752294 setting is on sets up the five slots of the +0x13C table by name, then ends with 0x5BE6D0(1).
// tool: claude (T5 swarm thread)

class Class_004182B0
{
public:
    Class_004182B0(const char* text);
    unsigned int m_Field00;
};

struct Struct_0049B020;

struct Object_00703300
{
    void sub_00703300();
    void sub_005DC6A0();
};

class Class_005DBF80
{
public:
    Object_00703300* sub_005DBF80(int index, int kind);
};

class Class_005DC0F0
{
public:
    void sub_005DC0F0(Class_005DBF80* table, int a2);
};

struct Object_005BF240
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int time);
};

extern "C" char DAT_0074CB68[];
extern "C" char DAT_00752294[];
extern "C" char DAT_0075243C[];
extern "C" char DAT_00752418[];
extern "C" int (__cdecl *DAT_0072F1F0)(const char*);
extern "C" int __cdecl sub_00431600(void);
extern "C" bool __cdecl sub_004318E0(void);
extern "C" int __cdecl sub_00431630(int a1);
extern "C" const char* __cdecl sub_004922D0(const char* name, int a2, int a3, int a4, int a5);
extern "C" bool __cdecl sub_004C05C0(const char* name);
extern "C" const char* __cdecl sub_00491A70(const char* format, int index);
extern "C" int __cdecl sub_0049AF50(Struct_0049B020* object, const Class_004182B0& name, bool value);
extern "C" bool __cdecl sub_0049B020(Struct_0049B020* object);

class Class_005BF240
{
public:
    void sub_005BF240();
    void sub_005BE640();
    void sub_005BE6D0(int a1);
    void sub_005BDF80(int index);
    void sub_005BDF00(int a1);
    char m_pad00[0xD0];
    Object_005BF240* m_FieldD0; // +0xD0
    char m_padD4[0x18];
    Struct_0049B020* m_FieldEC; // +0xEC
    bool m_FieldF0; // +0xF0
    int m_FieldF4; // +0xF4
    int m_FieldF8; // +0xF8
    int m_FieldFC; // +0xFC
    int m_Field100; // +0x100
    int m_Field104; // +0x104
    char m_pad108[0x30];
    Class_005DC0F0* m_Field138; // +0x138
    Class_005DBF80* m_Field13C; // +0x13C
};

void Class_005BF240::sub_005BF240()
{
    switch (m_FieldF4) {
    case 0: {
        sub_00431630(-m_FieldFC);
        m_FieldF8 = sub_00431600();
        m_FieldD0->vfunc_03(m_FieldF8);
        bool on = sub_004C05C0(sub_004922D0(DAT_00752294, 0, 0, 0, -1));
        int (__cdecl *toKind)(const char*) = DAT_0072F1F0;
        int i = 0;
        m_Field138->sub_005DC0F0(m_Field13C, -1);
        for (; i < 5; i++) {
            if (on) {
                m_Field13C->sub_005DBF80(i, toKind(sub_00491A70(DAT_0075243C, i)))->sub_00703300();
                m_Field13C->sub_005DBF80(i, toKind(sub_00491A70(DAT_00752418, i)))->sub_005DC6A0();
            }
            sub_005BDF00(i);
        }
        sub_005BE6D0(1);
        break;
    }
    case 1:
        sub_005BDF80(m_Field104);
        if (m_FieldF0)
            sub_0049AF50(m_FieldEC, Class_004182B0(DAT_0074CB68), sub_0049B020(m_FieldEC));
        break;
    case 2:
        m_FieldF8 = sub_00431600();
        if (sub_004318E0())
            sub_005BE640();
        else if (m_FieldF8 < m_FieldFC) {
            if (m_FieldF8 < m_Field100)
                sub_005BE640();
            else {
                m_FieldFC = m_Field100;
                sub_005BE6D0(0);
            }
        } else
            sub_005BE6D0(0);
        break;
    }
}
