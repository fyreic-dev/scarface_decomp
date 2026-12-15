// t_e3: A-shape with float free __cdecl callee, direct return.
extern "C" float __cdecl callee_e3();
float __cdecl caller_e3(int a1, int argc, const char** argv)
{
    return callee_e3();
}
