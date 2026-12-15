// t_g6: char free callee, named local.
extern "C" char __cdecl callee_g6();
char __cdecl caller_g6(int a1, int argc, const char** argv)
{
    char r = callee_g6();
    return r;
}
