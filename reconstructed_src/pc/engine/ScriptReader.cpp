// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ScriptReader.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 10 of 11 functions matched (90.91%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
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
// [VERIFIED] fight::ScriptReader::vfunc_07 (0x00646FE0, 358 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Enters the named script structure, updates its nesting path, and checks for an existing record, or reports a mismatch and advances the token.
// ============================================================================
// bin: pc
// va: 0x00646FE0
// what: Enters the named script structure, updates its nesting path, and checks for an existing record, or reports a mismatch and advances the token.
// tool: gpt-6-astra
// how: read

namespace choreo {
struct ScriptReader {
    char pad0[8];
    void* m8;
    unsigned long mC;
    unsigned char m10;
    char pad11[0x107];
    int m118;
    char m11c[0x100];
    int m21c;
    char m220[0x100];
    unsigned char m320;
    void sub_00646E20();
void sub_00646FE0(const char*);
int sub_00646760(char*);
int sub_006466F0(char*);
    static int sub_00645DF0(void* a, void* b, char* c, int d);
};
void sub_00649520(char* dst, int n, const char* src);
}
extern "C" char DAT_00733980[];
extern "C" char DAT_00766B54[];
extern "C" char DAT_007662A4[];
extern "C" int __fastcall sub_00646760(choreo::ScriptReader* self, void* u, char* d);
extern "C" int __fastcall sub_006466F0(choreo::ScriptReader* self, void* u);
extern "C" void sub_006465E0(choreo::ScriptReader* self, void* rec, char* fmt, char* name);
extern "C" void sub_006465A0(choreo::ScriptReader* self, char* fmt, char* buf, const char* arg);

