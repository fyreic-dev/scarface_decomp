// t_e17: float member callee, member-function caller, direct return.
struct ClassE17 { float sub_e17(); };
struct CallerE17 { float wrap(ClassE17* object); };
float CallerE17::wrap(ClassE17* object)
{
    return object->sub_e17();
}
