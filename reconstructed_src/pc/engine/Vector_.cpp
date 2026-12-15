// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Vector_.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CScript::Function2<float, math::Vector, math::Vector>::vfunc_00 (0x004BFAC0, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CScript::Function2<float, math::Vector, math::Vector>::vfunc_00 (0x00099020), which was matched first;
// its addresses and names were swapped for this function's.
// CScript::Function2<float, math::Vector, math::Vector>::vfunc_00 (0x004BFAC0, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004BFAE0(int, int, int);

namespace math { class Vector; }
namespace math { class Vector; }

namespace CScript { 
template <class T0, class T1, class T2> class Function2
{
public:
    virtual void vfunc_00(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};
}

template <> void CScript::Function2<float, math::Vector, math::Vector>::vfunc_00(int a1, int a2)
{
    sub_004BFAE0(a1, a2, m_Field0C);
}

// ============================================================================
// [VERIFIED] CScript::Function1<math::Vector, math::Vector>::vfunc_00 (0x004BFCB0, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CScript::Function1<math::Vector, math::Vector>::vfunc_00 (0x000991B0), which was matched first;
// its addresses and names were swapped for this function's.
// CScript::Function1<math::Vector, math::Vector>::vfunc_00 (0x004BFCB0, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004BFCD0(int, int, int);

namespace math { class Vector; }
namespace math { class Vector; }

namespace CScript { 
template <class T0, class T1> class Function1
{
public:
    virtual void vfunc_00(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};
}

template <> void CScript::Function1<math::Vector, math::Vector>::vfunc_00(int a1, int a2)
{
    sub_004BFCD0(a1, a2, m_Field0C);
}

// ============================================================================
// [VERIFIED] CScript::Function1<float, math::Vector>::vfunc_00 (0x004BFDC0, 81 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Takes a vector off the argument stack, calls the bound function with it, and stores the float result.
// ============================================================================
// bin: pc
// va: 0x004BFDC0
// what: Takes a vector off the argument stack, calls the bound function with it, and stores the float result.
// tool: GPT-6 Astra for fyreic

namespace math {
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& p) { x = p.x; y = p.y; z = p.z; return *this; }
};
}

extern "C" math::Vector* __cdecl sub_004BFB60(math::Vector* out);

namespace CScript {

class Object
{
};

template <class R, class A> class Function1;

template <class A> class Function1<float, A>
{
public:
    virtual void vfunc_00(Object* object, float* result);
    int m_Field04;
    int m_Field08;
    float (__cdecl *m_Function)(A);
};

template <class A> void Function1<float, A>::vfunc_00(Object* object, float* result)
{
    float (__cdecl *fn)(A) = m_Function;
    math::Vector temp, first;
    first = *sub_004BFB60(&temp);
    *result = fn(first);
}

template class Function1<float, math::Vector>;

}

// ============================================================================
// [VERIFIED] CScript::Function2<math::Vector, math::Vector, math::Vector>::vfunc_00 (0x004BFE90, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CScript::Function2<math::Vector, math::Vector, math::Vector>::vfunc_00 (0x000992C0), which was matched first;
// its addresses and names were swapped for this function's.
// CScript::Function2<math::Vector, math::Vector, math::Vector>::vfunc_00 (0x004BFE90, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004BFEB0(int, int, int);

namespace math { class Vector; }
namespace math { class Vector; }
namespace math { class Vector; }

namespace CScript { 
template <class T0, class T1, class T2> class Function2
{
public:
    virtual void vfunc_00(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};
}

template <> void CScript::Function2<math::Vector, math::Vector, math::Vector>::vfunc_00(int a1, int a2)
{
    sub_004BFEB0(a1, a2, m_Field0C);
}

// ============================================================================
// [VERIFIED] CScript::Method1<void, math::Vector>::vfunc_00 (0x00523090, 75 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: A script binding: takes a vector off the argument stack and calls the bound method on the object with it.
// ============================================================================
// bin: pc
// va: 0x00523090
// what: A script binding: takes a vector off the argument stack and calls the bound method on the object with it.
// tool: Claude Opus 5.5 (matching swarm)
// verify: --match vfunc_00@?$Method1@XUVector@math@@@CScript@

namespace math {
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& p) { x = p.x; y = p.y; z = p.z; return *this; }
};
}

extern "C" math::Vector* __cdecl sub_005230E0(math::Vector* out);   // takes the next vector off the script's argument stack

namespace CScript {

class Object
{
};

template <class R, class A> class Method1;

template <class A> class Method1<void, A>
{
public:
    virtual void vfunc_00(Object* object, void* result);
    int m_Field04;
    int m_Field08;
    void (Object::*m_Method)(A);
};

template <class A> void Method1<void, A>::vfunc_00(Object* object, void* result)
{
    void (Object::*method)(A) = m_Method;
    math::Vector temp, first;
    first = *sub_005230E0(&temp);
    (object->*method)(first);
}

template class Method1<void, math::Vector>;

}

// ============================================================================
// [VERIFIED] CScript::Method3<void, ScriptObject*, math::Vector, math::Vector>::vfunc_00 (0x00608400, 25 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CScript::Method3<void, ScriptObject*, math::Vector, math::Vector>::vfunc_00 (Proto 0x001B3E40), which was matched first;
// its addresses and names were swapped for this function's.
// CScript::Method3<void, ScriptObject*, math::Vector, math::Vector>::vfunc_00 (Proto 0x00608400, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00608420(int, int, int);

namespace CScript {

class Method3_void__ScriptObject___math__Vector__math__Vector_
{
public:
    virtual void vfunc_00(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

void Method3_void__ScriptObject___math__Vector__math__Vector_::vfunc_00(int a1, int a2)
{
    sub_00608420(a1, a2, m_Field0C);
}

}

