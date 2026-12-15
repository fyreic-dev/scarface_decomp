// t_e14: float member callee taking one int arg, named local.
struct ClassE14 { float sub_e14(int a1); };
float __cdecl caller_e14(ClassE14* object, int argc, const char** argv)
{
    float r = object->sub_e14(argc);
    return r;
}
