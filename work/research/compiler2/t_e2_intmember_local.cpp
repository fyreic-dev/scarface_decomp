// t_e2: B-shape with int member callee, named local.
struct ClassE2 { int sub_e2(); };
int __cdecl caller_e2(ClassE2* object, int argc, const char** argv)
{
    int r = object->sub_e2();
    return r;
}
