// t_a3: same as t_a2 but callee declared throw().
int __cdecl callee_a3() throw();
int __cdecl caller_a3(int a1, int argc, const char** argv)
{
    return callee_a3();
}
