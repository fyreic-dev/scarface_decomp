// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/OggVorbisStream.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_00 (0x006F4D00, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F4D00
// what: 
// tool: the portal's starter code (no AI)

// audio::OggVorbisStream::vfunc_00 (PC 0x006F4D00, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field04
{
    virtual void vfunc_00();
    virtual int vfunc_01();
};

namespace audio {

class OggVorbisStream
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    Field04* m_Field04; // +0x04
    char m_pad08[0x2E4];
    int m_Field2EC; // +0x2EC
};

void OggVorbisStream::vfunc_00()
{
    if (!m_Field04->vfunc_01()) {
        m_Field04->vfunc_00();
    }
    m_Field2EC = 1;
    vfunc_11();
}

}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_12 (0x006F4D30, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::HalRadicalAdpcmDecodeStream::vfunc_12 (0x002E0A30), which was matched first;
// its addresses and names were swapped for this function's.
// audio::OggVorbisStream::vfunc_12 (0x006F4D30, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class OggVorbisStream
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(int);
};

void OggVorbisStream::vfunc_12()
{
    if (this) {
        vfunc_17(1);
    }
}

}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_05 (0x006F4D40, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Adds the argument to an accumulated total and passes the total divided by a rate to a routine.
// ============================================================================
// bin: pc
// va: 0x006F4D40
// what: Adds the argument to an accumulated total and passes the total divided by a rate to a routine.
// tool: claude-haiku
extern "C" void sub_0070272A(char* p, unsigned v, int z);

struct Obj {
    void sub_006F4D40(unsigned v);
};

void Obj::sub_006F4D40(unsigned v) {
    char* self = (char*)this;
    *(unsigned*)(self + 0x2e4) += v;
    unsigned t = *(unsigned*)(self + 0x2e4);
    unsigned d = ((*(unsigned*)(self + 0x2dc) >> 4) & 0x1f) * 2;
    sub_0070272A(self + 8, t / d, 0);
}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_01 (0x006F4D80, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the number stored at +0x2EC in the audio stream.
// ============================================================================
// bin: pc
// va: 0x006F4D80
// what: Returns the number stored at +0x2EC in the audio stream.
// tool: Claude Opus 5.5 (transplanted from pc:0x006E1CF0, nearest by portal/tools/similar.py)
// audio::OggVorbisStream::vfunc_01
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


namespace audio {
class OggVorbisStream
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x2E8];
    int m_Field2EC; // +0x2EC
};

int OggVorbisStream::vfunc_01()
{
    return m_Field2EC;
}
}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_02 (0x006F4D90, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the address of the block at +0x2DC inside the audio stream.
// ============================================================================
// bin: pc
// va: 0x006F4D90
// what: Returns the address of the block at +0x2DC inside the audio stream.
// tool: Claude Opus 5.5 (transplanted from pc:0x006E4260, nearest by portal/tools/similar.py)
// audio::OggVorbisStream::vfunc_02
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


namespace audio {
class OggVorbisStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void* vfunc_02();
    char m_pad04[0x2D8];
    int m_Field2DC; // +0x2DC
};

void* OggVorbisStream::vfunc_02()
{
    return &m_Field2DC;
}
}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_03 (0x006F4DA0, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F4DA0
// what: 
// tool: the portal's starter code (no AI)

// audio::OggVorbisStream::vfunc_03 (PC 0x006F4DA0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class OggVorbisStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
    char m_pad04[0x2D8];
    int m_Field2DC; // +0x2DC
};

int OggVorbisStream::vfunc_03()
{
    return ((((unsigned int)m_Field2DC) >> 4) & 31) + ((((unsigned int)m_Field2DC) >> 4) & 31);
}

}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_10 (0x006F4DC0, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::HalRadicalAdpcmDecodeStream::vfunc_10 (Proto 0x002AD200), which was matched first;
// its addresses and names were swapped for this function's.
// audio::OggVorbisStream::vfunc_10 (Proto 0x006F4DC0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field04
{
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
    virtual void vfunc_10();
};

namespace audio {

class OggVorbisStream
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
    virtual void vfunc_10();
    Field04* m_Field04; // +0x04
};

void OggVorbisStream::vfunc_10()
{
    m_Field04->vfunc_10();
}

}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_04 (0x006F4DD0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F4DD0
// what: 
// tool: the portal's starter code (no AI)

// audio::OggVorbisStream::vfunc_04 (PC 0x006F4DD0, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class OggVorbisStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    char m_pad04[0x2DC];
    int m_Field2E0; // +0x2E0
    int m_Field2E4; // +0x2E4
};

