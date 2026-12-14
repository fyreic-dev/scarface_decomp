// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ScriptReader.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 11 functions matched (54.55%). NOT COMPLETE YET.
// The 5 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_04 (0x00646F60, 35 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::ScriptReader::vfunc_04 (Proto 0x001FA480), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ScriptReader::vfunc_04 (Proto 0x00646F60, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00646E20(void);

namespace fight {

class ScriptReader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04();
    char m_pad04[0xC];
    bool m_Field10; // +0x10
    char m_pad11[0x107];
    int m_Field118; // +0x118
};

bool ScriptReader::vfunc_04()
{
    sub_00646E20();
    if (m_Field10) {
        return false;
    }
    return m_Field118 == 2;
}

}

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_05 (0x00646F90, 28 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00646F90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00646F90.cpp --va 0x00646F90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ScriptReader@fight@@|vfunc_05@ScriptReader@fight@' --size 28

// Same machine code as fight::ScriptReader::vfunc_05 (Proto 0x001FA4B0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ScriptReader::vfunc_05 (Proto 0x00646F90, 28 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0072FC64[];

namespace fight {

class ScriptReader {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0xC];
    bool m_Field10; // +0x10
    char m_pad11[0x107];
    int m_Field118; // +0x118
    int m_Field11C; // +0x11C
};

int ScriptReader::vfunc_05() {
    if (m_Field10) {
        return (int)DAT_0072FC64;
    }
    if (m_Field118 == 2) {
        return (int)&m_Field11C;
    }
    return (int)DAT_0072FC64;
}

} // namespace fight

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_06 (0x00646FB0, 35 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00646FB0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00646FB0.cpp --va 0x00646FB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@ScriptReader@fight@@|vfunc_06@ScriptReader@fight@' --size 35

// Same machine code as fight::ScriptReader::vfunc_06 (Proto 0x001FA4D0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ScriptReader::vfunc_06 (Proto 0x00646FB0, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_006683B0(int);

namespace fight {

class ScriptReader {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06();
    char m_pad04[0xC];
    bool m_Field10; // +0x10
    char m_pad11[0x107];
    int m_Field118; // +0x118
};

int ScriptReader::vfunc_06() {
    if (!m_Field10) {
        if (m_Field118 == 2) {
            return sub_006683B0((int)this + 284);
        }
    }
    return 0;
}

} // namespace fight

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_09 (0x006473D0, 18 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::ScriptReader::vfunc_09 (Proto 0x001FA8F0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ScriptReader::vfunc_09 (Proto 0x006473D0, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace fight {

class ScriptReader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    char m_pad04[0x218];
    int m_Field21C; // +0x21C
    char m_pad220[0x100];
    bool m_Field320; // +0x320
};

void ScriptReader::vfunc_09()
{
    m_Field21C += 1;
    m_Field320 = false;
    vfunc_08();
}

}

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_12 (0x006479D0, 487 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Queues a scoped float reference, resolves existing or numeric values when possible, and records an error beyond 64 pending requests.
// ============================================================================
// bin: pc
// va: 0x006479D0
// what: Queues a scoped float reference, resolves existing or numeric values when possible, and records an error beyond 64 pending requests.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00766D4C[],DAT_00733980[],DAT_00766D24[];
extern "C" unsigned __cdecl strlen(const char*);
extern "C" __declspec(dllimport) double __cdecl atof(const char*);
namespace choreo{
 void StrSet(char*,unsigned,const char*);void StrCat(char*,unsigned,const char*);
 struct Request{int scope;char name[256];float*out;int*line;bool ready;char pad[3];};
 struct ScriptReader{
  char p0[12];int line;bool failed;char error[256];char p111[3];int errorLine,type;char token[256];int scope;char prefix[256];bool quoted;char p321[0x327];int count,max;Request requests[64];
  void sub_006479D0(const char*,float*,int*);
  int sub_00646760(const char*);int sub_006466F0(const char*);void NextToken();
 };
}
extern "C" void sub_006465E0(choreo::ScriptReader*,int,const char*,...);
void choreo::ScriptReader::sub_006479D0(const char*name,float*out,int*outLine){
 struct Loc{unsigned len;char text[256];}q;
 if(failed)return;
 if(count>=64){StrSet(error,256,DAT_00766D4C);failed=true;errorLine=line;return;}
 Request*r=&requests[count];
 r->scope=scope;StrSet(r->name,256,name);
 r->out=out;r->line=outLine;r->ready=false;
 ++count;if(max<count)max=count;
 StrSet(q.text,256,prefix);
 q.len=strlen(q.text);
 if(q.len)StrCat(q.text,256,DAT_00733980);
 StrCat(q.text,256,name);
 int i=sub_00646760(q.text);
 if(i>=0){sub_006465E0(this,*(int*)((char*)this+i*0x208+0x644),DAT_00766D24,q.text);return;}
 i=sub_006466F0(q.text);
 if(i>=0){
  *r->out=*(float*)((char*)this+(i+4)*0x10c);
  if(r->line)*r->line=*(int*)((char*)this+i*0x10c+0x434);
 }
 if(!quoted&&type==3){
  *r->out=(float)atof(token);
  if(r->line)*r->line=line;
  r->ready=true;NextToken();
 }
}

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_03 (0x00647FC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ScriptReader::vfunc_03 (0x00647FC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00645DA0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace fight {

class ScriptReader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ScriptReader* vfunc_03(int a1);
};

ScriptReader* ScriptReader::vfunc_03(int a1)
{
    sub_00645DA0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

