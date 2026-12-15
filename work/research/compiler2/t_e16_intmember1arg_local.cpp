// t_e16: int member callee taking one int arg, named local.
struct ClassE16 { int sub_e16(int a1); };
int __cdecl caller_e16(ClassE16* object, int argc, const char** argv)
{
    int r = object->sub_e16(argc);
    return r;
}
