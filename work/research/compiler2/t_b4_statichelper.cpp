// t_b4: callee is a static helper defined above caller; object may pass in a register.
struct ClassB4 { float m_F; };
static __declspec(noinline) float callee_b4(ClassB4* object) { return object->m_F + 1.0f; }
float __cdecl caller_b4(ClassB4* object, int argc, const char** argv)
{
    return callee_b4(object);
}
