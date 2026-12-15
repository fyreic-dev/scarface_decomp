// bin: xb
// va: 0x0015C6C0
// what: Script command CameraObject_GetFOVDegrees: returns the number 0x1527E0 of the object answers.
// unit: twin of 0x0011CA60 (same code shape; examiner WO15 list)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin)

class Class_001527E0
{
public:
    float sub_001527E0();
};

namespace Script {

float __cdecl CameraObject_GetFOVDegrees(Class_001527E0* object, int argc, const char** argv)
{
    float r = object->sub_001527E0();
    return r;
}

}
