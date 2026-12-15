// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DecalContainer.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 12 of 13 functions matched (92.31%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_03 (0x0046DBF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::DecalContainer::vfunc_03 (0x0046DBF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0046D120(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class DecalContainer
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DecalContainer* vfunc_03(int a1);
};

DecalContainer* DecalContainer::vfunc_03(int a1)
{
    sub_0046D120();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_25 (0x004760D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::DecalContainer::vfunc_25 (0x004760D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_01000000[];

namespace renderer {

class DecalContainer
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
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void* vfunc_25();
};

void* DecalContainer::vfunc_25()
{
    return DAT_01000000;
}

}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_10 (0x004773E0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004773E0.cpp --va 0x004773E0 --bin pc --match 'vfunc_10@DecalContainer@renderer@@|vfunc_10@DecalContainer@renderer@'
// bin: pc
// va: 0x004773E0
// unit: byte twin of xb 0x000532D0 (renderer::DecalContainer::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::DecalContainer::vfunc_10 (0x000532D0, 13 bytes)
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
};

namespace renderer {

class DecalContainer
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
    virtual void vfunc_10(int a1, int a2);
    char m_pad04[0x40];
    int m_Field44; // +0x44
};

void DecalContainer::vfunc_10(int a1, int a2)
{
    ((Object*)*(int*)m_Field44)->vfunc_08();
}

}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_21 (0x00527BB0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::DecalContainer::vfunc_21 (0x000518E0), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::DecalContainer::vfunc_21 (0x00527BB0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00763FFC;

namespace renderer {

class DecalContainer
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
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual float vfunc_21();
};

float DecalContainer::vfunc_21()
{
    return DAT_00763FFC;
}

}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_15 (0x0067BFD0, 38 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0067BFD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0067BFD0.cpp --va 0x0067BFD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match sub_0067BFD0 --size 38

// unit: byte twin of xb 0x0023F7B0 (sub_0023F7B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0067BFD0 (0x0023F7B0, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_0067BFD0 {
  public:
    void sub_0067BFD0(int a1);
    char m_pad00[0xC];
    int m_Field0C; // +0x0C
};

void Class_0067BFD0::sub_0067BFD0(int a1) {
    int value;

    if (a1) {
        ((Object *)a1)->vfunc_00();
    }
    value = m_Field0C;
    if (value) {
        ((Object *)value)->vfunc_01();
    }
    m_Field0C = a1;
}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_23 (0x006832D0, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::DecalContainer::vfunc_21 (Proto 0x002167A0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x006832D0
// what: When the given object is set and a flag on the decal container is on, passes the container to it.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00438400 { int sub_00438400(unsigned int); };

extern "C" int __fastcall sub_006832D0(char* value, int unused, int obj)
{
    int ptr = obj;
    if (ptr != 0) {
        if ((*(unsigned char*)((char*)(int)value + 0x38) & 1) != 0) {
            obj = (int)value;
            return (int)((C_00438400*)ptr)->sub_00438400((unsigned int)obj);
        }
    }
    return (int)value;
}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_09 (0x00683430, 134 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns whether every nonnull object across the nested lists passes its virtual check.
// ============================================================================
// bin: pc
// va: 0x00683430
// what: Returns whether every nonnull object across the nested lists passes its virtual check.
// tool: gpt-6.1-sol
// how: read

class Obj {
public:
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual bool d24();
};

struct Entry{int pad0;Obj**begin,**end;int padC;};
struct Self{char pad[0x44];Entry*begin,*end;bool sub_00683430();};
bool Self::sub_00683430(){unsigned n=end-begin;for(unsigned i=0;i<n;++i){Entry&e=begin[i];unsigned count=e.end-e.begin;for(unsigned j=0;j<count;++j){Obj*p=e.begin[j];if(p&&!p->d24())return false;}}return true;}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_11 (0x00683590, 99 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a virtual update method on every non-null object in each entry of a nested list.
// ============================================================================
// bin: pc
// va: 0x00683590
// what: Calls a virtual update method on every non-null object in each entry of a nested list.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
struct Object {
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
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
};

struct Entry {
    int pad0;
    Object** list;
    Object** end;
    int pad1;
};

struct Outer {
    char pad0[0x44];
    Entry* begin;
    Entry* end;
    void sub_00683590();
};

void Outer::sub_00683590() {
    int count = (int)(end - begin);
    for (unsigned int i = 0; i < (unsigned int)count; i++) {
        Entry* e = begin + i;
        int n = (int)(e->end - e->list);
        for (unsigned int j = 0; j < (unsigned int)n; j++) {
            Object* o = e->list[j];
            if (o) {
                o->vfunc_25();
            }
        }
    }
}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_27 (0x00683600, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00683600
// what: How many things the container holds in all: the sum of the sizes of the lists in its 16-byte groups.
// tool: Claude Fable 5.2

// renderer::DecalContainer::vfunc_27 (PC 0x00683600, 40 bytes)
namespace renderer {

struct Class_00683600_Group
{
    int m_Field00;
    void** m_Begin;          // +0x04
    void** m_End;            // +0x08
    int m_Field0C;
};

class DecalContainer
{
public:
    int vfunc_27();
    char m_pad00[0x44];
    Class_00683600_Group* m_Begin;   // +0x44
    Class_00683600_Group* m_End;     // +0x48
};

int DecalContainer::vfunc_27()
{
    int total = 0;
    unsigned int count = m_End - m_Begin;
    for (unsigned int i = 0; i < count; i++) {
        total += m_Begin[i].m_End - m_Begin[i].m_Begin;
    }
    return total;
}

}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_28 (0x00683630, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Searches each stored span for an element with the requested key and returns the first match, or null.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00683630.cpp --va 0x00683630 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_00683630@Obj
// bin: pc
// what: Searches each stored span for an element with the requested key and returns the first match, or null.
// va: 0x00683630
// tool: gpt-6.1-sol
// how: read

struct Elem { char pad[8]; int key; };
__forceinline Elem* find(Elem** cur,unsigned n,int key) {
 for(unsigned j=0;j<n;++j,++cur){Elem* e=*cur;if(e->key==key)return e;}
 return 0;
}
struct Entry { int key; Elem** begin; Elem** end; int cap; };
struct Unk_00683630_Span {
 Elem** unk00; /* off 0x0 */
 Elem** unk04; /* off 0x4 */
 char pad_08[8]; /* off 0x8 */
};
class Obj {
public:
 char pad[0x44]; Entry* begin; Entry* end;
 Elem* sub_00683630(int key);
};
Elem* Obj::sub_00683630(int key) {
 unsigned count=end-begin;
 unsigned i=0;
 if(count) {
  Unk_00683630_Span* s=(Unk_00683630_Span*)&(*(Entry* volatile*)&begin)->begin;
  do {
   Elem** cur=s->unk00;
   unsigned n=s->unk04-cur;
   Elem* e=find(cur,n,key);
   if(e)return e;
   ++i; ++s;
  } while(i<count);
 }
 return 0;
}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_29 (0x00683690, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up an element by a flat index across consecutive ranges or returns zero.
// ============================================================================
// bin: pc
// va: 0x00683690
// what: Looks up an element by a flat index across consecutive ranges or returns zero.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match sub_00683690
struct Range{int pad;int*begin,*end;int pad2;unsigned size()const{return end-begin;}};
struct Self{char pad[0x44];Range*begin,*end;int sub_00683690(unsigned);};
int Self::sub_00683690(unsigned index)
{
    unsigned count = end - begin;
    unsigned i = 0;
    if (count) {
        Range *const& ptr = begin;
        do {
            unsigned count_2 = ptr[i].size();
            if (index < count_2)
                return ptr[i].begin[index];
            index -= count_2;
            ++i;
        } while (i < count);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] renderer::DecalContainer::vfunc_16 (0x006ACFA0, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006ACFA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006ACFA0.cpp --va 0x006ACFA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_16@DecalContainer@renderer@@|vfunc_16@DecalContainer@renderer@' --size 24

// unit: byte twin of xb 0x00280730 (renderer::DecalContainer::vfunc_16): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as renderer::DecalContainer::vfunc_16 (Proto 0x002327D0), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::DecalContainer::vfunc_16 (Proto 0x00280730, 24 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace renderer {

class DecalContainer {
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
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

void DecalContainer::vfunc_16() {
    Object *value;

    value = (Object *)m_Field0C;
    if (value) {
        value->vfunc_01();
        m_Field0C = 0;
    }
}

} // namespace renderer

