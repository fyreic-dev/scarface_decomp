// t_e5: B-shape float member callee, uninitialised local assigned separately.
struct ClassE5 { float sub_e5(); };
float __cdecl caller_e5(ClassE5* object, int argc, const char** argv)
{
    float r;
    r = object->sub_e5();
    return r;
}
