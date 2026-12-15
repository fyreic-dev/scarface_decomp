// t_a8: callee is variadic extern "C".
extern "C" int __cdecl callee_a8(...);
int __cdecl caller_a8(int a1, int argc, const char** argv)
{
    return callee_a8();
}
