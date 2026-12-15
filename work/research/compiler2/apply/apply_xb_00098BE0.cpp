// bin: xb
// va: 0x00098BE0
// what: Script command Random: returns what 0x9A620 answers (its three arguments are not used).
// unit: twin of 0x00024AA0 (same code shape; examiner WO15 list)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin)

extern "C" float __cdecl sub_0009A620();

namespace Script {

float __cdecl Random(int a1, int argc, const char** argv)
{
    float r = sub_0009A620();
    return r;
}

}
