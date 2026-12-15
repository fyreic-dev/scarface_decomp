// t_f8: bool free callee, bool caller, named local.
extern "C" bool __cdecl callee_f8();
bool __cdecl caller_f8(int a1, int argc, const char** argv)
{
    bool r = callee_f8();
    return r;
}
