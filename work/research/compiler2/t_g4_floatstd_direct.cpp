// t_g4: float __stdcall callee (ret 4), __stdcall caller (ret 4), direct return.
extern "C" float __stdcall callee_g4(int a1);
float __stdcall caller_g4(int a1)
{
    return callee_g4(a1);
}
