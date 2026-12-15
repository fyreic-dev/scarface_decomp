// t_f2: float virtual member callee, direct return (control for t_f1).
struct ClassF2 { virtual float sub_f2(); };
float __cdecl caller_f2(ClassF2* object, int argc, const char** argv)
{
    return object->sub_f2();
}
