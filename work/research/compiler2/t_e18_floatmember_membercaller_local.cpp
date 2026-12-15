// t_e18: float member callee, member-function caller, named local.
struct ClassE18 { float sub_e18(); };
struct CallerE18 { float wrap(ClassE18* object); };
float CallerE18::wrap(ClassE18* object)
{
    float r = object->sub_e18();
    return r;
}
