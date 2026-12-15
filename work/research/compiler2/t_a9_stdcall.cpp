// t_a9: callee is __stdcall with no arguments.
extern "C" int __stdcall callee_a9();
int __cdecl caller_a9(int a1, int argc, const char** argv)
{
    return callee_a9();
}
