// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ParamEnumConstList_DirectionalGetHitCondition_.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06 (0x0041C250, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06 (Proto 0x000CB8F0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06 (Proto 0x0041C250, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class DirectionalGetHitCondition;

namespace fight { 
template <class T0> class ParamEnumConstList
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};
}

template <> int fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06(int a1)
{
    return m_Field0C;
}

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_07 (0x0041F190, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls the member function stored at +0x10 on the object it is given, with its second argument; false when none is stored.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041F190.cpp --va 0x0041F190 --bin pc --match 'vfunc_07@?$ParamEnumConstList@VDirectionalGetHitCondition@@@fight@'
// bin: pc
// va: 0x0041F190
// what: Calls the member function stored at +0x10 on the object it is given, with its second argument; false when none is stored.
// how: twin
// unit: byte twin of xb 0x00186840 (xb_00186840): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class DirectionalGetHitCondition
{
};

namespace fight {

template <class T> class ParamEnumConstList
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06();
    virtual bool vfunc_07(T* object, int value);
    char m_pad04[0x0C];
    bool (T::*m_Field10)(int value);  // +0x10
};

template <class T> bool ParamEnumConstList<T>::vfunc_07(T* object, int value)
{
    if (!m_Field10) {
        return false;
    }
    return (object->*m_Field10)(value);
}

template class ParamEnumConstList<DirectionalGetHitCondition>;

}

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_05 (0x00593600, 30 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00593600
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00593600.cpp --va 0x00593600 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@?$ParamEnumConstList@VDirectionalGetHitCondition@@@fight@@|vfunc_05@?$ParamEnumConstList@VDirectionalGetHitCondition@@@fight@|vfunc_05@?$ParamEnumConstList@UDirectionalGetHitCondition@@@fight@' --size 30

extern "C" char DAT_0072FC64[];

class DirectionalGetHitCondition;

namespace fight {
template <class T0> class ParamEnumConstList {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05(int a1, int a2);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};
} // namespace fight

template <> int fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_05(int arg0, int index) {
    if (index >= 0 && index < m_Field0C) {
        return ((int *)m_Field08)[index];
    }
    return (int)DAT_0072FC64;
}

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_04 (0x00643950, 265 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads a text value, selects its matching named option, and reports an error when no option matches.
// ============================================================================
// bin: pc
// va: 0x00643950
// what: Reads a text value, selects its matching named option, and reports an error when no option matches.
// tool: gpt-6.1-sol + OpenAI Codex GPT-6 (verified call targets)
// how: read

namespace choreo{struct ScriptReader;} typedef choreo::ScriptReader Reader;
extern "C" int strcmp(const char*,const char*);
extern "C" char DAT_00766250[];
extern "C" void __cdecl sub_006465A0(Reader*, const char*, const char*, int);

struct choreo::ScriptReader {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
 virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
 virtual void v11(int, char*, int, int);
 char pad[12];
 unsigned char flag;
 void sub_00646620();
};

struct Node {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
 virtual char* v5(int, int);
 virtual int v6(int);
 virtual void v7(int, int);
 int id;
 void sub_00643950(int a1, Reader* r);
};

void Node::sub_00643950(int a1,Reader*r){
 char buf[0x400]={0};
 r->v11(id,buf,0x400,0);
 if(!r->flag && buf[0]){
 int n=v6(a1),i;
 for(i=0;i<n;++i){if(!strcmp(buf,v5(a1,i))){v7(a1,i);break;}}
 if(i>=n){sub_006465A0(r,DAT_00766250,buf,id);r->sub_00646620();return;}
 }
 r->sub_00646620();
}

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01 (0x006E3DD0, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: fight::ParamEnumConstList<DirectionalGetHitCondition>: Always returns 5.
// ============================================================================
// Same machine code as fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01 (Proto 0x000CB900), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01 (Proto 0x006E3DD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class DirectionalGetHitCondition;

namespace fight { 
template <class T0> class ParamEnumConstList
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
}

template <> int fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01()
{
    return 5;
}

