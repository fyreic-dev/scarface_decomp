// t_e15: int member callee taking one int arg, direct return.
struct ClassE15 { int sub_e15(int a1); };
int __cdecl caller_e15(ClassE15* object, int argc, const char** argv)
{
    return object->sub_e15(argc);
}
