// t_f4: int member callee (0 args), member-function caller (ret 4), named local.
struct ClassF4 { int sub_f4(); };
struct CallerF4 { int wrap(ClassF4* object); };
int CallerF4::wrap(ClassF4* object)
{
    int r = object->sub_f4();
    return r;
}
