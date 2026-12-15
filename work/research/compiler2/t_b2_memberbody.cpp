// t_b2: member callee body defined above caller.
struct ClassB2 { float m_F; float sub_b2(); };
extern "C" float DAT_GB2;
float ClassB2::sub_b2() { return DAT_GB2 + m_F; }
float __cdecl caller_b2(ClassB2* object, int argc, const char** argv)
{
    return object->sub_b2();
}
