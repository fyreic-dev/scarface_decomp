// t_b5: same as t_b1 but result through a named local first.
struct ClassB5 { float sub_b5(); };
float __cdecl caller_b5(ClassB5* object, int argc, const char** argv)
{
    float r = object->sub_b5();
    return r;
}
