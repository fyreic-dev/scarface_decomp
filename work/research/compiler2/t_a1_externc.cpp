// t_a1: 0x98BE0 shape baseline. extern "C" callee, return-position call.
extern "C" int __cdecl callee_a1();
int __cdecl caller_a1(int a1, int argc, const char** argv)
{
    return callee_a1();
}
