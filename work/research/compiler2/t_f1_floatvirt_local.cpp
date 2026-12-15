// t_f1: float virtual member callee, named local.
struct ClassF1 { virtual float sub_f1(); };
float __cdecl caller_f1(ClassF1* object, int argc, const char** argv)
{
    float r = object->sub_f1();
    return r;
}
