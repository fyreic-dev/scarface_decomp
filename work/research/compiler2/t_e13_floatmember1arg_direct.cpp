// t_e13: float member callee taking one int arg, direct return.
struct ClassE13 { float sub_e13(int a1); };
float __cdecl caller_e13(ClassE13* object, int argc, const char** argv)
{
    return object->sub_e13(argc);
}
