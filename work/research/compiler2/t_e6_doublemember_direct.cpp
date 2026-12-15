// t_e6: B-shape with double member callee, direct return.
struct ClassE6 { double sub_e6(); };
double __cdecl caller_e6(ClassE6* object, int argc, const char** argv)
{
    return object->sub_e6();
}
