// candidate: merged AIStimulusMonitor, int m_Field08; body verbatim from pc 0x00529380 registry copy
struct Unk_00529380 {
    char pad_00[0x2C];
    int unk2C;
};
extern "C" Unk_00529380 *DAT_0080AC04;
class AIStimulusMonitor {
  public:
    virtual int vfunc_00(int a1);
    virtual void vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x4];
    int m_Field08;
    bool m_Field0C;
};
int AIStimulusMonitor::vfunc_00(int arg0) {
    Unk_00529380 *result;
    m_Field0C = true;
    result = DAT_0080AC04;
    m_Field08 = result->unk2C;
    return (int)result;
}
