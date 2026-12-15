// t_e4: A-shape with float free __cdecl callee, named local.
extern "C" float __cdecl callee_e4();
float __cdecl caller_e4(int a1, int argc, const char** argv)
{
    float r = callee_e4();
    return r;
}
