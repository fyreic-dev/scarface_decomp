import os

ROOT = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(ROOT)))
SRC = os.path.join(REPO, "reports", "parked", "near_misses")
OUT = os.path.join(ROOT, "apply")
os.makedirs(OUT, exist_ok=True)

def load(name):
    return open(os.path.join(SRC, name)).read()

def save(name, text):
    open(os.path.join(OUT, name), "w", newline="\n").write(text)
    print("wrote", name)

# 1. xb_0015C6C0: float member callee -> named local
t = load("xb_0015C6C0.cpp")
t = t.replace("    return object->sub_001527E0();",
              "    float r = object->sub_001527E0();\n    return r;")
save("apply_xb_0015C6C0.cpp", t)

# 2. xb_001EE240: same shape
t = load("xb_001EE240.cpp")
t = t.replace("    return object->sub_001EEEF0();",
              "    float r = object->sub_001EEEF0();\n    return r;")
save("apply_xb_001EE240.cpp", t)

# 3. xb_00098BE0: hypothesis = float callee + float caller + named local
t = load("xb_00098BE0.cpp")
t = t.replace('extern "C" int __cdecl sub_0009A620();',
              'extern "C" float __cdecl sub_0009A620();')
t = t.replace("int __cdecl Random(int a1, int argc, const char** argv)\n{\n    return sub_0009A620();\n}",
              "float __cdecl Random(int a1, int argc, const char** argv)\n{\n    float r = sub_0009A620();\n    return r;\n}")
save("apply_xb_00098BE0.cpp", t)

# 4. xb_00292320: hypothesis = float callee + float caller + named local in branch
t = load("xb_00292320.cpp")
t = t.replace("    int sub_0029B080(int a1);", "    float sub_0029B080(int a1);")
t = t.replace("    virtual int vfunc_07(int a1);", "    virtual float vfunc_07(int a1);")
t = t.replace("int d3dDevice::vfunc_07(int a1)", "float d3dDevice::vfunc_07(int a1)")
t = t.replace("        return ((Class_0029B080*)t1)->sub_0029B080(m_Field10);",
              "        float r = ((Class_0029B080*)t1)->sub_0029B080(m_Field10);\n        return r;")
t = t.replace("    return 0;", "    return 0.0f;")
save("apply_xb_00292320.cpp", t)

# 5. xb_00260660: hypothesis = COM-style __stdcall virtual callee
t = load("xb_00260660.cpp")
t = t.replace("    virtual void vfunc_44(int a1);   // +0xB0",
              "    virtual void __stdcall vfunc_44(int a1);   // +0xB0 (COM style: this on stack)")
save("apply_xb_00260660.cpp", t)
