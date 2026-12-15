// t_a6: callee body defined above caller (extern "C", noinline).
extern "C" int DAT_G6;
extern "C" __declspec(noinline) int callee_a6() { return DAT_G6 + 1; }
int __cdecl caller_a6(int a1, int argc, const char** argv)
{
    return callee_a6();
}
