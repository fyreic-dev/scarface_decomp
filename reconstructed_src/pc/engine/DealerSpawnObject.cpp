// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DealerSpawnObject.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_37 (0x005F7BE0, 72 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: For each of four flagged slots, notifies the object and clears its flag, decreasing the pending count.
// ============================================================================
// bin: pc
// va: 0x005F7BE0
// what: For each of four flagged slots, notifies the object and clears its flag, decreasing the pending count.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F7BE0.cpp --va 0x005F7BE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@DealerSpawnObject@@|vfunc_37@DealerSpawnObject@' --size 72

// unit: same source as xb 0x001DF400 (sub_001DF400): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_005F7BE0 (0x001DF400, 73 bytes)

struct Object {
    void sub_005F76A0(int);
};

class Class_005F7BE0 {
  public:
    void sub_005F7BE0();
    char m_pad00[0x7C];   /* off 0x00 */
    Object *m_Field7C[4]; /* off 0x7C */
    bool m_Field8C[4];    /* off 0x8C */
    char m_pad90[0x4];    /* off 0x90 */
    int m_Field94;        /* off 0x94 */
};

void Class_005F7BE0::sub_005F7BE0() {
    if (m_Field94 > 0) {
        for (int i = 0; i < 4; i++) {
            if (m_Field8C[i]) {
                Object *ptr = m_Field7C[i];
                ptr->sub_005F76A0(8);
                m_Field8C[i] = false;
                m_Field94--;
            }
        }
    }
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_39 (0x005F7C30, 9 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CallForVehicleSpawnObject::vfunc_39 (0x001D8FB0), which was matched first;
// its addresses and names were swapped for this function's.
// DealerSpawnObject::vfunc_39 (0x005F7C30, 9 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00750FA0;

class DealerSpawnObject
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
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual float vfunc_39(int a1, int a2);
};

float DealerSpawnObject::vfunc_39(int a1, int a2)
{
    return DAT_00750FA0;
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_40 (0x005F7C40, 54 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F7C40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F7C40.cpp --va 0x005F7C40 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_40@DealerSpawnObject@@|vfunc_40@DealerSpawnObject@' --size 54

// unit: same source as xb 0x001DE940 (DealerSpawnObject::vfunc_40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// DealerSpawnObject::vfunc_40 (0x001DE940, 64 bytes)

class DealerSpawnObject {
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
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual int vfunc_40(int a1, int a2);
    char m_pad04[0x94];
    int m_Field98; // +0x98
    int m_Field9C; // +0x9C
};

int DealerSpawnObject::vfunc_40(int arg0, int arg1) {
    int index;
    int *slot;

    m_Field98 -= 1;
    index = 0;
    slot = &m_Field9C;
    do {
        if (*slot == arg0) {
            (&m_Field9C)[index] = 0;
            return index;
        }
        index++;
        slot++;
    } while (index < 3);
    return index;
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_42 (0x005F7CF0, 58 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when any active entry in the list has its flag bit set.
// ============================================================================
// bin: pc
// va: 0x005F7CF0
// what: Returns true when any active entry in the list has its flag bit set.
// how: read
// tool: gemini-4 (high effort)
struct Item_005F7CF0
{
    char m_pad00[0x16];
    unsigned char m_Field16 : 7; // +0x16
};

class Class_005F7CF0
{
public:
    bool sub_005F7CF0();
    char m_pad00[0x7C];
    Item_005F7CF0* m_Field7C[4]; // +0x7C
    unsigned char m_Field8C[4];  // +0x8C
    int m_Field90;               // +0x90
};

bool Class_005F7CF0::sub_005F7CF0()
{
    bool found = false;
    for (int i = 0; i < m_Field90; i++)
    {
        if (m_Field8C[i] && m_Field7C[i]->m_Field16)
        {
            found = true;
            break;
        }
    }
    return found;
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_00 (0x005F7DF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// DealerSpawnObject::vfunc_00 (0x005F7DF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BF44[];

class DealerSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* DealerSpawnObject::vfunc_00()
{
    return DAT_0082BF44;
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_41 (0x005F7FC0, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Marks the given object position as a place not to spawn.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005F7FC0.cpp --va 0x005F7FC0 --bin pc --match '?sub_005F7FC0@'
// bin: pc
// va: 0x005F7FC0
// what: Marks the given object position as a place not to spawn.
// how: clean room, written from docs/cleanroom/SPEC-054-spawn-objects-instances-markers-sounds-and-world-objects.md
// tool: claude-opus-5-5

namespace math
{
    class Vector
    {
    public:
        float x, y, z;
    };
}

class Class_005F7FC0
{
public:
    char m_pad00[0x64];
    math::Vector m_Position;            // +0x64
};

class DealerSpawnObject
{
public:
    void DontSpawnHere(math::Vector position);
    void sub_005F7FC0(Class_005F7FC0* object, int unused);
};

void DealerSpawnObject::sub_005F7FC0(Class_005F7FC0* object, int unused)
{
    DontSpawnHere(object->m_Position);
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_01 (0x005F7FF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DealerSpawnObject::vfunc_01 (0x005F7FF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F7E00(void);
extern "C" void __cdecl sub_0043CE70(int);

class DealerSpawnObject
{
public:
    virtual void vfunc_00();
    virtual DealerSpawnObject* vfunc_01(int a1);
};

DealerSpawnObject* DealerSpawnObject::vfunc_01(int a1)
{
    sub_005F7E00();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_38 (0x005F8010, 1087 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads four resources, expires saved points, searches for a nearby point clear of actors and saved points, and refreshes or disables the object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005F8010.cpp --va 0x005F8010 --bin pc --match sub_005F8010@Self
// bin: pc
// what: Loads four resources, expires saved points, searches for a nearby point clear of actors and saved points, and refreshes or disables the object.
// va: 0x005F8010
// tool: gpt-6.2-sol
// how: read

struct Vec{float x,y,z;Vec(){}Vec(float a,float b,float c):x(a),y(b),z(c){} Vec operator-(const Vec&v)const{return Vec(x-v.x,y-v.y,z-v.z);}float square()const{return x*x+y*y+z*z;}void zero(){x=0;y=0;z=0;}};
struct Actor{char pad[0x64];Vec position;};
struct Query{void sub_0063CF90(float);void sub_0063CFA0(float);bool sub_0063E7C0(int,int,const Vec*,Vec*,Vec*,int,int);};
struct Factory{void*sub_006027F0(const char*,int);};
extern "C" Factory* DAT_0082C020;
extern "C" bool DAT_0082BA84;
extern "C" char DAT_0075BCF4[],DAT_0075BCE4[],DAT_0075BCD4[],DAT_0075BCC4[];
extern "C" float DAT_0075BBCC,DAT_0074811C,DAT_0075BCC0,DAT_0075BCBC,DAT_00746124;
extern "C" bool sub_0063ED90();
extern "C" Query*sub_0063CEB0();
extern "C" bool sub_006043D0(int*,float);
struct Self{virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29();
virtual void v30();
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void disable();
virtual void v38();
virtual void v39();
virtual void v40();
virtual void v41();
virtual bool active();
char p4[0x73];unsigned char flags;bool ready;char p79[3];void*a,*b,*c,*d;int p8c,capacity,count,state;Actor*a0,*a1,*a2;Vec points[20];int times[20];
void sub_005F8010(const Vec*);void sub_005F7E50();void sub_005F7EB0(const Vec*,const Vec*);
};
void Self::sub_005F8010(const Vec* origin){
 if(!ready){
 a=DAT_0082C020->sub_006027F0(DAT_0075BCF4,2);
 b=DAT_0082C020->sub_006027F0(DAT_0075BCE4,2);
 c=DAT_0082C020->sub_006027F0(DAT_0075BCD4,2);
 d=DAT_0082C020->sub_006027F0(DAT_0075BCC4,2);
 if(a&&b&&c&&d){ready=true;capacity=4;}
 }
 if((flags&1)&&DAT_0082BA84&&!sub_0063ED90()){
 for(int i=0;i<20;++i){if(sub_006043D0(&times[i],600.f))points[i].zero();}
 if(state<3){
 /* @region R0104 */
 Query*query=sub_0063CEB0();
 if(query){
 query->sub_0063CF90(35.f);query->sub_0063CFA0(80.f);
 Vec best;best.zero();float scratch;float nearest=1.e12f;
 int types[3];types[0]=4;types[1]=5;types[2]=6;
 int costs[3];costs[0]=3000;costs[1]=6000;costs[2]=10000;
 /* @endregion */
 for(int i=0;i<3;++i){
 if(costs[i]>0){
 Vec point,extra;
 if(query->sub_0063E7C0(types[i],0,origin,&point,&extra,0,1)){
 float clearance=DAT_0075BBCC;
 if(a0){scratch=(point-a0->position).square();if(scratch<DAT_0075BBCC)clearance=scratch;}
 if(a1){scratch=(point-a1->position).square();if(scratch<clearance)clearance=scratch;}
 if(a2){scratch=(point-a2->position).square();if(scratch<clearance)clearance=scratch;}
 bool near=false;
 for(int j=0;j<20;++j){if(times[j]!=-1&&(point-points[j]).square()<DAT_0074811C){near=true;break;}}
 scratch=(point-*origin).square();
 if(scratch<nearest&&scratch>=DAT_0075BCC0&&clearance>DAT_0075BCBC&&!near){best=point;nearest=scratch;}
 }
 }
 }
 if(nearest<=DAT_00746124&&nearest>=DAT_0075BCC0){
 sub_005F7E50();
 if(count>0&&!active()){Vec direction(0,0,-1);sub_005F7EB0(&best,&direction);}
 goto refresh;
 }
 }
 }
 if(state==0){disable();return;}
 refresh:
 sub_005F7E50();
 }else disable();
}

// ============================================================================
// [VERIFIED] DealerSpawnObject::vfunc_45 (0x006E3EB0, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: DealerSpawnObject: Always returns 8.
// ============================================================================
// Same machine code as DealerSpawnObject::vfunc_43 (Proto 0x0021E9A0), which was matched first;
// its addresses and names were swapped for this function's.
// DealerSpawnObject::vfunc_45 (Proto 0x006E3EB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class DealerSpawnObject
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
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual int vfunc_45();
};

int DealerSpawnObject::vfunc_45()
{
    return 8;
}

