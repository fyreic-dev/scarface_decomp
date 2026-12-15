// t_h1: float callee, result widened into a double local, double caller.
extern "C" float __cdecl callee_h1();
double __cdecl caller_h1(int a1, int argc, const char** argv)
{
    double r = callee_h1();
    return r;
}
