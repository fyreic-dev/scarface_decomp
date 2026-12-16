// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/StatePropWaterCollisionBehaviour.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropWaterCollisionBehaviour::vfunc_02 (0x0060CAF0, 12 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// StatePropWaterCollisionBehaviour::vfunc_02 (PC 0x0060CAF0, 12 bytes)
// Puts the behaviour back into its idle state: clears the flag at +0x0C and
// stores the sentinel -1.0f in the float at +0x10.

class StatePropWaterCollisionBehaviour
{
public:
    // Slot 0. The matched PC vfunc_00 (0x0060CDB0) is the scalar deleting
    // destructor: it runs the destructor body, frees `this` when (flags & 1)
    // is set, and returns `this`. That is why it is declared as the destructor.
    virtual ~StatePropWaterCollisionBehaviour();

    // Slot 1. Nothing here shows what it does, so the stand-in stays.
    virtual void vfunc_01();

    // Slot 2. This function.
    virtual void vfunc_02();

    char m_pad04[0x8];  // +0x04, not touched here

    // +0x0C. A one-byte flag (byte store of 0). Its meaning is not shown by
    // this function, so the stand-in name stays.
    bool m_Field0C;
    char m_pad0D[0x3];  // +0x0D, alignment

    // +0x10. A float that is set to -1.0f here (0xBF800000). What it measures
    // is not shown by this function, so the stand-in name stays.
    float m_Field10;
};

void StatePropWaterCollisionBehaviour::vfunc_02()
{
    m_Field0C = false;
    m_Field10 = -1.0f;
}

// ============================================================================
// [VERIFIED] StatePropWaterCollisionBehaviour::vfunc_00 (0x0060CDB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropWaterCollisionBehaviour::vfunc_00 (0x0060CDB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060CDD0(void);
extern "C" void __cdecl sub_0043CE70(int);

class StatePropWaterCollisionBehaviour
{
public:
    virtual StatePropWaterCollisionBehaviour* vfunc_00(int a1);
};

StatePropWaterCollisionBehaviour* StatePropWaterCollisionBehaviour::vfunc_00(int a1)
{
    sub_0060CDD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] StatePropWaterCollisionBehaviour::vfunc_04 (0x0060CF10, 525 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates an entity below a sampled surface, sets its direction and timer, triggers an optional explosion, then follows the surface height.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060CF10.cpp --va 0x0060CF10 --bin pc --match sub_0060CF10@Ctx
// bin: pc
// what: Activates an entity below a sampled surface, sets its direction and timer, triggers an optional explosion, then follows the surface height.
// va: 0x0060CF10
// tool: gpt-6.3-astra
// how: read

extern "C" float DAT_0072F994;
struct Vec{float x,y,z;float sub_006605D0();};
struct Matrix{float m[16];};
struct Meta{char pad[0xd0];int value;};
struct Entity{virtual void v0();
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
virtual void setPos(const Vec&);
virtual void setDir(const Vec&);
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39();
virtual void v40();
virtual void v41();
virtual void v42();
virtual void v43();
virtual void v44();
virtual void v45();
virtual void v46();
virtual void v47();
virtual void v48();
virtual void v49();
virtual void v50();
virtual void v51();
virtual void v52();
virtual void v53();
virtual void v54();
virtual void v55();
virtual void v56();
virtual void v57();
virtual void v58();
virtual void v59();
virtual void v60();
virtual void v61();
virtual void v62();
virtual void v63();
virtual void sample(float,float,float*,Vec*);
 char pad4[12];int id;char pad14[0x20];Matrix transform;char pad74[0x54];Meta* meta;
 Matrix* getMatrix(){return &transform;}
 void sub_0060AA20();
};
extern "C" Entity* sub_00443A00(int);
extern "C" Entity* sub_0060AA90();
extern "C" bool sub_00402A40(float,float,float);
struct ExplosionTemplate{void Explode(const Matrix&,int,float,int,int,int);};
struct Handle {int value;Entity* get(){return sub_00443A00(value);}};
struct Settings{float threshold,delay,offset;Handle explosion;};
struct Frame{char pad[12];float dt;};
struct Ctx{int pad;int id;Settings* settings;bool active;char padD[3];float timer;void sub_0060CF10(Frame*);};
void Ctx::sub_0060CF10(Frame* frame){
 if(!sub_00443A00(id)||!settings)return;
 if(timer>=DAT_0072F994){timer-=frame->dt;if(timer<=DAT_0072F994)sub_00443A00(id)->sub_0060AA20();}
 Entity* world=sub_0060AA90();
 if(world == 0)return;
 register Matrix* mat=sub_00443A00(id)->getMatrix();
 Vec normal;float& height=*(float*)&frame;
 if(!active){
 world->sample(mat->m[12],mat->m[14],&height,&normal);
 if(mat->m[13]+settings->threshold<height){
 active=true;
 Meta* meta=sub_00443A00(id)->meta;
 unsigned int arg=0;if(meta)arg=meta->value;
 Vec dir;
 if(sub_00402A40(mat->m[5],0.0f,0.00001f)){dir.x=mat->m[4];dir.z=mat->m[6];}
 else {dir.x=mat->m[8];dir.z=mat->m[10];}
 dir.y=0;
 dir.sub_006605D0();
 sub_00443A00(id)->setDir(dir);
 timer=settings->delay;
 if(settings->explosion.get()){
 Matrix copy=*mat;
 copy.m[13]=height;
 int source=sub_00443A00(id)->id;((ExplosionTemplate*)settings->explosion.get())->Explode(copy,arg,1.0f,source,0,0);
 }
 }
 }else{
 Vec p=*(Vec*)&mat->m[12];
 world->sample(p.x,p.z,&height,&normal);
 p.y=height+settings->offset;
 sub_00443A00(id)->setPos(p);
 }
}

