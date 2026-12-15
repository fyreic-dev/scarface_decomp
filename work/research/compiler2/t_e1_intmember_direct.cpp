// t_e1: B-shape with int member callee, direct return.
struct ClassE1 { int sub_e1(); };
int __cdecl caller_e1(ClassE1* object, int argc, const char** argv)
{
    return object->sub_e1();
}
