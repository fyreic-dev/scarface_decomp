// bin: pc
// va: 0x006358B0
// what: Calls 0x00638FF0 on the object 0x00636650 finds for the argument, when there is one.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_006358B0_Res { void sub_00638FF0(); };
struct Class_00635500_Arg { Class_006358B0_Res* sub_00636650(); };
void __cdecl sub_006358B0(Class_00635500_Arg* a1)
{
    Class_006358B0_Res* t = a1->sub_00636650();
    if (t)
        t->sub_00638FF0();
}
