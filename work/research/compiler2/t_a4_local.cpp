// t_a4: same as t_a1 but result goes through a named local.
extern "C" int __cdecl callee_a4();
int __cdecl caller_a4(int a1, int argc, const char** argv)
{
    int r = callee_a4();
    return r;
}
