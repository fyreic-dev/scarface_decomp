// t_g2: unsigned free callee, named local.
extern "C" unsigned int __cdecl callee_g2();
unsigned int __cdecl caller_g2(int a1, int argc, const char** argv)
{
    unsigned int r = callee_g2();
    return r;
}
