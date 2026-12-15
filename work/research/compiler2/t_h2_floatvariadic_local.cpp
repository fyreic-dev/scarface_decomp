// t_h2: float variadic free callee, named local.
extern "C" float __cdecl callee_h2(...);
float __cdecl caller_h2(int a1, int argc, const char** argv)
{
    float r = callee_h2();
    return r;
}
