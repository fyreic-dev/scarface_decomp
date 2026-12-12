// bin: pc
// va: 0x00635500
// what: Calls 0x00639120 on the object 0x00636650 finds for the argument, when there is one.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_00635500_Res { void sub_00639120(); };
struct Class_00635500_Arg { Class_00635500_Res* sub_00636650(); };
void __cdecl sub_00635500(Class_00635500_Arg* a1)
{
    Class_00635500_Res* t = a1->sub_00636650();
    if (t)
        t->sub_00639120();
}
