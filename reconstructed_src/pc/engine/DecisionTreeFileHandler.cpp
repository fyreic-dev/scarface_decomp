// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DecisionTreeFileHandler.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DecisionTreeFileHandler::vfunc_04 (0x0047BB20, 647 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads a file, copies its payload, relocates five header pointers, registers it under its embedded key, and updates load status.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0047BB20.cpp --va 0x0047BB20 --bin pc --match sub_0047BB20
// bin: pc
// what: Loads a file, copies its payload, relocates five header pointers, registers it under its embedded key, and updates load status.
// va: 0x0047BB20
// tool: antigravity:gemini-4-neon-high
// how: read

extern "C" char DAT_00738958[];
extern "C" void __cdecl sub_006DCAE0(void** out, const char* filename, int, int, int, int, int, int);
extern "C" void __cdecl sub_006EA560();
extern "C" void __cdecl sub_006DECB0(const char* fmt, ...);
extern "C" unsigned int __cdecl sub_006DEBB0(unsigned int, unsigned int);
extern "C" void* __cdecl sub_006DC3E0(int, unsigned int, int);
extern "C" void __cdecl sub_006DC500(void*);
extern "C" void* __cdecl sub_0043CE20(unsigned int, int);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

class Class_00538290 {
public:
    void sub_00538290(unsigned __int64 key, void* data);
};

extern "C" Class_00538290* __cdecl sub_00537C90();

class Class_0043C730 {
public:
    __forceinline Class_0043C730(int v) { sub_0043C710(v); }
    ~Class_0043C730();
    void sub_0043C710(int);
    int m_Field00;
};

struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, unsigned int, int);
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
    virtual unsigned int v16();
    virtual unsigned int v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual bool v21();
    virtual void v22();
    virtual void v23();
    virtual bool v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(int);
};

struct Holder {
    int pad00[2];
    Iface* iface; // +0x08
};

struct FileReq {
    char filename[0x100]; // +0x00
    Holder* holder;       // +0x100
    char pad104[0xC];
    bool m110;            // +0x110
};

class LoadState {
public:
    void sub_006EB5D0(int);
};

struct Item20 {
    unsigned int m00;
    unsigned char m04;
    unsigned char m05;
    unsigned short m06;
    unsigned int m08;
    unsigned int m0C;
    unsigned int m10;
};

struct DataHeader {
    unsigned int* ptr00;    // +0x00
    unsigned int* ptr04;    // +0x04
    unsigned short count08; // +0x08
    unsigned short count0A; // +0x0A
    Item20* ptr0C;          // +0x0C
    unsigned short count10; // +0x10
    unsigned short pad12;   // +0x12
    unsigned int* ptr14;    // +0x14
    unsigned int* ptr18;    // +0x18
    unsigned short count1C; // +0x1C
};

__forceinline void FixPtr(void* field, void* base) {
    unsigned int v;
    memcpy(&v, field, 4);
    v += (unsigned int)base;
    memcpy(field, &v, 4);
}

void __stdcall sub_0047BB20(FileReq* a, LoadState* b) {
    if (!a || !b) {
        return;
    }

    Class_0043C730 g(10);
    Iface* obj = 0;

    if (a->holder) {
        obj = a->holder->iface;
        obj->v0();
    } else {
        sub_006DCAE0((void**)&obj, a->filename, 0, 0, 1, 0, 1, 1);
    }

    while (!obj->v21()) {
        if (!a->m110) {
            sub_006EA560();
        }
    }

    if (!obj->v24()) {
        b->sub_006EB5D0(5);
        obj->v1();
        obj = 0;
        sub_006DECB0(DAT_00738958, a->filename);
        return;
    }

    unsigned int fileSize = obj->v16();
    obj->v31(2);
    unsigned int align = obj->v17();
    unsigned int allocSize = sub_006DEBB0(fileSize + 1, align);
    char* buf = (char*)sub_006DC3E0(1, allocSize, 0x10);
    obj->v4(buf, allocSize, 1);

    while (!obj->v21()) {
        if (!a->m110) {
            sub_006EA560();
        }
    }

    obj->v1();

    char* p = buf + 8;
    unsigned __int64 key = *(unsigned __int64*)p;
    p += 8;
    unsigned int dataSize = (unsigned int)((buf + fileSize) - p);
    DataHeader* hdr = (DataHeader*)sub_0043CE20(dataSize, 10);
    memcpy(hdr, p, dataSize);
    sub_006DC500(buf);

    FixPtr(&hdr->ptr00, hdr);
    FixPtr(&hdr->ptr04, hdr);
    FixPtr(&hdr->ptr0C, hdr);
    FixPtr(&hdr->ptr14, hdr);
    FixPtr(&hdr->ptr18, hdr);

    for (int i = 0; i < hdr->count08; ++i) {
        hdr->ptr00[i] = hdr->ptr00[i];
    }
    for (int i = 0; i < hdr->count0A; ++i) {
        hdr->ptr04[i] = hdr->ptr04[i];
    }
    for (int i = 0; i < hdr->count1C; ++i) {
        hdr->ptr14[i] = hdr->ptr14[i];
    }
    for (int i = 0; i < hdr->count10; ++i) {
        Item20* item = &hdr->ptr0C[i];
        item->m00 = item->m00;
        item->m04 = item->m04;
        volatile unsigned char tmp = item->m05;
        item->m08 = item->m08;
        item->m0C = item->m0C;
        item->m10 = item->m10;
    }

    sub_00537C90()->sub_00538290(key, hdr);
    b->sub_006EB5D0(3);
}

