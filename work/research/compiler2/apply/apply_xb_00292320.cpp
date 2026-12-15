// bin: xb
// va: 0x00292320
// what: Makes a new 0x4B8-byte object (0x27590, set up by 0x29B080 with the value at +0x10) and returns it; 0 when out of memory.
// unit: twin of 0x0011E640 (same code shape; examiner WO13 list)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin)

extern "C" int __cdecl sub_00027590(int size);

class Class_0029B080
{
public:
    float sub_0029B080(int a1);
};

namespace pure3d {

class d3dDevice
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06();
    virtual float vfunc_07(int a1);
    char m_pad04[0xC];
    int m_Field10;               // +0x10
};

float d3dDevice::vfunc_07(int a1)
{
    int t1;
    t1 = sub_00027590(0x4B8);
    if (t1) {
        float r = ((Class_0029B080*)t1)->sub_0029B080(m_Field10);
        return r;
    }
    return 0.0f;
}

}
