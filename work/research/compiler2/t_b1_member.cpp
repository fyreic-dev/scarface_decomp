// t_b1: 0x15C6C0 shape baseline. float member callee, no args; __cdecl caller.
struct ClassB1 { float sub_b1(); };
float __cdecl caller_b1(ClassB1* object, int argc, const char** argv)
{
    return object->sub_b1();
}
