// t_e11: A-shape pointer-return free callee, direct return.
extern "C" int* __cdecl callee_e11();
int* __cdecl caller_e11(int a1, int argc, const char** argv)
{
    return callee_e11();
}
