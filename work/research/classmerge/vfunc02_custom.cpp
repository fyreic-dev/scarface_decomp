// candidate: 4-byte struct with overloaded assignment (int -> dword, bool -> byte); bodies verbatim
struct Field08Value {
    int m_value;
    Field08Value &operator=(int v) { m_value = v; return *this; }
    Field08Value &operator=(bool v) { *(bool *)this = v; return *this; }
};
class AIStimulusMonitor {
  public:
    virtual int vfunc_00(int a1);
    virtual void vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x4];
    Field08Value m_Field08;
    bool m_Field0C;
};
void AIStimulusMonitor::vfunc_02()
{
    m_Field08 = false;
}
