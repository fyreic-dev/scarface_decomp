// t_e7: B-shape with double member callee, named local.
struct ClassE7 { double sub_e7(); };
double __cdecl caller_e7(ClassE7* object, int argc, const char** argv)
{
    double r = object->sub_e7();
    return r;
}
