// t_g5: float __fastcall callee, named local.
struct ClassG5;
extern "C" float __fastcall callee_g5(ClassG5* object);
float __cdecl caller_g5(ClassG5* object, int argc, const char** argv)
{
    float r = callee_g5(object);
    return r;
}
