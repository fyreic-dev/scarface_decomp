// t_b3: callee is a free __fastcall function taking the object in ecx.
struct ClassB3;
extern "C" float __fastcall callee_b3(ClassB3* object);
float __cdecl caller_b3(ClassB3* object, int argc, const char** argv)
{
    return callee_b3(object);
}
