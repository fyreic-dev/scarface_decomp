// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/DisplayList.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DisplayList::vfunc_07 (0x00686060, 548 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores scene references and a combined matrix, invokes matching callbacks for each item, and restores temporary item modifications.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00686060.cpp --va 0x00686060 --bin pc --match sub_00686060@Manager
// bin: pc
// what: Stores scene references and a combined matrix, invokes matching callbacks for each item, and restores temporary item modifications.
// va: 0x00686060
// tool: gpt-6.1-sol
// how: read

struct Matrix{float m[16];void sub_006614D0(const Matrix*,const Matrix*);};
struct Vec{float x,y,z;void sub_006606D0(const Matrix*);__forceinline Vec& operator=(const Vec& b){x=b.x;y=b.y;z=b.z;return *this;}};
struct Ref{virtual void AddRef();virtual void Release();};
struct Modifier{virtual void a();virtual void b();virtual void c();virtual void d();virtual int Apply(int);virtual int Undo(int);};
struct Item {
 virtual void a();virtual void b();virtual void c();virtual void d();virtual void e();virtual void f();virtual void g();virtual unsigned Mask();virtual void i();virtual int Get();virtual void Set(int);
 int sub_006E9820();
};
struct Ent{Item* item;int pad[3];};
struct Scene:Ref {char pad[8];Modifier* modifier;char pad2[0x2c];int id;Scene* root;Ent* begin;Ent* end;};
struct Aux {char pad[0x3c];Vec pos;void sub_00438400(Scene*);};
struct Camera{char pad[0x30];Vec pos;};
struct CameraGetter{Camera* sub_0067E7E0();};
struct Globals{int p;CameraGetter* camera;};
struct Renderer {virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void f11();virtual void f12();virtual void f13();virtual void f14();virtual void f15();virtual void f16();virtual void f17();virtual void f18();virtual void f19(); virtual const Matrix* GetMatrix(int);};
struct RenderGlobal{Renderer* renderer;};
extern "C" Globals* DAT_0083168C;
extern "C" RenderGlobal* DAT_00831688;
template<class T> struct Ptr{
 T* p;
 __forceinline void operator=(T* q){if(q)q->AddRef();if(p)p->Release();p=q;}
};
struct Slot{Matrix matrix;Ptr<Scene> scene;Ptr<Ref> other;};
struct Callback {
 virtual void a();virtual void b();virtual void c();virtual void d();virtual void e();virtual void f();virtual void g();virtual void Run(Slot*,unsigned,int);
 int pad;unsigned char active;char pad2[3];unsigned mask;int id;
};
struct Manager {int pad[3];unsigned count,index;Aux* aux;Callback** callbacks;int p1,p2;Slot* slots;void sub_00686060(Scene*,const Matrix*,Ref*);};
void Manager::sub_00686060(Scene* scene,const Matrix* matrix,Ref* other){
 if(aux && scene->root==scene){
  Vec position=DAT_0083168C->camera->sub_0067E7E0()->pos;
  if(matrix)position.sub_006606D0(matrix);
  aux->pos=position;aux->sub_00438400(scene->root);
 }
 if(matrix){Matrix& dst=slots[index].matrix;dst.sub_006614D0(matrix,DAT_00831688->renderer->GetMatrix(0));}
 else {Matrix& dst=slots[index].matrix;dst=*DAT_00831688->renderer->GetMatrix(0);}
 slots[index].scene=scene;
 slots[index].other=other;
 int id=scene->id;
 unsigned n=scene->end-scene->begin;
 for(unsigned i=0;i<n;i++){
  Item* item=scene->begin[i].item;
  Modifier* mod=scene->modifier;
  if(mod)item->Set(mod->Apply(item->Get()));
  for(unsigned j=0;j<count;j++){
   if(callbacks[j]->active==1){
    unsigned mask=callbacks[j]->mask;
    if(mask & item->Mask()){
     int key=callbacks[j]->id;
     if(key==item->sub_006E9820())callbacks[j]->Run(&slots[index],i,id);
    }
   }
  }
  mod=scene->modifier;
  if(mod)item->Set(mod->Undo(item->Get()));
 }
 ++index;
}

// ============================================================================
// [VERIFIED] pure3d::DisplayList::vfunc_09 (0x00686410, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00686410
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00686410.cpp --va 0x00686410 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@DisplayList@pure3d@@|vfunc_09@DisplayList@pure3d@' --size 49

// Same machine code as sub_00217000 (Proto 0x00217000), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00686410 (Proto 0x00686410, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00686410 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
};

class Class_00686410 {
  public:
    void sub_00686410();
    char m_pad00[0xC];        // +0x00
    unsigned int m_Field0C;   // +0x0C
    char m_pad10[0x8];        // +0x10
    Unk_00686410 **m_Field18; // +0x18
};

void Class_00686410::sub_00686410() {
    int index;

    index = 0;
    if (m_Field0C > 0) {
        do {
            Unk_00686410 *ptr = m_Field18[index];
            ptr->vfunc_04();
            ptr = m_Field18[index];
            ptr->vfunc_05();
            index += 1;
        } while ((unsigned int)index < (unsigned int)m_Field0C);
    }
}

// ============================================================================
// [VERIFIED] pure3d::DisplayList::vfunc_03 (0x00686610, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::DisplayList::vfunc_03 (0x00686610, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006864E0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class DisplayList
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DisplayList* vfunc_03(int a1);
};

DisplayList* DisplayList::vfunc_03(int a1)
{
    sub_006864E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

