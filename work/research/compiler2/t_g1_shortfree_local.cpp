// t_g1: short free callee, named local.
extern "C" short __cdecl callee_g1();
short __cdecl caller_g1(int a1, int argc, const char** argv)
{
    short r = callee_g1();
    return r;
}
