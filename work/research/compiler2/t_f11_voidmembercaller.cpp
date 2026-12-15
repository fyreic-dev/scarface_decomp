// t_f11: void member callee (0 args) as last statement of a member caller (ret 4).
struct ClassF11 { void sub_f11(); };
struct CallerF11 { void wrap(ClassF11* object, int a1); };
void CallerF11::wrap(ClassF11* object, int a1)
{
    object->sub_f11();
}
