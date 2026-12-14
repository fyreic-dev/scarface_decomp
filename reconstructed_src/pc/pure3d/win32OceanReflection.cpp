// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/win32OceanReflection.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::win32OceanReflection::vfunc_01 (0x006AE3C0, 37 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards the given value, plus a stored value, through a two-level object chain to a device method.
// ============================================================================
// bin: pc
// va: 0x006AE3C0
// what: Forwards the given value, plus a stored value, through a two-level object chain to a device method.
// tool: gemini-4 (high effort)
typedef void (__stdcall *VFunc65)(void*, int, int);

namespace pure3d {
class win32OceanReflection {
public:
    void* m_04;
    int m_08;
    int m_0C;

    virtual void vfunc_00() {}
    virtual void vfunc_01(int a);
};

void win32OceanReflection::vfunc_01(int a) {
    void* p = m_04;
    if (p) {
        void* p1 = *(void**)((char*)p + 0x21c);
        void* p2 = *(void**)((char*)p1 + 0x10);
        VFunc65 fn = (VFunc65)(*(void***)p2)[65];
        fn(p2, a, m_0C);
    }
}
}

// ============================================================================
// [VERIFIED] pure3d::win32OceanReflection::vfunc_00 (0x006AE3F0, 415 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs a callback using a texture render target, depth surface, and half-size viewport, then restores prior device state and releases surfaces.
// ============================================================================
// bin: pc
// va: 0x006AE3F0
// what: Runs a callback using a texture render target, depth surface, and half-size viewport, then restores prior device state and releases surfaces.
// tool: claude-haiku
// how: read

struct VP { unsigned long X, Y, Width, Height; float MinZ, MaxZ; };

struct ISurf {
    virtual long __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct ITex {
    virtual long __stdcall v0(); virtual long __stdcall v1(); virtual long __stdcall v2();
    virtual long __stdcall v3(); virtual long __stdcall v4(); virtual long __stdcall v5();
    virtual long __stdcall v6(); virtual long __stdcall v7(); virtual long __stdcall v8();
    virtual long __stdcall v9(); virtual long __stdcall v10(); virtual long __stdcall v11();
    virtual long __stdcall v12(); virtual long __stdcall v13(); virtual long __stdcall v14();
    virtual long __stdcall v15(); virtual long __stdcall v16(); virtual long __stdcall v17();
    virtual long __stdcall GetSurfaceLevel(unsigned int, ISurf**);
};
struct IDev {
    virtual long __stdcall v0(); virtual long __stdcall v1(); virtual long __stdcall v2();
    virtual long __stdcall v3(); virtual long __stdcall v4(); virtual long __stdcall v5();
    virtual long __stdcall v6(); virtual long __stdcall v7(); virtual long __stdcall v8();
    virtual long __stdcall v9(); virtual long __stdcall v10(); virtual long __stdcall v11();
    virtual long __stdcall v12(); virtual long __stdcall v13(); virtual long __stdcall v14();
    virtual long __stdcall v15(); virtual long __stdcall v16(); virtual long __stdcall v17();
    virtual long __stdcall v18(); virtual long __stdcall v19(); virtual long __stdcall v20();
    virtual long __stdcall v21(); virtual long __stdcall v22(); virtual long __stdcall v23();
    virtual long __stdcall v24(); virtual long __stdcall v25(); virtual long __stdcall v26();
    virtual long __stdcall v27(); virtual long __stdcall v28(); virtual long __stdcall v29();
    virtual long __stdcall v30(); virtual long __stdcall v31(); virtual long __stdcall v32();
    virtual long __stdcall v33(); virtual long __stdcall v34(); virtual long __stdcall v35();
    virtual long __stdcall v36();
    virtual long __stdcall SetRenderTarget(unsigned long, ISurf*);
    virtual long __stdcall GetRenderTarget(unsigned long, ISurf**);
    virtual long __stdcall SetDepthStencilSurface(ISurf*);
    virtual long __stdcall GetDepthStencilSurface(ISurf**);
    virtual long __stdcall v41(); virtual long __stdcall v42(); virtual long __stdcall v43();
    virtual long __stdcall v44(); virtual long __stdcall v45(); virtual long __stdcall v46();
    virtual long __stdcall SetViewport(const VP*);
    virtual long __stdcall GetViewport(VP*);
};
struct Display {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual int GetHeight();
    virtual int GetWidth();
    char pad[0xc];
    IDev* dev;
};
struct Renderer {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void SetFlag(int);
    char pad[0x218];
    Display* display;
};

extern "C" void __cdecl sub_005E1BB0(long);
extern "C" float DAT_007644ec;

struct RTTarget {
    int f0;
    Renderer* renderer;
    int f8;
    ITex* tex;
    ISurf* surf;
    ISurf* depth;
    void sub_006AE3F0(void (*cb)());
};

void RTTarget::sub_006AE3F0(void (*cb)())
{
    if (!cb)
        return;
    tex->GetSurfaceLevel(0, &surf);
    renderer->SetFlag(1);
    IDev* dev = renderer->display->dev;
    VP oldVp;
    dev->GetViewport(&oldVp);
    ISurf* oldRT;
    dev->GetRenderTarget(0, &oldRT);
    ISurf* oldDS;
    dev->GetDepthStencilSurface(&oldDS);
    VP vp;
    vp.X = 0;
    vp.Y = 0;
    vp.Width = (int)(renderer->display->GetWidth() * DAT_007644ec);
    vp.Height = (int)(renderer->display->GetHeight() * DAT_007644ec);
    vp.MinZ = 0.0f;
    vp.MaxZ = 1.0f;
    sub_005E1BB0(dev->SetRenderTarget(0, surf));
    sub_005E1BB0(dev->SetDepthStencilSurface(depth));
    dev->SetViewport(&vp);
    cb();
    dev->SetRenderTarget(0, oldRT);
    dev->SetDepthStencilSurface(oldDS);
    oldRT->Release();
    oldDS->Release();
    dev->SetViewport(&oldVp);
    renderer->SetFlag(0);
    surf->Release();
}

