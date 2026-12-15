// t_e12: A-shape pointer-return free callee, named local.
extern "C" int* __cdecl callee_e12();
int* __cdecl caller_e12(int a1, int argc, const char** argv)
{
    int* r = callee_e12();
    return r;
}
