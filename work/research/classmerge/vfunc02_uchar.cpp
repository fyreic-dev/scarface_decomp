// candidate: merged AIStimulusMonitor, unsigned char m_Field08 (+pad); body verbatim
class AIStimulusMonitor {
  public:
    virtual int vfunc_00(int a1);
    virtual void vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x4];
    unsigned char m_Field08;
    char m_pad09[0x3];
    bool m_Field0C;
};
void AIStimulusMonitor::vfunc_02()
{
    m_Field08 = false;
}
