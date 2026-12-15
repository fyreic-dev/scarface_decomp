// t_f10: float free callee (ret 0), __stdcall caller with one arg (ret 4), direct return.
extern "C" float __cdecl callee_f10();
float __stdcall caller_f10(int a1)
{
    return callee_f10();
}
