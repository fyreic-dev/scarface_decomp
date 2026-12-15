// t_g3: float __stdcall callee (ret 4), __stdcall caller (ret 4), named local.
extern "C" float __stdcall callee_g3(int a1);
float __stdcall caller_g3(int a1)
{
    float r = callee_g3(a1);
    return r;
}