extern "C" int __cdecl strcmp(const char*,const char*);
extern "C" unsigned __cdecl strlen(const char*);
void choreo::ScriptReader::sub_00646FE0(const char*arg){
ScriptReader*self=this;
    using namespace choreo;
    self->sub_00646E20();
    if (self->m10) return;
    if(self->m118!=2 || strcmp(self->m11c,arg)!=0)goto L110;
    self->m21c++;
    {
        register char* d = self->m220;
        unsigned len=strlen(d);
        if (len) sub_00649520(d, 0x100, DAT_00733980);
        sub_00649520(d,0x100,arg);
        self->m320 = 0;
        self->m118 = ScriptReader::sub_00645DF0(self->m8, &self->mC, self->m11c, 0x100);
        void* u;
        int idx = self->sub_00646760(d);
        if (idx >= 0) {
            void* rec = *(void**)((char*)self + 0x644 + idx * 0x208);
            sub_006465E0(self, rec, DAT_00766B54, d);
            return;
        }
        idx = self->sub_006466F0(d);
        if (idx < 0) return;
        void* rec2 = *(void**)((char*)self + 0x434 + idx * 0x10c);
        sub_006465E0(self, rec2, DAT_00766B54, d);
        return;
    }
L110:
    sub_006465A0(self, DAT_007662A4, self->m11c, arg);
    self->m118 = ScriptReader::sub_00645DF0(self->m8, &self->mC, self->m11c, 0x100);
}

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_08 (0x00647150, 632 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Parses a choreography block, consumes or skips its closing tokens, and unwinds scope records and the dotted scope name.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00647150.cpp --va 0x00647150 --bin pc --match '?sub_00647150@ScriptReader@_choreo@@QAEXXZ'
// bin: pc
// va: 0x00647150
// what: Parses a choreography block, consumes or skips its closing tokens, and unwinds scope records and the dotted scope name.
// tool: gpt-6.3-astra
// how: read

namespace _choreo {
class ScriptReader {
public:
    void sub_00646E20();
    static int sub_00645DF0(int a, void* b, void* c, int d);
    void sub_00647150();
};
void sub_006494F0(void* dst, int n, const char* s);
}

extern "C" char DAT_00766ba4[];
extern "C" char DAT_00766b78[];
extern "C" void sub_006465A0(void* self, const char* fmt, void* tok);
extern "C" __declspec(dllimport) char* __cdecl strrchr(const char* s, int c);

#define P(o) ((char*)this + (o))
#define I(o) (*(int*)((char*)this + (o)))
#define B(o) (*(unsigned char*)((char*)this + (o)))
#define A(base, c, sz) (*(int*)((char*)this + (base) + (c) * (sz)))

void _choreo::ScriptReader::sub_00647150()
{
    int edi;
    sub_00646E20();
    if (B(0x10)) {
        edi = 0;
        if (B(0x320)) {
            edi = 1;
            for (;;) {
                register int t = I(0x118);
                if (t == 5) edi++;
                else if (t == 6) edi -= 1;
                else if (t == 10) break;
                I(0x118) = sub_00645DF0(I(8), P(0xc), P(0x11c), 0x100);
                if (0 >= edi) break;
            }
        }
        edi = 0;
        for (;;) {
            int t = I(0x118);
            if (t == 9 && edi <= 0) break; t=I(0x118);
            if (t == 5) edi += 1;
            else if ((unsigned)t == 6) edi -= 1;
            else if (t == 10) break;
            I(0x118) = sub_00645DF0(I(8), P(0xc), P(0x11c), 0x100);
        }
    } else {
        if (B(0x320)) {
            if (I(0x118) != 6) sub_006465A0(this, DAT_00766ba4, P(0x11c));
            I(0x118) = sub_00645DF0(I(8), P(0xc), P(0x11c), 0x100);
        }
        if (!B(0x10)) {
            if (I((int)0x118) != 9) sub_006465A0(this, DAT_00766ba4, P(0x11c));
            I(0x118) = sub_00645DF0(I(8), P(0xc), P(0x11c), 0x100);
        }
    }

    int n = I(0x21c);
    if(n<=0){
        if (!B(0x10)) {
            _choreo::sub_006494F0(P(0x11), 0x100, DAT_00766b78);
            B(0x10)=1;I(0x114) = I(0xc);
        }
    return;}
     {
        while (I(0x324) > 0) {
            int c = I(0x324);
            if (A(0x220, c, 0x10c) < (int)n) break;
            I(0x324) = c - 1;
        }
        while (I(0x438) > 0) {
            register int c = I(0x438);
            if (A(0x238, c, 0x208) < (int)n) break;
            I(0x438) = c - 1;
        }
        while (I(0x648) > 0) {
            int c = I(0x648);
            if (A(0x540, c, 0x110) != n) break;
            I(0x648) = c - 1;
        }
        while (I(0x4a50) > 0) {
            int c = I(0x4a50);
            if (A(0x4944, c, 0x114) != n) break;
            I(0x4a50) = c - 1;
        }
        I(0x21c) = n - 1;
        char* d = strrchr(P(0x220), '.');
        if (!d) *P(0x220) = 0;
        else *d=0;
        B(0x320) = 1;
    }
}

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
// [VERIFIED] fight::ScriptReader::vfunc_10 (0x006473F0, 750 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Registers a named float output, parses its value and optional integer metadata, and reports duplicate names, capacity limits or syntax errors.
// ============================================================================
// bin: pc
// va: 0x006473F0
// what: Registers a named float output, parses its value and optional integer metadata, and reports duplicate names, capacity limits or syntax errors.
// tool: gpt-6.3-astra
// how: read

namespace choreo {
struct ScriptReader {
    int sub_00646760(char*);
    int sub_006466F0(char*);
    void sub_00646560(const char* s);
    void sub_00646530();
};
}
extern "C" unsigned __cdecl strlen(const char*);
extern "C" int __cdecl strcmp(const char*,const char*);
extern "C" void sub_006494F0(char*,unsigned,const char*);
extern "C" void sub_00649520(char*,unsigned,const char*);

extern "C" __declspec(dllimport) double __cdecl atof(const char*);
extern "C" char DAT_00733980[];
extern "C" char DAT_00766c38[];
extern "C" char DAT_00766c0c[];
extern "C" char DAT_00766bd4[];
extern "C" char DAT_007662a4[];
extern "C" char DAT_00766a7c[];
extern "C" char DAT_00766a50[];

extern "C" void __cdecl sub_006465E0(choreo::ScriptReader*, int, const char*, int*);
extern "C" void __cdecl sub_006465A0(choreo::ScriptReader*, const char*, ...);

extern "C" void __fastcall sub_006473F0(choreo::ScriptReader* self, void*, const char* name, float* outf, int* outi)
{
    char buf[0x100];

    char* s = (char*)self;
    if (*(unsigned char*)(s + 0x10)) return;
    sub_006494F0(buf, 0x100, s + 0x220);
    int length=strlen(buf);
    if (*(volatile int*)&length) sub_00649520(buf, 0x100, (const char*)&DAT_00733980);
    sub_00649520(buf, 0x100, name);
    long r = self->sub_00646760(buf);
    if (r >= 0) {
        sub_006465E0(self, *(int*)(s + r * 0x208 + 0x644), (const char*)&DAT_00766c38, (int*)buf);
        return;
    }
    r = self->sub_006466F0(buf);
    if (0 <= r) {
        sub_006465E0(self, *(int*)(s + r * 0x10c + 0x434), (const char*)&DAT_00766c38, (int*)buf);
        return;
    }
    int count = *(int*)(s + 0x648);
    if (0x40 <= count) {
        self->sub_00646560((const char*)&DAT_00766c0c);
        return;
    }
    char* rec = s + 0x650 + count * 0x110;
    *(int*)rec = *(int*)(s + 0x21c);
    sub_006494F0(rec + 4, 0x100, name);
    *(float**)(rec + 0x104) = outf;
    *(int**)(rec + 0x108) = outi;
    rec[0x10c] = 0;
    int total=++*(int*)(s+0x648);
    if(*(int*)(s+0x64c)<total) *(int*)(s+0x64c)=total;

    if (*(unsigned char*)(s + 0x320) == 0) {
        if (*(int*)(s + 0x118) == 3) {
            *outf = (float)atof(s + 0x11c);
            if (*(int**)(rec + 0x108)) **(int**)(rec + 0x108) = *(int*)(s + 0xc);
            rec[0x10c] = 1;
            self->sub_00646530();
            return;
        }
        if (*(int*)(s + 0x118) != 5) {
            sub_006465A0(self, (const char*)&DAT_00766bd4, s + 0x11c);
            self->sub_00646530();
            return;
        }
        self->sub_00646530();
        *(unsigned char*)(s + 0x320) = 1;
    }
    if (*(int*)(s + 0x118) != 2 || strcmp(s+0x11c,name)) {
        sub_006465A0(self, (const char*)&DAT_007662a4, s + 0x11c, name);
        return;
    }
    self->sub_00646530();
    if (*(int*)(s + 0x118) != 3) {
        sub_006465A0(self, (const char*)&DAT_00766a7c, s + 0x11c);
        self->sub_00646530();
        return;
    }
    *outf = (float)atof(s + 0x11c);
    if (*(int**)(rec + 0x108)) **(int**)(rec + 0x108) = *(int*)(s + 0xc);
    rec[0x10c] = 1;
    self->sub_00646530();
    if (*(int*)(s + 0x118) != 9){ sub_006465A0(self, (const char*)&DAT_00766a50, s + 0x11c);} self->sub_00646530();
}

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_11 (0x006476E0, 737 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Registers a named string destination, copies a matching script value into it, and records its line or reports a parse error.
// ============================================================================
// bin: pc
// va: 0x006476E0
// what: Registers a named string destination, copies a matching script value into it, and records its line or reports a parse error.
// tool: gpt-6.1-sol
// how: read

extern "C"{
unsigned __cdecl strlen(const char*);
int __cdecl strcmp(const char*,const char*);
extern char DAT_00733980[],DAT_00766CE0[],DAT_00766CB8[],DAT_00766C7C[],DAT_00766AC8[],DAT_00766A50[],DAT_007662A4[];
}
namespace choreo {
void __cdecl sub_006494F0(char*,int,const char*);
void __cdecl sub_00649520(char*,int,const char*);
struct Record{int scope;char name[256];char*dest;int capacity;int*line;bool found;char pad[3];};
struct ScriptReader{
 char pad0[0xc];int line;bool done;char pad11[0x107];int token;char text[256];int scope;char prefix[256];bool context;char pad321[0x4a50-0x321];int count,max;Record records[64];
 int sub_00646760(const char*);int sub_006466F0(const char*);
 void sub_00646560(const char*);void sub_00646530();
 void sub_006476E0(const char*,char*,int,int*);
};
}
extern "C" void __cdecl sub_006465E0(choreo::ScriptReader*,unsigned,const char*,const char*);
extern "C" void __cdecl sub_006465A0(choreo::ScriptReader*,const char*,...);
void choreo::ScriptReader::sub_006476E0(const char*name,char*dest,int capacity,int*lineOut){
 struct Work{unsigned length;char path[256];}w;
 if(done)return;
 sub_006494F0(w.path,256,prefix);
 w.length=strlen(w.path);
 if(w.length)sub_00649520(w.path,256,DAT_00733980);
 sub_00649520(w.path,256,name);
 int index=sub_00646760(w.path);
 if(index>=0){unsigned id=*(unsigned*)((char*)this+0x644+index*0x208);sub_006465E0(this,id,DAT_00766CE0,w.path);return;}
 index=sub_006466F0(w.path);
 if(index>=0){unsigned id=*(unsigned*)((char*)this+0x434+index*0x10c);sub_006465E0(this,id,DAT_00766CE0,w.path);return;}
 if(count>=64){sub_00646560(DAT_00766CB8);return;}
 Record*r=&records[count];
 r->scope=scope;
 sub_006494F0(r->name,256,name);
 r->dest=dest;r->capacity=capacity;r->line=lineOut;r->found=false;
 int oldMax=max;
 ++count;if(oldMax<count)max=count;
 if(!context){
 if(token==4){
 sub_006494F0(dest,capacity,text);
 if(r->line)*r->line=line;
 r->found=true;sub_00646530();return;
 }
 if(token!=5){sub_006465A0(this,DAT_00766C7C,text);sub_00646530();return;}
 sub_00646530();context=true;
 }
 if(token==2&&strcmp(text,name)==0){
 sub_00646530();
 if(token!=4){sub_006465A0(this,DAT_00766AC8,text);sub_00646530();return;}
 sub_006494F0(dest,capacity,text);
 if(r->line)*r->line=line;
 r->found=true;sub_00646530();
 if(token!=9)sub_006465A0(this,DAT_00766A50,text);
 sub_00646530();return;
 }
 sub_006465A0(this,DAT_007662A4,text,name);
}

// ============================================================================
// [VERIFIED] fight::ScriptReader::vfunc_12 (0x006479D0, 487 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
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
 void sub_006494F0(char*,unsigned,const char*);void sub_00649520(char*,unsigned,const char*);
 struct Request{int scope;char name[256];float*out;int*line;bool ready;char pad[3];};
 struct ScriptReader{
  char p0[12];int line;bool failed;char error[256];char p111[3];int errorLine,type;char token[256];int scope;char prefix[256];bool quoted;char p321[0x327];int count,max;Request requests[64];
  void sub_006479D0(const char*,float*,int*);
  int sub_00646760(const char*);int sub_006466F0(const char*);void sub_00646530();
 };
}
extern "C" void sub_006465E0(choreo::ScriptReader*,int,const char*,...);
void choreo::ScriptReader::sub_006479D0(const char*name,float*out,int*outLine){
 struct Loc{unsigned len;char text[256];}q;
 if(failed)return;
 if(count>=64){sub_006494F0(error,256,DAT_00766D4C);failed=true;errorLine=line;return;}
 Request*r=&requests[count];
 r->scope=scope;sub_006494F0(r->name,256,name);
 r->out=out;r->line=outLine;r->ready=false;
 ++count;if(max<count)max=count;
 sub_006494F0(q.text,256,prefix);
 q.len=strlen(q.text);
 if(q.len)sub_00649520(q.text,256,DAT_00733980);
 sub_00649520(q.text,256,name);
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
  r->ready=true;sub_00646530();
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

