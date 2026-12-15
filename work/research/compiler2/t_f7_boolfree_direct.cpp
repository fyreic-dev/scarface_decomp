// t_f7: bool free callee, bool caller, direct return.
extern "C" bool __cdecl callee_f7();
bool __cdecl caller_f7(int a1, int argc, const char** argv)
{
    return callee_f7();
}
