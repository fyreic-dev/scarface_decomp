// t_a2: same as t_a1 but callee has C++ linkage (may throw under /EHsc).
int __cdecl callee_a2();
int __cdecl caller_a2(int a1, int argc, const char** argv)
{
    return callee_a2();
}
