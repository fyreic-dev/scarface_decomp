// t_f9: __int64 free callee, named local.
extern "C" __int64 __cdecl callee_f9();
__int64 __cdecl caller_f9(int a1, int argc, const char** argv)
{
    __int64 r = callee_f9();
    return r;
}
