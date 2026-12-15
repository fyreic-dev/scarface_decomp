// candidate: merged int m_Field08, vfunc_02 body adjusted to a byte store through bool*
class AIStimulusMonitor {
  public:
    virtual int vfunc_00(int a1);
    virtual void vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x4];
    int m_Field08;
    bool m_Field0C;
};
void AIStimulusMonitor::vfunc_02()
{
    *(bool *)&m_Field08 = false;
}
