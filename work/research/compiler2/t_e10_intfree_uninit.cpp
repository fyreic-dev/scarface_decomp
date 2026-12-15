// t_e10: A-shape int free callee, uninitialised local assigned separately.
extern "C" int __cdecl callee_e10();
int __cdecl caller_e10(int a1, int argc, const char** argv)
{
    int r;
    r = callee_e10();
    return r;
}
