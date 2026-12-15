// t_a7: callee is a static function defined above caller (noinline).
extern "C" int DAT_G7;
static __declspec(noinline) int callee_a7() { return DAT_G7 + 1; }
int __cdecl caller_a7(int a1, int argc, const char** argv)
{
    return callee_a7();
}
