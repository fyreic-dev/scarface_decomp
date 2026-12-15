// t_a5: callee body defined above caller in same file (C++ linkage, noinline).
extern "C" int DAT_G5;
__declspec(noinline) int callee_a5() { return DAT_G5 + 1; }
int __cdecl caller_a5(int a1, int argc, const char** argv)
{
    return callee_a5();
}