int OggVorbisStream::vfunc_04()
{
    return m_Field2E0 - m_Field2E4;
}

}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_06 (0x006F4DE0, 117 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Processes the requested buffer through a stream transform until complete or no progress is made, recording the processed byte count.
// ============================================================================
// bin: pc
// va: 0x006F4DE0
// what: Processes the requested buffer through a stream transform until complete or no progress is made, recording the processed byte count.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F4DE0.cpp --va 0x006F4DE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_006F4DE0

// origin-what: Writes a chunk of the compressed stream out, through a transform, until it is empty; records how many bytes went out.
// origin-how: twin
// unit: same source as xb 0x002D73F0 (sub_002D73F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_006F4DE0 (0x002D73F0, 117 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" int __cdecl sub_00702730(int, int, int, int, int, int, int);

class Class_006F4DE0 {
  public:
    void sub_006F4DE0(int a1, int a2, int a3);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    char m_pad0C[0x2DC];
    int m_Field2E8; // +0x2E8
};

void Class_006F4DE0::sub_006F4DE0(int a1, int a2, int a3) {
    int remaining = a3;
    int written;
    memset(&written, 0,
           sizeof(written)); /* opaque zero: a visible = 0 makes MSVC emit cmp esi,edi instead of test esi,esi */
    if (remaining) {
        int n;
        do {
            n = sub_00702730((int)(&m_Field08), written + a1, remaining, 0, 2, 1, (int)(&a3));
            if (n) {
                remaining -= n;
                written += n;
            } else {
                m_Field2E8 = written;
                return;
            }
        } while (remaining);
        m_Field2E8 = written;
        return;
    }
    m_Field2E8 = written;
}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_08 (0x006F4E60, 27 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F4E60
// what: 
// tool: the portal's starter code (no AI)

// audio::OggVorbisStream::vfunc_08 (PC 0x006F4E60, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

class OggVorbisStream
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
    virtual bool vfunc_08(int a1);
    char m_pad04[0x2E4];
    int m_Field2E8; // +0x2E8
};

bool OggVorbisStream::vfunc_08(int a1)
{
    *(int*)a1 = m_Field2E8;
    m_Field2E8 = 0;
    return true;
}

}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_17 (0x006F4F60, 95 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F4F60
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F4F60.cpp --va 0x006F4F60 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_17@OggVorbisStream@audio@@|vfunc_17@OggVorbisStream@audio@' --size 95

// origin-what: 
// origin-tool: the portal's starter code (no AI)

// audio::OggVorbisStream::vfunc_17 (PC 0x006F4F60, 95 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
};

extern "C" char DAT_00772B5C[];
extern "C" char DAT_007F6D80[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_006EE890(int, int);
extern "C" void __cdecl sub_00702724(int);

namespace audio {

class OggVorbisStream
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual OggVorbisStream* vfunc_17(int a1);
    int m_Field04; // +0x04
    int m_Field08; // +0x08
    char m_pad0C[0x2CC];
    int m_Field2D8; // +0x2D8
    char m_pad2DC[0x14];
    int m_Field2F0; // +0x2F0
};

OggVorbisStream* OggVorbisStream::vfunc_17(int a1)
{
    int value;

    value = m_Field04;
    *(int*)this = (int)DAT_00772B5C;
    ((Object*)value)->vfunc_12();
    sub_0043CE70(m_Field2F0);
    if (m_Field2D8) {
        sub_00702724((int)(&m_Field08));
    }
    sub_0043CE70(m_Field2D8);
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F6D80, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::OggVorbisStream::vfunc_11 (0x006F5030, 414 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances asynchronous input loading, initializes decoded format data when ready and sets the decoded byte count and state.
// ============================================================================
// bin: pc
// va: 0x006F5030
// what: Advances asynchronous input loading, initializes decoded format data when ready and sets the decoded byte count and state.
// tool: gpt-6.1-sol
// how: read

extern "C" void* OperatorNew(unsigned);
struct Device{virtual void v0();virtual int status();virtual void v2();virtual void v3();virtual unsigned size();virtual void v5();virtual void read(void*,int,unsigned);virtual void v7();virtual bool ready(unsigned*);virtual void v9();virtual void v10();virtual void update();};
struct Four{unsigned a,b,c,d;};
struct Block{Four header;char tail[12];Block* sub_006F4FC0(void*,unsigned);};
struct Decoder{char pad[0x34];int count;char rest[0x298];};
struct Info{int x,channels,rate;};
extern "C" void sub_00702742(Block*,Decoder*,int,int,Four);
extern "C" Info* sub_0070273C(Decoder*,int);
extern "C" int sub_00702736(Decoder*,int);
struct Format{unsigned unused:4,channels:5,rate:17,compression:4,one:1,reserved:1;};
struct Self{int f0;Device*device;Decoder decoder;Block*block;Format format;unsigned bytes;unsigned pos;int f2e8;int state;void*buffer;void sub_006F5030();};
void Self::sub_006F5030(){
 if(state==0)return;
 if(state==3)return;
 if(state==1){
 device->update();
 int s=device->status();if(s==3){state=s;return;}
 if(device->status()==1)return;
 if(device->status()!=2)return;
 if(!buffer){
  bytes=device->size();
  buffer=OperatorNew(bytes);
  device->read(buffer,1,bytes);
  return;
 }
 unsigned length;
 if(!device->ready(&length))return;
 Block*p=(Block*)OperatorNew(28);
 if(p)p=p->sub_006F4FC0(buffer,length);
 else p=0;
 block=p;
 sub_00702742(p,&decoder,0,0,p->header);
 if(decoder.count>0){
  Info*i=sub_0070273C(&decoder,0);
  format.compression=0;format.one=1;
  format.channels=i->channels;format.unused=0;
  format.rate=i->rate;
 }
 bytes=2*sub_00702736(&decoder,-1)*format.channels;
 pos=0;state=2;
 }
}

