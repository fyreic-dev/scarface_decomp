// bin: xb
// va: 0x001EE240
// what: Script command StatePropObject_GetCurrentHealth: returns the number 0x1EEEF0 of the object answers.
// unit: twin of 0x0011CA60 (same code shape; examiner WO15 list)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin)

class Class_001EEEF0
{
public:
    float sub_001EEEF0();
};

namespace Script {

float __cdecl StatePropObject_GetCurrentHealth(Class_001EEEF0* object, int argc, const char** argv)
{
    float r = object->sub_001EEEF0();
    return r;
}

}
