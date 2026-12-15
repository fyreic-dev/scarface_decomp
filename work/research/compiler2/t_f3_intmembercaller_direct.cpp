// t_f3: int member callee (0 args), member-function caller (ret 4), direct return.
struct ClassF3 { int sub_f3(); };
struct CallerF3 { int wrap(ClassF3* object); };
int CallerF3::wrap(ClassF3* object)
{
    return object->sub_f3();
}
