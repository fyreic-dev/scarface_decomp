// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dContext.cpp (114 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 114 of 122 functions matched (93.44%). NOT COMPLETE YET.
// The 8 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_05 (0x0064B1B0, 43 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 5: ends the frame: 0x652BC0, 0x649640 of the part +0x218, 0x658E60, then device EndScene.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B1B0.cpp --va 0x0064B1B0 --bin pc --match sub_0064B1B0
// bin: pc
// va: 0x0064B1B0
// what: pure3d::d3dContext slot 5: ends the frame: 0x652BC0, 0x649640 of the part +0x218, 0x658E60, then device EndScene.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064B1B0();
        void sub_00652BC0();
        void sub_00658E60();
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064B1B0()
{
    sub_00652BC0();
    m_Field218->sub_00649640();
    sub_00658E60();
    m_Field230->EndScene();
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_131 (0x0064B1E0, 61 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: marks light n changed (+0x4E0, +0x4D8[n]); with the flag copies the matrix of slot 22 to +0x2D8[n] (label: mark context light dirty).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B1E0.cpp --va 0x0064B1E0 --bin pc --match sub_0064B1E0
// bin: pc
// va: 0x0064B1E0
// what: pure3d::d3dContext: marks light n changed (+0x4E0, +0x4D8[n]); with the flag copies the matrix of slot 22 to +0x2D8[n] (label: mark context light dirty).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual d3dContext_Matrix* vfunc_22();
        void sub_0064B1E0(int light, bool copy);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_0064B1E0(int light, bool copy)
{
    m_Field4E0 = true;
    m_Field4D8[light] = true;
    if (copy) {
        m_Field2D8[light] = *vfunc_22();
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_127 (0x0064B440, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | 1 external relocation(s) unchecked
// What it does: pure3d::d3dContext: reads the performance counter (QueryPerformanceCounter) into the 64-bit member at +0x4E8.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B440.cpp --va 0x0064B440 --bin pc --match sub_0064B440
// bin: pc
// va: 0x0064B440
// what: pure3d::d3dContext: reads the performance counter (QueryPerformanceCounter) into the 64-bit member at +0x4E8.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        int sub_0064B440();
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

union _LARGE_INTEGER;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* count);

int pure3d::d3dContext::sub_0064B440()
{
    return QueryPerformanceCounter((_LARGE_INTEGER*)&m_Field4E8);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_128 (0x0064B450, 60 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 1 external relocation(s) unchecked
// What it does: pure3d::d3dContext: returns the time since the counter stored at +0x4E8 (QueryPerformanceCounter) times the scale at +0x4F0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B450.cpp --va 0x0064B450 --bin pc --match sub_0064B450
// bin: pc
// va: 0x0064B450
// what: pure3d::d3dContext: returns the time since the counter stored at +0x4E8 (QueryPerformanceCounter) times the scale at +0x4F0.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        float sub_0064B450();
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

union _LARGE_INTEGER;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* count);

float pure3d::d3dContext::sub_0064B450()
{
    __int64 now;
    QueryPerformanceCounter((_LARGE_INTEGER*)&now);
    return (float)(now - m_Field4E8) * m_Field4F0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_132 (0x0064B580, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::InstanceRenderable::vfunc_10 (0x00054F90), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_132 (0x0064B580, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00652BC0(void);

namespace pure3d {

class d3dContext
{
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
};

void d3dContext::vfunc_132()
{
    sub_00652BC0();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_133 (0x0064B590, 74 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: allocates 0x484 bytes (0x43CE00), sets it up (0x6A0FB0), keeps it in 0x8309FC, calls 0x69F8C0; returns it.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B590.cpp --va 0x0064B590 --bin pc --match sub_0064B590
// bin: pc
// va: 0x0064B590
// what: pure3d::d3dContext: allocates 0x484 bytes (0x43CE00), sets it up (0x6A0FB0), keeps it in 0x8309FC, calls 0x69F8C0; returns it.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void* sub_0064B590();
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

extern "C" void* __cdecl sub_0043CE00(unsigned int size);   // allocate

class Class_006A0FB0
{
public:
    Class_006A0FB0* sub_006A0FB0();
};

extern "C" Class_006A0FB0* DAT_008309FC;
extern "C" void __cdecl sub_0069F8C0(pure3d::d3dContext* context);

void* pure3d::d3dContext::sub_0064B590()
{
    void* memory = sub_0043CE00(0x484);
    DAT_008309FC = memory ? ((Class_006A0FB0*)memory)->sub_006A0FB0() : 0;
    sub_0069F8C0(this);
    return DAT_008309FC;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_32 (0x0064B5E0, 85 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Selects the supplied or default object, optionally adjusts state from its flag, forwards five parameters, and returns the linked handler.
// ============================================================================
// bin: pc
// va: 0x0064B5E0
// what: Selects the supplied or default object, optionally adjusts state from its flag, forwards five parameters, and returns the linked handler.
// tool: gpt-6.1-sol
// how: read

#define V(n) virtual void v##n(void);

struct Object
{
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22)
    virtual bool v23(void);
};

class Class_0064B220 { public: void sub_0064B220(bool); };
class Class_00657C20 { public: int sub_00657C20(int, int, int, int, int); };

class Class_0064B5E0
{
public:
    int sub_0064B5E0(int a1, int a2, int a3, int a4, int a5);
    char m_pad00[0x228];
    int m_Field228;
    char m_pad22C[0xA4];
    int m_Field2D0;
    char m_pad2D4[0x20C];
    bool m_Field4E0;
};

int Class_0064B5E0::sub_0064B5E0(int a1, int a2, int a3, int a4, int a5)
{
    int r = a1;
    if (!a1) {
        r = m_Field228;
    }
    if (m_Field4E0) {
        ((Class_0064B220*)this)->sub_0064B220(((Object*)r)->v23());
    }
    ((Class_00657C20*)m_Field2D0)->sub_00657C20(a2, a3, r, a4, a5);
    return m_Field2D0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_33 (0x0064B640, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_33 (0x00265A50), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_33 (0x0064B640, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field2D0
{
    void sub_00657E30();
};

namespace pure3d {

class d3dContext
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
    virtual void vfunc_33(int a1);
    char m_pad04[0x2CC];
    Field2D0* m_Field2D0; // +0x2D0
};

void d3dContext::vfunc_33(int a1)
{
    m_Field2D0->sub_00657E30();
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_34 (0x0064B650, 237 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles a special object directly, otherwise sets state and a three-value property and iterates its passes while invoking a draw handler.
// ============================================================================
// bin: pc
// va: 0x0064B650
// what: Handles a special object directly, otherwise sets state and a three-value property and iterates its passes while invoking a draw handler.
// tool: gpt-6.1-sol
// how: read

#define F(n) virtual int f##n(void);
extern "C" void* sub_007027CC(int a, int b, void* c, void* d, int e);
extern "C" char DAT_007EC198;
extern "C" char DAT_007EC1B8;

struct Self {
  F(0) F(1) F(2) F(3) F(4) F(5) F(6) F(7) F(8)
  virtual int v9(int a, int* b);
  F(10)
  virtual int v11(void);
  virtual int v12(int a);
  F(13) F(14)
  virtual void v15(void);
  F(16) F(17) F(18)
  virtual void v19(int a, int b);
  F(20) F(21) F(22)
  virtual bool v23(void);
  F(24)
  virtual void v25(void);
  F(26) F(27) F(28) F(29) F(30) F(31) F(32) F(33) F(34) F(35)
  F(36) F(37) F(38) F(39) F(40) F(41) F(42) F(43) F(44) F(45)
  F(46) F(47) F(48) F(49) F(50) F(51) F(52) F(53) F(54)
  virtual void v55(int a, int* b);
  F(56) F(57) F(58) F(59) F(60) F(61) F(62) F(63) F(64) F(65)
  F(66) F(67) F(68) F(69) F(70) F(71) F(72) F(73) F(74) F(75)
  F(76) F(77) F(78) F(79) F(80) F(81) F(82) F(83) F(84) F(85)
  F(86) F(87) F(88) F(89) F(90) F(91) F(92) F(93) F(94) F(95)
  F(96) F(97) F(98) F(99) F(100) F(101) F(102) F(103) F(104) F(105)
  F(106)
  virtual bool v107(void);
  virtual int v108(void);
  char p0[0x228 - 4];
  Self* p228;
  char p1[0x4e0 - 0x22c];
  unsigned char b4e0;
  void sub_0064B650(int a1, int a2);
  void sub_0064B220(bool a);
  void sub_00652B40(void);
  void sub_0065AE40(int a);
};

void Self::sub_0064B650(int a1, int a2) {
  int buf[3];
  if (this->v107()) {
    this->v19(0, this->v108());
  }
  void* r = sub_007027CC(a1, 0, &DAT_007EC198, &DAT_007EC1B8, 0);
  if (r) {
    ((Self*)r)->sub_0065AE40(0);
    return;
  }
  Self* esi = (Self*)a1;
  if (!esi) esi = this->p228;
  if (this->b4e0) {
    this->sub_0064B220(esi->v23());
  }
  this->v55(0, &buf[0]);
  esi->v9(0x5654494c, &buf[0]);
  if ((unsigned char)esi->v23()) esi->v25();
  for (int i = 0; i < esi->v11(); ++i) {
    esi->sub_00652B40();
    esi->v12(i);
    ((Self*)a2)->v15();
  }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_43 (0x0064B850, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 43: base version 0x659410, then device SetRenderState(139, value) (label: set context ambient light).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B850.cpp --va 0x0064B850 --bin pc --match sub_0064B850
// bin: pc
// va: 0x0064B850
// what: pure3d::d3dContext slot 43: base version 0x659410, then device SetRenderState(139, value) (label: set context ambient light).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064B850(unsigned int value);
        void sub_00659410(unsigned int value);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064B850(unsigned int value)
{
    sub_00659410(value);
    m_Field230->SetRenderState(139, value);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_111 (0x0064B8C0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: stores a flag at +0x538.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B8C0.cpp --va 0x0064B8C0 --bin pc --match sub_0064B8C0
// bin: pc
// va: 0x0064B8C0
// what: pure3d::d3dContext: stores a flag at +0x538.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void sub_0064B8C0(bool value);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void pure3d::d3dContext::sub_0064B8C0(bool value)
{
    m_Field538 = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_64 (0x0064B8D0, 95 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Packs four switches into a mask and applies it to render state.
// ============================================================================
// bin: pc
// va: 0x0064B8D0
// what: Packs four switches into a mask and applies it to render state.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match sub_0064B8D0
struct Obj;
struct Table {void*pad[57];void(__stdcall*call)(Obj*,int,unsigned);};
struct Obj{Table*vt;};
struct Self{char pad[0x230];Obj*obj;void sub_00659B20(int,int,int,int);void sub_0064B8D0(int,int,int,int);};
void Self::sub_0064B8D0(int a,int b,int c,int d){
 sub_00659B20(a,b,c,d);
 unsigned flags=0;if((unsigned char)a)flags=1;
 if((unsigned char)b)flags|=2;
 if((unsigned char)c)flags|=4;
 if((unsigned char)d)flags|=8;
 Obj*o=obj;o->vt->call(o,0xA8,flags);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_66 (0x0064B930, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 66: base version 0x659BB0, then device SetRenderState(7, value) (label: set context depth test).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B930.cpp --va 0x0064B930 --bin pc --match sub_0064B930
// bin: pc
// va: 0x0064B930
// what: pure3d::d3dContext slot 66: base version 0x659BB0, then device SetRenderState(7, value) (label: set context depth test).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064B930(bool on);
        void sub_00659BB0(bool on);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064B930(bool on)
{
    sub_00659BB0(on);
    m_Field230->SetRenderState(7, on);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_68 (0x0064B960, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 68: base version 0x659BD0, then device SetRenderState(23, value) (label: set context depth compare).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B960.cpp --va 0x0064B960 --bin pc --match sub_0064B960
// bin: pc
// va: 0x0064B960
// what: pure3d::d3dContext slot 68: base version 0x659BD0, then device SetRenderState(23, value) (label: set context depth compare).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064B960(int compare);
        void sub_00659BD0(int compare);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

extern "C" unsigned int DAT_007EBF00[];   // compare mode -> Direct3D compare function

void pure3d::d3dContext::sub_0064B960(int compare)
{
    sub_00659BD0(compare);
    m_Field230->SetRenderState(23, DAT_007EBF00[compare]);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_70 (0x0064B990, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 70: base version 0x659BF0, then device SetRenderState(14, value) (label: SetZWrite).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B990.cpp --va 0x0064B990 --bin pc --match sub_0064B990
// bin: pc
// va: 0x0064B990
// what: pure3d::d3dContext slot 70: base version 0x659BF0, then device SetRenderState(14, value) (label: SetZWrite).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064B990(bool on);
        void sub_00659BF0(bool on);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064B990(bool on)
{
    sub_00659BF0(on);
    m_Field230->SetRenderState(14, on);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_117 (0x0064B9C0, 48 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: stores the nearest and farthest depth in the viewport +0x238 and hands it to device SetViewport.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B9C0.cpp --va 0x0064B9C0 --bin pc --match sub_0064B9C0
// bin: pc
// va: 0x0064B9C0
// what: pure3d::d3dContext: stores the nearest and farthest depth in the viewport +0x238 and hands it to device SetViewport.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        long sub_0064B9C0(float nearest, float farthest);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

long pure3d::d3dContext::sub_0064B9C0(float nearest, float farthest)
{
    m_Field238.m_Field10 = nearest;
    m_Field238.m_Field14 = farthest;
    return m_Field230->SetViewport(&m_Field238);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_72 (0x0064B9F0, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 72: base version 0x659C10, then device SetRenderState(52, value) (label: set context stencil test).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064B9F0.cpp --va 0x0064B9F0 --bin pc --match sub_0064B9F0
// bin: pc
// va: 0x0064B9F0
// what: pure3d::d3dContext slot 72: base version 0x659C10, then device SetRenderState(52, value) (label: set context stencil test).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064B9F0(bool on);
        void sub_00659C10(bool on);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064B9F0(bool on)
{
    sub_00659C10(on);
    m_Field230->SetRenderState(52, on);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_74 (0x0064BA20, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 74: base version 0x659C30, then device SetRenderState(56, value) (label: set context stencil compare).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BA20.cpp --va 0x0064BA20 --bin pc --match sub_0064BA20
// bin: pc
// va: 0x0064BA20
// what: pure3d::d3dContext slot 74: base version 0x659C30, then device SetRenderState(56, value) (label: set context stencil compare).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064BA20(int compare);
        void sub_00659C30(int compare);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

extern "C" unsigned int DAT_007EBF00[];   // compare mode -> Direct3D compare function

void pure3d::d3dContext::sub_0064BA20(int compare)
{
    sub_00659C30(compare);
    m_Field230->SetRenderState(56, DAT_007EBF00[compare]);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_76 (0x0064BA50, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 76: base version 0x659C50, then device SetRenderState(57, value) (label: set context stencil reference).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BA50.cpp --va 0x0064BA50 --bin pc --match sub_0064BA50
// bin: pc
// va: 0x0064BA50
// what: pure3d::d3dContext slot 76: base version 0x659C50, then device SetRenderState(57, value) (label: set context stencil reference).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064BA50(unsigned int value);
        void sub_00659C50(unsigned int value);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064BA50(unsigned int value)
{
    sub_00659C50(value);
    m_Field230->SetRenderState(57, value);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_78 (0x0064BA80, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 78: base version 0x659C70, then device SetRenderState(58, value) (label: set context stencil read mask).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BA80.cpp --va 0x0064BA80 --bin pc --match sub_0064BA80
// bin: pc
// va: 0x0064BA80
// what: pure3d::d3dContext slot 78: base version 0x659C70, then device SetRenderState(58, value) (label: set context stencil read mask).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064BA80(unsigned int value);
        void sub_00659C70(unsigned int value);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064BA80(unsigned int value)
{
    sub_00659C70(value);
    m_Field230->SetRenderState(58, value);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_80 (0x0064BAB0, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 80: base version 0x659C90, then device SetRenderState(59, value) (label: set context stencil write mask).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BAB0.cpp --va 0x0064BAB0 --bin pc --match sub_0064BAB0
// bin: pc
// va: 0x0064BAB0
// what: pure3d::d3dContext slot 80: base version 0x659C90, then device SetRenderState(59, value) (label: set context stencil write mask).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064BAB0(unsigned int value);
        void sub_00659C90(unsigned int value);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_0064BAB0(unsigned int value)
{
    sub_00659C90(value);
    m_Field230->SetRenderState(59, value);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_82 (0x0064BAE0, 108 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Sets the stencil operation, then sends three stencil render states taken from a lookup table to the graphics device.
// ============================================================================
// bin: pc
// va: 0x0064BAE0
// what: Sets the stencil operation, then sends three stencil render states taken from a lookup table to the graphics device.
// tool: claude-haiku
extern "C" unsigned long DAT_007EBEE8[];

namespace pure3d {
class pddiBaseContext {
public:
    void sub_00659CB0(int a, int b, int c);
};
}

class IDev_0064BAE0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void __stdcall SetRenderState(unsigned long state, unsigned long value);
};

class Class_0064BAE0 {
public:
    void sub_0064BAE0(int a1, int a2, int a3);
    char m_pad[0x230];
    IDev_0064BAE0* m_Dev230;
};

void Class_0064BAE0::sub_0064BAE0(int a1, int a2, int a3)
{
    ((pure3d::pddiBaseContext*)this)->sub_00659CB0(a1, a2, a3);
    m_Dev230->SetRenderState(0x35, DAT_007EBEE8[a1]);
    m_Dev230->SetRenderState(0x36, DAT_007EBEE8[a2]);
    m_Dev230->SetRenderState(0x37, DAT_007EBEE8[a3]);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_84 (0x0064BB50, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 84: base version 0x659D10, then device SetRenderState(8, value) (label: set context fill mode).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BB50.cpp --va 0x0064BB50 --bin pc --match sub_0064BB50
// bin: pc
// va: 0x0064BB50
// what: pure3d::d3dContext slot 84: base version 0x659D10, then device SetRenderState(8, value) (label: set context fill mode).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064BB50(int compare);
        void sub_00659D10(int compare);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

extern "C" unsigned int DAT_007EBF20[];   // our mode -> the Direct3D value

void pure3d::d3dContext::sub_0064BB50(int compare)
{
    sub_00659D10(compare);
    m_Field230->SetRenderState(8, DAT_007EBF20[compare]);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_86 (0x0064BB80, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 86: 0x652BC0, base version 0x659D30, then device SetRenderState(28, on) (label: set context fog enabled).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BB80.cpp --va 0x0064BB80 --bin pc --match sub_0064BB80
// bin: pc
// va: 0x0064BB80
// what: pure3d::d3dContext slot 86: 0x652BC0, base version 0x659D30, then device SetRenderState(28, on) (label: set context fog enabled).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064BB80(bool on);
        void sub_00652BC0();
        void sub_00659D30(bool on);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_0064BB80(bool on)
{
    sub_00652BC0();
    sub_00659D30(on);
    m_Field230->SetRenderState(28, on);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_88 (0x0064BBB0, 113 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs two setup steps, then sends a fixed value and three arguments to a linked object through its virtual table.
// ============================================================================
// bin: pc
// va: 0x0064BBB0
// what: Runs two setup steps, then sends a fixed value and three arguments to a linked object through its virtual table.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0064BBB0.cpp --va 0x0064BBB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_88@d3dContext@pure3d@@|vfunc_88@d3dContext@pure3d@' --size 113

class Unk_0064BBB0_2;

struct Unk_0064BBB0_3 {
    char pad_00[0xe4];                                                /* off 0x0 */
    void(__stdcall *unkE4)(Unk_0064BBB0_2 *self, int arg0, int arg1); /* off 0xe4 */
};

class Unk_0064BBB0_2 {
  public:
    Unk_0064BBB0_3 *vtable; /* off 0x0 */
};

class Unk_0064BBB0 {
  public:
    void sub_00652BC0();
    void sub_00659D50(int arg0, int arg1, int arg2);
    void sub_0064BBB0(int arg0, int arg1, int arg2);

    char pad_00[0x230];     /* off 0x0 */
    Unk_0064BBB0_2 *unk230; /* off 0x230 */
};

void Unk_0064BBB0::sub_0064BBB0(int arg0, int arg1, int arg2) {
    sub_00652BC0();
    sub_00659D50(arg0, arg1, arg2);
    unk230->vtable->unkE4(unk230, 0x23, 3);
    unk230->vtable->unkE4(unk230, 0x22, arg0);
    unk230->vtable->unkE4(unk230, 0x24, arg1);
    unk230->vtable->unkE4(unk230, 0x25, arg2);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_95 (0x0064BD20, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_96 (Proto 0x00234DF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_95 (Proto 0x0064BD20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual int vfunc_95();
};

int d3dContext::vfunc_95()
{
    return 2048;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_134 (0x0064BD30, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: returns what 0x656C50 of the object at +0x2D4 gives (label: get context vertex declaration).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BD30.cpp --va 0x0064BD30 --bin pc --match sub_0064BD30
// bin: pc
// va: 0x0064BD30
// what: pure3d::d3dContext: returns what 0x656C50 of the object at +0x2D4 gives (label: get context vertex declaration).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void* sub_0064BD30();
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void* pure3d::d3dContext::sub_0064BD30()
{
    return m_Field2D4->sub_00656C50();
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_100 (0x0064BE30, 284 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the stored context value for a recognized key, otherwise delegates to a fallback that returns zero for key 256 or a global value.
// ============================================================================
// bin: pc
// va: 0x0064BE30
// what: Returns the stored context value for a recognized key, otherwise delegates to a fallback that returns zero for key 256 or a global value.
// tool: floor-recovery
// how: read

namespace pure3d
{
class pddiBaseContext
{
public:
    int sub_00659EA0(unsigned int key);
    int sub_0064BE30(unsigned int key);
};
}

#define PF(off) (*(int*)((char*)this + (off)))

int pure3d::pddiBaseContext::sub_0064BE30(unsigned int key) {
 switch(key) {
 case 0x101:return PF(0x4f8);
 case 0x102:return PF(0x4f4);
 case 0x106:return PF(0x508);
 case 0x103:return PF(0x50c);
 case 0x104:return PF(0x51c);
 case 0x107:return PF(0x510);
 case 0x10b:return PF(0x524);
 case 0x108:return PF(0x52c);
 case 0x200200:return PF(0x520);
 case 0x200300:return PF(0x518);
 case 0x400001:return PF(0x534);
 case 0x400002:return PF(0x514);
 case 0x500001:return PF(0x4fc);
 case 0x500004:return PF(0x500);
 case 0x500005:return PF(0x504);
 case 0x500006:return PF(0x528);
 default:return sub_00659EA0(key);
 }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_101 (0x0064BF50, 72 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// ============================================================================
// bin: pc
// va: 0x0064BF50
// what: Whether this Direct3D context has a given extension: yes for the eight it implements itself
// what: (0x101..0x103, 0x106, 0x200200, 0x200400, 0x500001, 0x500004); the base context answers the rest.
// tool: Claude Fable 5.2

// sub_0064BF50 (PC 0x0064BF50, 72 bytes)
namespace pure3d {

class pddiBaseContext
{
public:
    bool sub_00659EC0(unsigned int extension);   // pddiBaseContext::VerifyExtension
};

class d3dContext : public pddiBaseContext
{
public:
    bool VerifyExtension(unsigned int extension);
};

bool d3dContext::VerifyExtension(unsigned int extension)
{
    switch (extension) {
    case 0x101:
    case 0x102:
    case 0x103:
    case 0x106:
    case 0x200200:
    case 0x200400:
    case 0x500001:
    case 0x500004:
        return true;
    }
    return sub_00659EC0(extension);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_109 (0x0064BFA0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: stores a float at +0x53C.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BFA0.cpp --va 0x0064BFA0 --bin pc --match sub_0064BFA0
// bin: pc
// va: 0x0064BFA0
// what: pure3d::d3dContext: stores a float at +0x53C.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void sub_0064BFA0(float value);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void pure3d::d3dContext::sub_0064BFA0(float value)
{
    m_Field53C = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_110 (0x0064BFB0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: returns the float at +0x53C.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064BFB0.cpp --va 0x0064BFB0 --bin pc --match sub_0064BFB0
// bin: pc
// va: 0x0064BFB0
// what: pure3d::d3dContext: returns the float at +0x53C.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        float sub_0064BFB0();
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

float pure3d::d3dContext::sub_0064BFB0()
{
    return m_Field53C;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_92 (0x0064F930, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 92: stores a flag at +0x20C.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064F930.cpp --va 0x0064F930 --bin pc --match sub_0064F930
// bin: pc
// va: 0x0064F930
// what: pure3d::d3dContext slot 92: stores a flag at +0x20C.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void sub_0064F930(bool value);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void pure3d::d3dContext::sub_0064F930(bool value)
{
    m_Field20C = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_129 (0x0064F9E0, 51 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: hands the top of the chosen matrix stack to device SetTransform with the state from table 0x7EBEC8 (MatrixChanged).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064F9E0.cpp --va 0x0064F9E0 --bin pc --match sub_0064F9E0
// bin: pc
// va: 0x0064F9E0
// what: pure3d::d3dContext: hands the top of the chosen matrix stack to device SetTransform with the state from table 0x7EBEC8 (MatrixChanged).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_0064F9E0(int which);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

extern "C" unsigned int DAT_007EBEC8[];   // matrix stack -> Direct3D transform state

void pure3d::d3dContext::sub_0064F9E0(int which)
{
    d3dContext_MatrixStack* stack = m_Field124[which];
    m_Field230->SetTransform(DAT_007EBEC8[which], &stack->m_Field0C[stack->m_Field08]);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_62 (0x006503A0, 114 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably updates a flag and sends a lookup-table value to a linked object, depending on a display mode setting.
// ============================================================================
// bin: pc
// va: 0x006503A0
// what: Probably updates a flag and sends a lookup-table value to a linked object, depending on a display mode setting.
// tool: claude-haiku
extern "C" unsigned char DAT_00830a37;
extern "C" int DAT_007ebedc[];

typedef void(__stdcall *FN3)(void *, int, int);

struct Self {
    void sub_00659B00(int);
};

struct Unk_006503A0 {
    char pad_00[0x218]; /* off 0x0 */
    void *unk218;       /* off 0x218 */
    char pad_21c[0x14]; /* off 0x21c */
    void *unk230;       /* off 0x230 */
};

struct Unk_006503A0_2 {
    char pad_00[0x4];   /* off 0x0 */
    void *unk04;        /* off 0x4 */
    char pad_08[0x105]; /* off 0x8 */
    char unk10d;        /* off 0x10d */
};

struct Unk_006503A0_3 {
    void **vtable; /* off 0x0 */
};

extern "C" void __fastcall sub_006503A0(void *self, int unused, int arg) {
    Unk_006503A0 *s = (Unk_006503A0 *)self;
    int value;
    if (DAT_00830a37 != 0) {
        Unk_006503A0_2 *obj = (Unk_006503A0_2 *)s->unk218;
        if (obj->unk10d != 1) {
            obj->unk10d = 1;
            Unk_006503A0_3 *p = (Unk_006503A0_3 *)obj->unk04;
            FN3 fn = (FN3)p->vtable[57];
            fn(p, 0x16, 1);
        }
        value = 0;
    } else {
        value = arg;
    }
    ((Self *)self)->sub_00659B00(value);
    Unk_006503A0_2 *obj2 = (Unk_006503A0_2 *)s->unk218;
    if (obj2->unk10d == 0) {
        int value2 = DAT_007ebedc[value];
        Unk_006503A0_3 *o = (Unk_006503A0_3 *)s->unk230;
        FN3 fn = (FN3)o->vtable[57];
        fn(o, 0x16, value2);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_03 (0x00651BC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_03 (0x00651BC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0064F7F0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dContext
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual d3dContext* vfunc_03(int a1);
};

d3dContext* d3dContext::vfunc_03(int a1)
{
    sub_0064F7F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_119 (0x00654B10, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryPool::vfunc_07 (Proto 0x00239A70), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_119 (Proto 0x00654B10, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
{
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual int vfunc_119(int a1, int a2);
};

int d3dContext::vfunc_119(int a1, int a2)
{
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_37 (0x00658090, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_37 (Proto 0x00239A50), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_37 (Proto 0x00658090, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual int vfunc_37(int a1, int a2, int a3, int a4, int a5);
};

int d3dContext::vfunc_37(int a1, int a2, int a3, int a4, int a5)
{
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_120 (0x00658320, 2300 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Puts the rendering context back to its defaults: the camera view (90-degree field of view, 4:3 aspect, far plane 1000), render flags and eight light slots.
// ============================================================================
// bin: pc
// va: 0x00658320
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00658320.cpp --va 0x00658320 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_120@d3dContext@pure3d@@|vfunc_120@d3dContext@pure3d@' --size 2300

// origin-what: Puts the rendering context back to its defaults: the camera view (90-degree field of view, 4:3 aspect, far plane 1000), render flags and eight light slots.
// origin-tool: Claude Opus 5.5

// pure3d::d3dContext::vfunc_120 (PC 0x00658320, 2300 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: edi is not known here (left as 0).

struct Vector4
{
    float x, y, z, w;
    Vector4& Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; return *this; }
};

struct CameraState
{
    int m_Field00;
    int m_Field04;
    float m_Field08;
    float m_Field0C;
    float m_Field10;
    Vector4 m_Field14;
    Vector4 m_Field24;
};

struct Unk_00658320
{
    char pad_00[0x4]; /* off 0x0 */
    int field_04; /* off 0x4 */
    bool field_08; /* off 0x8 */
    char pad_09[0x3]; /* off 0x9 */
    int field_0C; /* off 0xC */
    bool field_10; /* off 0x10 */
    char pad_11[0x3]; /* off 0x11 */
    int field_14; /* off 0x14 */
    bool field_18; /* off 0x18 */
    bool field_19; /* off 0x19 */
    bool field_1A; /* off 0x1A */
    bool field_1B; /* off 0x1B */
};

struct Unk_00658320_2
{
    char pad_00[0x4]; /* off 0x0 */
    Vector4 field_04; /* off 0x4 */
    Vector4 field_14; /* off 0x14 */
    Vector4 field_24; /* off 0x24 */
    Vector4 field_34; /* off 0x34 */
    char pad_44[0x14]; /* off 0x44 */
    int field_58; /* off 0x58 */
    int field_5C; /* off 0x5C */
    int field_60; /* off 0x60 */
    int field_64; /* off 0x64 */
    int field_68; /* off 0x68 */
    int field_6C; /* off 0x6C */
    int field_70; /* off 0x70 */
    int field_74; /* off 0x74 */
    int field_78; /* off 0x78 */
    bool field_7C; /* off 0x7C */
    char pad_7D[0x3]; /* off 0x7D */
    Vector4 field_80; /* off 0x80 */
    Vector4 field_90; /* off 0x90 */
    Vector4 field_A0; /* off 0xA0 */
    Vector4 field_B0; /* off 0xB0 */
    char pad_C0[0x14]; /* off 0xC0 */
    int field_D4; /* off 0xD4 */
    int field_D8; /* off 0xD8 */
    int field_DC; /* off 0xDC */
    int field_E0; /* off 0xE0 */
    int field_E4; /* off 0xE4 */
    int field_E8; /* off 0xE8 */
    int field_EC; /* off 0xEC */
    int field_F0; /* off 0xF0 */
    int field_F4; /* off 0xF4 */
    bool field_F8; /* off 0xF8 */
    char pad_F9[0x3]; /* off 0xF9 */
    Vector4 field_FC; /* off 0xFC */
    Vector4 field_10C; /* off 0x10C */
    Vector4 field_11C; /* off 0x11C */
    Vector4 field_12C; /* off 0x12C */
    char pad_13C[0x14]; /* off 0x13C */
    int field_150; /* off 0x150 */
    int field_154; /* off 0x154 */
    int field_158; /* off 0x158 */
    int field_15C; /* off 0x15C */
    int field_160; /* off 0x160 */
    int field_164; /* off 0x164 */
    int field_168; /* off 0x168 */
    int field_16C; /* off 0x16C */
    int field_170; /* off 0x170 */
    bool field_174; /* off 0x174 */
    char pad_175[0x3]; /* off 0x175 */
    Vector4 field_178; /* off 0x178 */
    Vector4 field_188; /* off 0x188 */
    Vector4 field_198; /* off 0x198 */
    Vector4 field_1A8; /* off 0x1A8 */
    char pad_1B8[0x14]; /* off 0x1B8 */
    int field_1CC; /* off 0x1CC */
    int field_1D0; /* off 0x1D0 */
    int field_1D4; /* off 0x1D4 */
    int field_1D8; /* off 0x1D8 */
    int field_1DC; /* off 0x1DC */
    int field_1E0; /* off 0x1E0 */
    int field_1E4; /* off 0x1E4 */
    int field_1E8; /* off 0x1E8 */
    int field_1EC; /* off 0x1EC */
    bool field_1F0; /* off 0x1F0 */
    char pad_1F1[0x3]; /* off 0x1F1 */
    Vector4 field_1F4; /* off 0x1F4 */
    Vector4 field_204; /* off 0x204 */
    Vector4 field_214; /* off 0x214 */
    Vector4 field_224; /* off 0x224 */
    char pad_234[0x14]; /* off 0x234 */
    int field_248; /* off 0x248 */
    int field_24C; /* off 0x24C */
    int field_250; /* off 0x250 */
    int field_254; /* off 0x254 */
    int field_258; /* off 0x258 */
    int field_25C; /* off 0x25C */
    int field_260; /* off 0x260 */
    int field_264; /* off 0x264 */
    int field_268; /* off 0x268 */
    bool field_26C; /* off 0x26C */
    char pad_26D[0x3]; /* off 0x26D */
    Vector4 field_270; /* off 0x270 */
    Vector4 field_280; /* off 0x280 */
    Vector4 field_290; /* off 0x290 */
    Vector4 field_2A0; /* off 0x2A0 */
    char pad_2B0[0x14]; /* off 0x2B0 */
    int field_2C4; /* off 0x2C4 */
    int field_2C8; /* off 0x2C8 */
    int field_2CC; /* off 0x2CC */
    int field_2D0; /* off 0x2D0 */
    int field_2D4; /* off 0x2D4 */
    int field_2D8; /* off 0x2D8 */
    int field_2DC; /* off 0x2DC */
    int field_2E0; /* off 0x2E0 */
    int field_2E4; /* off 0x2E4 */
    bool field_2E8; /* off 0x2E8 */
    char pad_2E9[0x3]; /* off 0x2E9 */
    Vector4 field_2EC; /* off 0x2EC */
    Vector4 field_2FC; /* off 0x2FC */
    Vector4 field_30C; /* off 0x30C */
    Vector4 field_31C; /* off 0x31C */
    char pad_32C[0x14]; /* off 0x32C */
    int field_340; /* off 0x340 */
    int field_344; /* off 0x344 */
    int field_348; /* off 0x348 */
    int field_34C; /* off 0x34C */
    int field_350; /* off 0x350 */
    int field_354; /* off 0x354 */
    int field_358; /* off 0x358 */
    int field_35C; /* off 0x35C */
    int field_360; /* off 0x360 */
    bool field_364; /* off 0x364 */
    char pad_365[0x3]; /* off 0x365 */
    Vector4 field_368; /* off 0x368 */
    Vector4 field_378; /* off 0x378 */
    Vector4 field_388; /* off 0x388 */
    Vector4 field_398; /* off 0x398 */
    char pad_3A8[0x14]; /* off 0x3A8 */
    int field_3BC; /* off 0x3BC */
    int field_3C0; /* off 0x3C0 */
    int field_3C4; /* off 0x3C4 */
    int field_3C8; /* off 0x3C8 */
    int field_3CC; /* off 0x3CC */
    int field_3D0; /* off 0x3D0 */
    int field_3D4; /* off 0x3D4 */
    int field_3D8; /* off 0x3D8 */
    int field_3DC; /* off 0x3DC */
    bool field_3E0; /* off 0x3E0 */
    char pad_3E1[0x3]; /* off 0x3E1 */
    int field_3E4; /* off 0x3E4 */
};

struct Unk_00658320_3
{
    char pad_00[0x4]; /* off 0x0 */
    bool field_04; /* off 0x4 */
    char pad_05[0x3]; /* off 0x5 */
    int field_08; /* off 0x8 */
    int field_0C; /* off 0xC */
    int field_10; /* off 0x10 */
};

struct Unk_00658320_4
{
    char pad_00[0x4]; /* off 0x0 */
    bool field_04; /* off 0x4 */
    char pad_05[0x3]; /* off 0x5 */
    int field_08; /* off 0x8 */
    int field_0C; /* off 0xC */
    int field_10; /* off 0x10 */
    int field_14; /* off 0x14 */
    int field_18; /* off 0x18 */
    int field_1C; /* off 0x1C */
    int field_20; /* off 0x20 */
};

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123(int);
    char m_pad04[0x148];
    CameraState* m_Field14C; // +0x14C
    int m_Field150; // +0x150
    int m_Field154; // +0x154
    int m_Field158; // +0x158
    int m_Field15C; // +0x15C
};

void d3dContext::vfunc_120()
{
    m_Field14C->m_Field04 = -0x1000000;
    m_Field14C->m_Field08 = 1.0f;
    m_Field14C->m_Field0C = 0.0f;
    m_Field14C->m_Field10 = 0.0f;
    m_Field14C->m_Field14.Set(0.0f, 0.0f, 1.0f, 1.0f);
    m_Field14C->m_Field24.Set(1.0f, 1000.0f, 1.5707964f, 1.333f);
    ((Unk_00658320*)m_Field150)->field_08 = true;
    ((Unk_00658320*)m_Field150)->field_18 = true;
    ((Unk_00658320*)m_Field150)->field_19 = true;
    ((Unk_00658320*)m_Field150)->field_1A = true;
    ((Unk_00658320*)m_Field150)->field_1B = true;
    ((Unk_00658320*)m_Field150)->field_04 = 1;
    ((Unk_00658320*)m_Field150)->field_0C = 3;
    ((Unk_00658320*)m_Field150)->field_10 = true;
    ((Unk_00658320*)m_Field150)->field_14 = 0;
    ((Unk_00658320_2*)m_Field154)->field_3E4 = -0xEFEFF0;
    ((Unk_00658320_2*)m_Field154)->field_7C = false;
    ((Unk_00658320_2*)m_Field154)->field_74 = 0;
    ((Unk_00658320_2*)m_Field154)->field_78 = -1;
    ((Unk_00658320_2*)m_Field154)->field_04.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_14.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_24.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_34.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_58 = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_5C = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_60 = 0;
    ((Unk_00658320_2*)m_Field154)->field_64 = 0;
    ((Unk_00658320_2*)m_Field154)->field_68 = 0;
    ((Unk_00658320_2*)m_Field154)->field_6C = 0;
    ((Unk_00658320_2*)m_Field154)->field_70 = 0;
    ((Unk_00658320_2*)m_Field154)->field_F8 = false;
    ((Unk_00658320_2*)m_Field154)->field_F0 = 0;
    ((Unk_00658320_2*)m_Field154)->field_F4 = -1;
    ((Unk_00658320_2*)m_Field154)->field_80.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_90.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_A0.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_B0.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_D4 = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_D8 = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_DC = 0;
    ((Unk_00658320_2*)m_Field154)->field_E0 = 0;
    ((Unk_00658320_2*)m_Field154)->field_E4 = 0;
    ((Unk_00658320_2*)m_Field154)->field_E8 = 0;
    ((Unk_00658320_2*)m_Field154)->field_EC = 0;
    ((Unk_00658320_2*)m_Field154)->field_174 = false;
    ((Unk_00658320_2*)m_Field154)->field_16C = 0;
    ((Unk_00658320_2*)m_Field154)->field_170 = -1;
    ((Unk_00658320_2*)m_Field154)->field_FC.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_10C.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_11C.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_12C.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_150 = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_154 = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_158 = 0;
    ((Unk_00658320_2*)m_Field154)->field_15C = 0;
    ((Unk_00658320_2*)m_Field154)->field_160 = 0;
    ((Unk_00658320_2*)m_Field154)->field_164 = 0;
    ((Unk_00658320_2*)m_Field154)->field_168 = 0;
    ((Unk_00658320_2*)m_Field154)->field_1F0 = false;
    ((Unk_00658320_2*)m_Field154)->field_1E8 = 0;
    ((Unk_00658320_2*)m_Field154)->field_1EC = -1;
    ((Unk_00658320_2*)m_Field154)->field_178.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_188.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_198.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_1A8.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_1CC = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_1D0 = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_1D4 = 0;
    ((Unk_00658320_2*)m_Field154)->field_1D8 = 0;
    ((Unk_00658320_2*)m_Field154)->field_1DC = 0;
    ((Unk_00658320_2*)m_Field154)->field_1E0 = 0;
    ((Unk_00658320_2*)m_Field154)->field_1E4 = 0;
    ((Unk_00658320_2*)m_Field154)->field_26C = false;
    ((Unk_00658320_2*)m_Field154)->field_264 = 0;
    ((Unk_00658320_2*)m_Field154)->field_268 = -1;
    ((Unk_00658320_2*)m_Field154)->field_1F4.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_204.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_214.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_224.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_248 = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_24C = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_250 = 0;
    ((Unk_00658320_2*)m_Field154)->field_254 = 0;
    ((Unk_00658320_2*)m_Field154)->field_258 = 0;
    ((Unk_00658320_2*)m_Field154)->field_25C = 0;
    ((Unk_00658320_2*)m_Field154)->field_260 = 0;
    ((Unk_00658320_2*)m_Field154)->field_2E8 = false;
    ((Unk_00658320_2*)m_Field154)->field_2E0 = 0;
    ((Unk_00658320_2*)m_Field154)->field_2E4 = -1;
    ((Unk_00658320_2*)m_Field154)->field_270.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_280.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_290.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_2A0.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_2C4 = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_2C8 = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_2CC = 0;
    ((Unk_00658320_2*)m_Field154)->field_2D0 = 0;
    ((Unk_00658320_2*)m_Field154)->field_2D4 = 0;
    ((Unk_00658320_2*)m_Field154)->field_2D8 = 0;
    ((Unk_00658320_2*)m_Field154)->field_2DC = 0;
    ((Unk_00658320_2*)m_Field154)->field_364 = false;
    ((Unk_00658320_2*)m_Field154)->field_35C = 0;
    ((Unk_00658320_2*)m_Field154)->field_360 = -1;
    ((Unk_00658320_2*)m_Field154)->field_2EC.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_2FC.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_30C.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_31C.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_340 = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_344 = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_348 = 0;
    ((Unk_00658320_2*)m_Field154)->field_34C = 0;
    ((Unk_00658320_2*)m_Field154)->field_350 = 0;
    ((Unk_00658320_2*)m_Field154)->field_354 = 0;
    ((Unk_00658320_2*)m_Field154)->field_358 = 0;
    ((Unk_00658320_2*)m_Field154)->field_3E0 = false;
    ((Unk_00658320_2*)m_Field154)->field_3D8 = 0;
    ((Unk_00658320_2*)m_Field154)->field_3DC = -1;
    ((Unk_00658320_2*)m_Field154)->field_368.Set(0.0f, 0.0f, 1.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_378.Set(0.0f, 0.0f, 0.0f, 1.0f);
    ((Unk_00658320_2*)m_Field154)->field_388.Set(0.0f, 0.0f, 1.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_398.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ((Unk_00658320_2*)m_Field154)->field_3BC = 0x4B189680;
    ((Unk_00658320_2*)m_Field154)->field_3C0 = 0x3F800000;
    ((Unk_00658320_2*)m_Field154)->field_3C4 = 0;
    ((Unk_00658320_2*)m_Field154)->field_3C8 = 0;
    ((Unk_00658320_2*)m_Field154)->field_3CC = 0;
    ((Unk_00658320_2*)m_Field154)->field_3D0 = 0;
    ((Unk_00658320_2*)m_Field154)->field_3D4 = 0;
    ((Unk_00658320_3*)m_Field158)->field_04 = false;
    ((Unk_00658320_3*)m_Field158)->field_08 = -1;
    ((Unk_00658320_3*)m_Field158)->field_0C = 0;
    ((Unk_00658320_3*)m_Field158)->field_10 = 0x447A0000;
    ((Unk_00658320_4*)m_Field15C)->field_04 = false;
    ((Unk_00658320_4*)m_Field15C)->field_08 = 1;
    ((Unk_00658320_4*)m_Field15C)->field_0C = 0;
    ((Unk_00658320_4*)m_Field15C)->field_10 = -1;
    ((Unk_00658320_4*)m_Field15C)->field_14 = -1;
    ((Unk_00658320_4*)m_Field15C)->field_18 = 0;
    ((Unk_00658320_4*)m_Field15C)->field_1C = 0;
    ((Unk_00658320_4*)m_Field15C)->field_20 = 0;
    vfunc_123(-1);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_123 (0x00658C20, 93 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls a notify method on each held object whose bit is set in the flag byte.
// ============================================================================
// bin: pc
// va: 0x00658C20
// what: Calls a notify method on each held object whose bit is set in the flag byte.
// tool: claude-haiku
class Iface {
public:
    virtual void vt0(void* s);
};

class Self {
public:
    char m_pad00[0x14C];
    Iface* m_14C;
    Iface* m_150;
    Iface* m_154;
    Iface* m_158;
    Iface* m_15C;

    void sub_00658C20(unsigned char f);
};

void Self::sub_00658C20(unsigned char f) {
    if (f & 2) {
        m_14C->vt0(this);
    }
    if (f & 1) {
        m_150->vt0(this);
    }
    if (f & 4) {
        m_154->vt0(this);
    }
    if (f & 8) {
        m_158->vt0(this);
    }
    if (f & 0x10) {
        m_15C->vt0(this);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_124 (0x00658C80, 147 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_124 (0x0029D310), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_124 (0x00658C80, 147 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual int vfunc_124();
    char m_pad04[0x164];
    int m_Field168; // +0x168
    int m_Field16C; // +0x16C
    int m_Field170; // +0x170
    int m_Field174; // +0x174
    int m_Field178; // +0x178
    int m_Field17C; // +0x17C
    int m_Field180; // +0x180
    int m_Field184; // +0x184
    int m_Field188; // +0x188
    int m_Field18C; // +0x18C
    char m_pad190[0x8];
    int m_Field198; // +0x198
    int m_Field19C; // +0x19C
    int m_Field1A0; // +0x1A0
    int m_Field1A4; // +0x1A4
    int m_Field1A8; // +0x1A8
    int m_Field1AC; // +0x1AC
    int m_Field1B0; // +0x1B0
    int m_Field1B4; // +0x1B4
    int m_Field1B8; // +0x1B8
    int m_Field1BC; // +0x1BC
    int m_Field1C0; // +0x1C0
    int m_Field1C4; // +0x1C4
    int m_Field1C8; // +0x1C8
    int m_Field1CC; // +0x1CC
};

int d3dContext::vfunc_124()
{
    m_Field168 = 0;
    m_Field16C = 0;
    m_Field170 = 0;
    m_Field174 = 0;
    m_Field178 = 0;
    m_Field17C = 0;
    m_Field180 = 0;
    m_Field184 = 0;
    m_Field188 = 0;
    m_Field18C = 0;
    m_Field198 = 0;
    m_Field19C = 0;
    m_Field1A0 = 0;
    m_Field1A4 = 0;
    m_Field1A8 = 0;
    m_Field1AC = 0;
    m_Field1B0 = 0;
    m_Field1B4 = 0;
    m_Field1B8 = 0;
    m_Field1BC = 0;
    m_Field1C0 = 0;
    m_Field1C4 = 0;
    m_Field1C8 = 0;
    m_Field1CC = 0;
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_125 (0x00658D20, 100 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Recomputes two ratio fields from their stored totals, using zero when a divisor is not positive.
// ============================================================================
// bin: pc
// va: 0x00658D20
// what: Recomputes two ratio fields from their stored totals, using zero when a divisor is not positive.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00658D20.cpp --va 0x00658D20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_125@d3dContext@pure3d@@|vfunc_125@d3dContext@pure3d@' --size 100

extern "C" float DAT_0072F994;

class Class_00658D20 {
  public:
    void sub_00658D20();
    char m_pad00[0x168];
    float m_Field168; // +0x168
    char m_pad16C[0x4];
    float m_Field170; // +0x170
    char m_pad174[0x4];
    float m_Field178; // +0x178
    char m_pad17C[0x10];
    float m_Field18C; // +0x18C
    char m_pad190[0x8];
    float m_Field198; // +0x198
    char m_pad19C[0x4];
    float m_Field1A0; // +0x1A0
    float m_Field1A4; // +0x1A4
};

void Class_00658D20::sub_00658D20() {
    float value;

    if (m_Field178 > DAT_0072F994) {
        value = (m_Field170 + m_Field168) / m_Field178;
    } else {
        value = DAT_0072F994;
    }
    m_Field18C = value;
    if (m_Field1A0 > DAT_0072F994) {
        m_Field1A4 = m_Field198 / m_Field1A0;
        return;
    }
    m_Field1A4 = 0.0f;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_126 (0x00658D90, 124 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Formats a stored scalar and its reciprocal-derived value and draws the text twice at adjacent positions in two colors.
// ============================================================================
// bin: pc
// va: 0x00658D90
// what: Formats a stored scalar and its reciprocal-derived value and draws the text twice at adjacent positions in two colors.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_0072F9B4;
extern "C" char DAT_007683DC[];
extern "C" __declspec(dllimport) int __cdecl sprintf(char*, const char*, ...);

struct Colour{unsigned value;};
class Class_00658D90
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v39(char* p, int a, int b, Colour c, float d);
    void sub_00658D90();
    char m_pad04[0x160];
    float m_Field164;
};

void Class_00658D90::sub_00658D90()
{
    char buf[0x80];
    float f = DAT_0072F9B4 / m_Field164;
    sprintf(buf, DAT_007683DC, (double)m_Field164, (double)f);
    Colour c1={0xff141414};v39(buf,10,25,c1,1.0f);
    Colour c2={0xff969696};v39(buf,9,24,c2,1.0f);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_06 (0x00658E90, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 6: stores the clear colour at +4 of the block +0x14C (label: set context clear colour).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00658E90.cpp --va 0x00658E90 --bin pc --match sub_00658E90
// bin: pc
// va: 0x00658E90
// what: pure3d::d3dContext slot 6: stores the clear colour at +4 of the block +0x14C (label: set context clear colour).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void sub_00658E90(unsigned int colour);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void pure3d::d3dContext::sub_00658E90(unsigned int colour)
{
    m_Field14C->m_Field04 = colour;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_07 (0x00658EA0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 7: returns the clear colour (+4 of the block +0x14C) by value (label: get context clear colour).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00658EA0.cpp --va 0x00658EA0 --bin pc --match sub_00658EA0
// bin: pc
// va: 0x00658EA0
// what: pure3d::d3dContext slot 7: returns the clear colour (+4 of the block +0x14C) by value (label: get context clear colour).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

namespace pure3d
{
    // A packed colour that is handed back through a caller-supplied place (it has a copy constructor).
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        d3dContext_Colour m_Field04;   // +0x04 colour
        float m_Field08;               // +0x08 depth
        unsigned int m_Field0C;        // +0x0C stencil
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        d3dContext_Colour sub_00658EA0();

        char m_pad00[0x14C];
        d3dContext_ClearState* m_Field14C;      // +0x14C
    };
}

pure3d::d3dContext_Colour pure3d::d3dContext::sub_00658EA0()
{
    return m_Field14C->m_Field04;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_08 (0x00658EC0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 8: stores the clear depth at +8 of the block +0x14C (label: set context clear depth).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00658EC0.cpp --va 0x00658EC0 --bin pc --match sub_00658EC0
// bin: pc
// va: 0x00658EC0
// what: pure3d::d3dContext slot 8: stores the clear depth at +8 of the block +0x14C (label: set context clear depth).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void sub_00658EC0(float depth);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void pure3d::d3dContext::sub_00658EC0(float depth)
{
    m_Field14C->m_Field08 = depth;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_09 (0x00658ED0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_09 (0x0029D590), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00658ED0
// what: Returns the number at +0x8 of the object pointed to at +0x14C.
// tool: Claude Opus 5.5 (generated from the shape 'float through a pointer field', checked on decomp.me preset 266 by example)
struct Obj_00658ED0
{
    char m_pad00[0x8];
    float m_Field8; // +0x8
};

class Class_00658ED0
{
public:
    float sub_00658ED0();
    char m_pad00[0x14C];
    Obj_00658ED0* m_Field14C; // +0x14C
};

float Class_00658ED0::sub_00658ED0()
{
    return m_Field14C->m_Field8;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_10 (0x00658EE0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 10: stores the clear stencil at +0xC of the block +0x14C (label: set context clear stencil).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00658EE0.cpp --va 0x00658EE0 --bin pc --match sub_00658EE0
// bin: pc
// va: 0x00658EE0
// what: pure3d::d3dContext slot 10: stores the clear stencil at +0xC of the block +0x14C (label: set context clear stencil).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void sub_00658EE0(unsigned int stencil);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void pure3d::d3dContext::sub_00658EE0(unsigned int stencil)
{
    m_Field14C->m_Field0C = stencil;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_11 (0x00658EF0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_11 (0x0029D5C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_11 (0x00658EF0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual int vfunc_11();
    char m_pad04[0x148];
    int m_Field14C; // +0x14C
};

int d3dContext::vfunc_11()
{
    return *(int*)(m_Field14C + 12);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_15 (0x00658F00, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 15: makes the top of the chosen matrix stack the identity (0x6608C0), then slot 129 (label: load an identity context matrix).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00658F00.cpp --va 0x00658F00 --bin pc --match sub_00658F00
// bin: pc
// va: 0x00658F00
// what: pure3d::d3dContext slot 15: makes the top of the chosen matrix stack the identity (0x6608C0), then slot 129 (label: load an identity context matrix).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129(int which);
        void sub_00658F00(int which);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00658F00(int which)
{
    d3dContext_MatrixStack* stack = m_Field124[which];
    stack->m_Field0C[stack->m_Field08].sub_006608C0();
    vfunc_129(which);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_16 (0x00658F30, 51 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 16: copies a matrix onto the top of the chosen matrix stack, then slot 129 (label: load a context matrix).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00658F30.cpp --va 0x00658F30 --bin pc --match sub_00658F30
// bin: pc
// va: 0x00658F30
// what: pure3d::d3dContext slot 16: copies a matrix onto the top of the chosen matrix stack, then slot 129 (label: load a context matrix).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129(int which);
        void sub_00658F30(int which, const d3dContext_Matrix* matrix);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00658F30(int which, const d3dContext_Matrix* matrix)
{
    d3dContext_MatrixStack* stack = m_Field124[which];
    stack->m_Field0C[stack->m_Field08] = *matrix;
    vfunc_129(which);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_19 (0x00658F70, 85 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies a 16-value block built from a record into a target location and returns a virtual result for the index.
// ============================================================================
// bin: pc
// va: 0x00658F70
// what: Copies a 16-value block built from a record into a target location and returns a virtual result for the index.
// tool: claude-haiku
#define D10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
struct Big {
    D10(a) D10(b) D10(c) D10(d) D10(e) D10(f) D10(g) D10(h) D10(i) D10(j) D10(k) D10(l)
    virtual void m120(); virtual void m121(); virtual void m122(); virtual void m123(); virtual void m124();
    virtual void m125(); virtual void m126(); virtual void m127(); virtual void m128();
    virtual int m129(int idx);
};

struct Ctor { void sub_006614D0(int a, int b); };
struct Blk16 { int v[16]; };

extern "C" int __fastcall sub_00658F70(unsigned char* self, int unused, int idx, int arg2)
{
    int* rec = *(int**)(self + 0x124 + idx * 4);
    int addr = (rec[2] << 6) + rec[3];
    Blk16 tmp;
    ((Ctor*)(void*)&tmp)->sub_006614D0(arg2, addr);
    *(Blk16*)((rec[2] << 6) + rec[3]) = tmp;
    return ((Big*)self)->m129(idx);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_112 (0x00658FD0, 136 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Builds a scaled identity matrix, multiplies it into a table slot, then calls a virtual notification hook.
// ============================================================================
// bin: pc
// va: 0x00658FD0
// what: Builds a scaled identity matrix, multiplies it into a table slot, then calls a virtual notification hook.
// how: read
// tool: glm
// sub_00658FD0 v1.00 - thiscall 4-arg: identity+scale matrix, sub_006614D0 transform, memcpy, vt129
#include <string.h>

namespace math {
    class Matrix {
    public:
        float m[16];
        void sub_006608C0();
    };
}

class Class_006614D0 {
public:
    void sub_006614D0(void* a, int b);
};

class T {
public:
    virtual void vfunc_00();
    #define V virtual void
    V vfunc_01(); V vfunc_02(); V vfunc_03(); V vfunc_04(); V vfunc_05(); V vfunc_06(); V vfunc_07();
    V vfunc_08(); V vfunc_09(); V vfunc_10(); V vfunc_11(); V vfunc_12(); V vfunc_13(); V vfunc_14();
    V vfunc_15(); V vfunc_16(); V vfunc_17(); V vfunc_18(); V vfunc_19(); V vfunc_20(); V vfunc_21();
    V vfunc_22(); V vfunc_23(); V vfunc_24(); V vfunc_25(); V vfunc_26(); V vfunc_27(); V vfunc_28();
    V vfunc_29(); V vfunc_30(); V vfunc_31(); V vfunc_32(); V vfunc_33(); V vfunc_34(); V vfunc_35();
    V vfunc_36(); V vfunc_37(); V vfunc_38(); V vfunc_39(); V vfunc_40(); V vfunc_41(); V vfunc_42();
    V vfunc_43(); V vfunc_44(); V vfunc_45(); V vfunc_46(); V vfunc_47(); V vfunc_48(); V vfunc_49();
    V vfunc_50(); V vfunc_51(); V vfunc_52(); V vfunc_53(); V vfunc_54(); V vfunc_55(); V vfunc_56();
    V vfunc_57(); V vfunc_58(); V vfunc_59(); V vfunc_60(); V vfunc_61(); V vfunc_62(); V vfunc_63();
    V vfunc_64(); V vfunc_65(); V vfunc_66(); V vfunc_67(); V vfunc_68(); V vfunc_69(); V vfunc_70();
    V vfunc_71(); V vfunc_72(); V vfunc_73(); V vfunc_74(); V vfunc_75(); V vfunc_76(); V vfunc_77();
    V vfunc_78(); V vfunc_79(); V vfunc_80(); V vfunc_81(); V vfunc_82(); V vfunc_83(); V vfunc_84();
    V vfunc_85(); V vfunc_86(); V vfunc_87(); V vfunc_88(); V vfunc_89(); V vfunc_90(); V vfunc_91();
    V vfunc_92(); V vfunc_93(); V vfunc_94(); V vfunc_95(); V vfunc_96(); V vfunc_97(); V vfunc_98();
    V vfunc_99(); V vfunc_100(); V vfunc_101(); V vfunc_102(); V vfunc_103(); V vfunc_104(); V vfunc_105();
    V vfunc_106(); V vfunc_107(); V vfunc_108(); V vfunc_109(); V vfunc_110(); V vfunc_111(); V vfunc_112();
    V vfunc_113(); V vfunc_114(); V vfunc_115(); V vfunc_116(); V vfunc_117(); V vfunc_118(); V vfunc_119();
    V vfunc_120(); V vfunc_121(); V vfunc_122(); V vfunc_123(); V vfunc_124(); V vfunc_125(); V vfunc_126();
    V vfunc_127(); V vfunc_128(); V vfunc_129(int a);
    #undef V
    char pad[0x120];
    int* arr;             // 0x124
    void sub_00658FD0(int a1, float a2, float a3, float a4);
};

void T::sub_00658FD0(int a1, float a2, float a3, float a4) {
    math::Matrix A;
    A.sub_006608C0();
    A.m[0] = a2;
    A.m[5] = a3;
    A.m[10] = a4;
    int* s = ((int**)((char*)this + 0x124))[a1];
    math::Matrix B;
    ((Class_006614D0*)&B)->sub_006614D0(&A, s[2] * 64 + s[3]);
    memcpy((void*)(s[2] * 64 + s[3]), &B, 0x40);
    vfunc_129(a1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_21 (0x00659060, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 21: copies two 4x4 matrices into +0x0C and +0x4C (label: store the context view and projection matrices).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659060.cpp --va 0x00659060 --bin pc --match sub_00659060
// bin: pc
// va: 0x00659060
// what: pure3d::d3dContext slot 21: copies two 4x4 matrices into +0x0C and +0x4C (label: store the context view and projection matrices).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_00659060(const d3dContext_Matrix* view, const d3dContext_Matrix* projection);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_00659060(const d3dContext_Matrix* view, const d3dContext_Matrix* projection)
{
    m_Field0C = *view;
    m_Field4C = *projection;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_26 (0x00659090, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 26: stores the mode at +0x10 of the block +0x14C and calls slot 130 (label: set context transform mode).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659090.cpp --va 0x00659090 --bin pc --match sub_00659090
// bin: pc
// va: 0x00659090
// what: pure3d::d3dContext slot 26: stores the mode at +0x10 of the block +0x14C and calls slot 130 (label: set context transform mode).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        void sub_00659090(int mode);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_00659090(int mode)
{
    m_Field14C->m_Field10 = mode;
    vfunc_130();
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_27 (0x006590B0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_27 (0x0029D7A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_27 (0x006590B0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual int vfunc_27();
    char m_pad04[0x148];
    int m_Field14C; // +0x14C
};

int d3dContext::vfunc_27()
{
    return *(int*)(m_Field14C + 16);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_106 (0x006590C0, 60 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: stores a flag (+0x20D) and a value (+0x210), makes the matrix +0xCC the identity, then sets two of its entries (-1 and twice the value).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006590C0.cpp --va 0x006590C0 --bin pc --match sub_006590C0
// bin: pc
// va: 0x006590C0
// what: pure3d::d3dContext: stores a flag (+0x20D) and a value (+0x210), makes the matrix +0xCC the identity, then sets two of its entries (-1 and twice the value).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_006590C0(bool flag, float value);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_006590C0(bool flag, float value)
{
    m_Field20D = flag;
    m_Field210 = value;
    m_FieldCC.sub_006608C0();
    m_FieldCC.m_Field00[5] = -1.0f;
    m_FieldCC.m_Field00[13] = value + value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_107 (0x00659100, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_108 (0x0029D7F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_107 (0x00659100, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
{
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual bool vfunc_107();
    char m_pad04[0x209];
    bool m_Field20D; // +0x20D
};

bool d3dContext::vfunc_107()
{
    return m_Field20D;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_108 (0x00659110, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_109 (0x0029D800), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_108 (0x00659110, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
{
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void* vfunc_108();
    char m_pad04[0xC8];
    int m_FieldCC; // +0xCC
};

void* d3dContext::vfunc_108()
{
    return &m_FieldCC;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_28 (0x00659120, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 28: stores four values at +0x14 of the block +0x14C, then slot 130 (label: set context camera window).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659120.cpp --va 0x00659120 --bin pc --match sub_00659120
// bin: pc
// va: 0x00659120
// what: pure3d::d3dContext slot 28: stores four values at +0x14 of the block +0x14C, then slot 130 (label: set context camera window).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        void sub_00659120(float a, float b, float c, float d);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659120(float a, float b, float c, float d)
{
    d3dContext_Four* four = &m_Field14C->m_Field14;
    four->m_Field00 = a;
    four->m_Field04 = b;
    four->m_Field08 = c;
    four->m_Field0C = d;
    vfunc_130();
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_29 (0x00659150, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 29: writes the four values at +0x14 of the block +0x14C to the four places given (label: get context camera window).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659150.cpp --va 0x00659150 --bin pc --match sub_00659150
// bin: pc
// va: 0x00659150
// what: pure3d::d3dContext slot 29: writes the four values at +0x14 of the block +0x14C to the four places given (label: get context camera window).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_00659150(float* a, float* b, float* c, float* d);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659150(float* a, float* b, float* c, float* d)
{
    *a = m_Field14C->m_Field14.m_Field00;
    *b = m_Field14C->m_Field14.m_Field04;
    *c = m_Field14C->m_Field14.m_Field08;
    *d = m_Field14C->m_Field14.m_Field0C;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_30 (0x00659190, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 30: stores four values at +0x24 of the block +0x14C, then slot 130 (label: set context camera frustum).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659190.cpp --va 0x00659190 --bin pc --match sub_00659190
// bin: pc
// va: 0x00659190
// what: pure3d::d3dContext slot 30: stores four values at +0x24 of the block +0x14C, then slot 130 (label: set context camera frustum).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        void sub_00659190(float a, float b, float c, float d);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659190(float a, float b, float c, float d)
{
    d3dContext_Four* four = &m_Field14C->m_Field24;
    four->m_Field00 = a;
    four->m_Field04 = b;
    four->m_Field08 = c;
    four->m_Field0C = d;
    vfunc_130();
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_31 (0x006591C0, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 31: writes the four values at +0x24 of the block +0x14C to the four places given (label: get context camera frustum).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006591C0.cpp --va 0x006591C0 --bin pc --match sub_006591C0
// bin: pc
// va: 0x006591C0
// what: pure3d::d3dContext slot 31: writes the four values at +0x24 of the block +0x14C to the four places given (label: get context camera frustum).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_006591C0(float* a, float* b, float* c, float* d);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_006591C0(float* a, float* b, float* c, float* d)
{
    *a = m_Field14C->m_Field24.m_Field00;
    *b = m_Field14C->m_Field24.m_Field04;
    *c = m_Field14C->m_Field24.m_Field08;
    *d = m_Field14C->m_Field24.m_Field0C;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_40 (0x00659360, 72 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets a unit factor and forwards parameters with a scaled global value.
// ============================================================================
// bin: pc
// va: 0x00659360
// what: Sets a unit factor and forwards parameters with a scaled global value.
// how: read
// tool: gpt-6.1-sol
struct F{void sub_0065F630(int,int,int,float,int);};
extern "C" float DAT_008315C0,DAT_00746138;
extern "C" void sub_0065F870(int,float);
struct O{char pad[512];F*p;void sub_00659360(int,int,int,int,int);};
void O::sub_00659360(int a,int b,int c,int d,int e){sub_0065F870(e,1.0f);p->sub_0065F630(a,b,c,DAT_00746138*DAT_008315C0,d);}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_41 (0x006593B0, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Restores settings from global defaults, updates the linked object and clears a flag.
// ============================================================================
// bin: pc
// va: 0x006593B0
// what: Restores settings from global defaults, updates the linked object and clears a flag.
// how: read
// tool: gpt-6-luna
extern "C" volatile int DAT_008315B0;
extern "C" volatile int DAT_008315B4;
extern "C" volatile int DAT_008315B8;
extern "C" volatile int DAT_008315BC;
extern "C" volatile int DAT_008315C0;
struct Field200 { void sub_0065F850(); };
struct Sub24 { int m_00, m_04, m_08, m_0C; };
struct Field14C { char m_pad[0x24]; Sub24 m_Field24; };
class Class_006593B0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(int);
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(int);
    void sub_006593B0();
    char m_pad04[0x148]; Field14C* m_Field14C; char m_pad150[0xB0];
    Field200* m_Field200; unsigned char m_Field204, m_Field205;
};
void Class_006593B0::sub_006593B0()
{
    if (m_Field200) m_Field200->sub_0065F850();
    v18(0);
    int c0 = DAT_008315C0;
    int b0 = DAT_008315B0;
    Sub24* f = &m_Field14C->m_Field24;
    f->m_00 = c0;
    f->m_08 = DAT_008315B4;
    int bc = DAT_008315BC;
    f->m_04 = b0;
    f->m_0C = DAT_008315B8;
    v26(bc);
    m_Field205 = 0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_44 (0x00659430, 21 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 44: returns the ambient colour (+0x3E4 of the block +0x154) by value (label: get context ambient light).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659430.cpp --va 0x00659430 --bin pc --match sub_00659430
// bin: pc
// va: 0x00659430
// what: pure3d::d3dContext slot 44: returns the ambient colour (+0x3E4 of the block +0x154) by value (label: get context ambient light).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        d3dContext_Colour sub_00659430();
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

pure3d::d3dContext_Colour pure3d::d3dContext::sub_00659430()
{
    return m_Field154->m_Field3E4;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_46 (0x00659580, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 46: for light n (0 to 7) stores the value in the block +0x154, then slot 131 with (n, 0) (label: set context light enabled).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659580.cpp --va 0x00659580 --bin pc --match sub_00659580
// bin: pc
// va: 0x00659580
// what: pure3d::d3dContext slot 46: for light n (0 to 7) stores the value in the block +0x154, then slot 131 with (n, 0) (label: set context light enabled).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        virtual void vfunc_131(int light, int a2);
        void sub_00659580(int light, bool on);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659580(int light, bool on)
{
    if (light < 8) {
        m_Field154->m_Field04[light].m_Field78 = on;
        vfunc_131(light, 0);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_47 (0x006595C0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 47: returns whether light n (0 to 7) of the block +0x154 is on, else false (label: is context light enabled).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006595C0.cpp --va 0x006595C0 --bin pc --match sub_006595C0
// bin: pc
// va: 0x006595C0
// what: pure3d::d3dContext slot 47: returns whether light n (0 to 7) of the block +0x154 is on, else false (label: is context light enabled).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        bool sub_006595C0(int light);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

bool pure3d::d3dContext::sub_006595C0(int light)
{
    if (light < 8) {
        return m_Field154->m_Field04[light].m_Field78;
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_48 (0x006595F0, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 48: for light n (0 to 7) stores the value in the block +0x154, then slot 131 with (n, 0) (label: set context light type).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006595F0.cpp --va 0x006595F0 --bin pc --match sub_006595F0
// bin: pc
// va: 0x006595F0
// what: pure3d::d3dContext slot 48: for light n (0 to 7) stores the value in the block +0x154, then slot 131 with (n, 0) (label: set context light type).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        virtual void vfunc_131(int light, int a2);
        void sub_006595F0(int light, int type);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_006595F0(int light, int type)
{
    if (light < 8) {
        m_Field154->m_Field04[light].m_Field70 = type;
        vfunc_131(light, 0);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_49 (0x00659630, 34 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 49: returns the type of light n (0 to 7) from the block +0x154, else 0 (label: get context light type).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659630.cpp --va 0x00659630 --bin pc --match sub_00659630
// bin: pc
// va: 0x00659630
// what: pure3d::d3dContext slot 49: returns the type of light n (0 to 7) from the block +0x154, else 0 (label: get context light type).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        int sub_00659630(int light);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

int pure3d::d3dContext::sub_00659630(int light)
{
    if (light < 8) {
        return m_Field154->m_Field04[light].m_Field70;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_51 (0x00659740, 48 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 51: returns the colour of light n (0 to 7) by value, else 0 (label: get context light colour).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659740.cpp --va 0x00659740 --bin pc --match sub_00659740
// bin: pc
// va: 0x00659740
// what: pure3d::d3dContext slot 51: returns the colour of light n (0 to 7) by value, else 0 (label: get context light colour).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        d3dContext_Colour sub_00659740(int light);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

pure3d::d3dContext_Colour pure3d::d3dContext::sub_00659740(int light)
{
    if (light < 8) {
        return m_Field154->m_Field04[light].m_Field74;
    }
    return d3dContext_Colour(0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_52 (0x00659770, 119 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes a four-component value with a final component of one and enables the indexed slot.
// ============================================================================
// bin: pc
// va: 0x00659770
// what: Writes a four-component value with a final component of one and enables the indexed slot.
// how: read
// tool: gpt-6.1-sol
struct Vec {int x,y,z;};
struct Unk_00659770 {
 char pad_00[4];   /* off 0x0 */
 int unk04;        /* off 0x4 */
 char pad_08[116]; /* off 0x8 */
};
class Class_00659770 {
public:
 virtual void v0();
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
virtual void v64();
virtual void v65();
virtual void v66();
virtual void v67();
virtual void v68();
virtual void v69();
virtual void v70();
virtual void v71();
virtual void v72();
virtual void v73();
virtual void v74();
virtual void v75();
virtual void v76();
virtual void v77();
virtual void v78();
virtual void v79();
virtual void v80();
virtual void v81();
virtual void v82();
virtual void v83();
virtual void v84();
virtual void v85();
virtual void v86();
virtual void v87();
virtual void v88();
virtual void v89();
virtual void v90();
virtual void v91();
virtual void v92();
virtual void v93();
virtual void v94();
virtual void v95();
virtual void v96();
virtual void v97();
virtual void v98();
virtual void v99();
virtual void v100();
virtual void v101();
virtual void v102();
virtual void v103();
virtual void v104();
virtual void v105();
virtual void v106();
virtual void v107();
virtual void v108();
virtual void v109();
virtual void v110();
virtual void v111();
virtual void v112();
virtual void v113();
virtual void v114();
virtual void v115();
virtual void v116();
virtual void v117();
virtual void v118();
virtual void v119();
virtual void v120();
virtual void v121();
virtual void v122();
virtual void v123();
virtual void v124();
virtual void v125();
virtual void v126();
virtual void v127();
virtual void v128();
virtual void v129();
virtual void v130();
 virtual int set(int,int);

 char pad_04[0x150]; /* off 0x4 */
 Unk_00659770* unk154; /* off 0x154 */
 int sub_00659770(int,const Vec*);
};
int Class_00659770::sub_00659770(int i,const Vec*v) {
 struct Unk_00659770_2 { int unk00; /* off 0x0 */ int unk04; /* off 0x4 */ int unk08; /* off 0x8 */ int unk0C; /* off 0xC */ };
 union {
  Unk_00659770_2 field_00;          /* off 0x0 */
  volatile Unk_00659770_2 field_01; /* off 0x0 */
 } t;
 if(i>=8)return i;
 t.field_00.unk00=v->x;t.field_00.unk04=v->y;t.field_00.unk08=v->z;
 int* dest=&unk154[i].unk04;
 dest[0]=t.field_01.unk00;
 dest[1]=t.field_01.unk04;
 dest[2]=t.field_01.unk08;
 t.field_00.unk0C=0x3f800000;
 dest[3]=t.field_01.unk0C;
 return set(i,1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_53 (0x006597F0, 66 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 53: copies a vector of light n (0 to 7) to the place given, else zeroes it (label: get context light position).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006597F0.cpp --va 0x006597F0 --bin pc --match sub_006597F0
// bin: pc
// va: 0x006597F0
// what: pure3d::d3dContext slot 53: copies a vector of light n (0 to 7) to the place given, else zeroes it (label: get context light position).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_006597F0(int light, d3dContext_Vector* out);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_006597F0(int light, d3dContext_Vector* out)
{
    if (light < 8) {
        const d3dContext_Vector* from = &m_Field154->m_Field04[light].m_Field00;
        *out = *from;
    } else {
        out->x = out->y = out->z = 0.0f;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_54 (0x00659840, 119 B)
// By: xRostro | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659840.cpp --va 0x00659840 --bin pc --match sub_00659840 --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
// bin: pc
// va: 0x00659840
// tool: Claude Opus 5.5
// The same code as sub_00659770, writing at +0x24 of the slot with a last component of zero.
struct Vec {int x,y,z;};
struct Unk_00659840 {
 char pad_00[0x24];  /* off 0x0 */
 int unk24;          /* off 0x24 */
 char pad_28[0x54];  /* off 0x28 */
};
class Class_00659840 {
public:
#define V(n) virtual void v##n();
 V(0)V(1)V(2)V(3)V(4)V(5)V(6)V(7)V(8)V(9)V(10)V(11)V(12)V(13)V(14)V(15)V(16)V(17)V(18)V(19)V(20)V(21)V(22)V(23)V(24)V(25)V(26)V(27)V(28)V(29)V(30)V(31)V(32)V(33)V(34)V(35)V(36)V(37)V(38)V(39)V(40)V(41)V(42)V(43)V(44)V(45)V(46)V(47)V(48)V(49)V(50)V(51)V(52)V(53)V(54)V(55)V(56)V(57)V(58)V(59)V(60)V(61)V(62)V(63)V(64)V(65)V(66)V(67)V(68)V(69)V(70)V(71)V(72)V(73)V(74)V(75)V(76)V(77)V(78)V(79)V(80)V(81)V(82)V(83)V(84)V(85)V(86)V(87)V(88)V(89)V(90)V(91)V(92)V(93)V(94)V(95)V(96)V(97)V(98)V(99)V(100)V(101)V(102)V(103)V(104)V(105)V(106)V(107)V(108)V(109)V(110)V(111)V(112)V(113)V(114)V(115)V(116)V(117)V(118)V(119)V(120)V(121)V(122)V(123)V(124)V(125)V(126)V(127)V(128)V(129)V(130)
#undef V
 virtual int set(int,int);

 char pad_04[0x150]; /* off 0x4 */
 Unk_00659840* unk154; /* off 0x154 */
 int sub_00659840(int,const Vec*);
};
int Class_00659840::sub_00659840(int i,const Vec*v) {
 struct Unk_00659840_2 { int unk00; /* off 0x0 */ int unk04; /* off 0x4 */ int unk08; /* off 0x8 */ int unk0C; /* off 0xC */ };
 union {
  Unk_00659840_2 field_00;          /* off 0x0 */
  volatile Unk_00659840_2 field_01; /* off 0x0 */
 } t;
 if(i>=8)return i;
 t.field_00.unk00=v->x;t.field_00.unk04=v->y;t.field_00.unk08=v->z;
 int* dest=&unk154[i].unk24;
 dest[0]=t.field_01.unk00;
 dest[1]=t.field_01.unk04;
 dest[2]=t.field_01.unk08;
 t.field_00.unk0C=0;
 dest[3]=t.field_01.unk0C;
 return set(i,1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_55 (0x006598C0, 66 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 55: copies a vector of light n (0 to 7) to the place given, else zeroes it (label: get context light direction).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006598C0.cpp --va 0x006598C0 --bin pc --match sub_006598C0
// bin: pc
// va: 0x006598C0
// what: pure3d::d3dContext slot 55: copies a vector of light n (0 to 7) to the place given, else zeroes it (label: get context light direction).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_006598C0(int light, d3dContext_Vector* out);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_006598C0(int light, d3dContext_Vector* out)
{
    if (light < 8) {
        const d3dContext_Vector* from = &m_Field154->m_Field04[light].m_Field20;
        *out = *from;
    } else {
        out->x = out->y = out->z = 0.0f;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_56 (0x00659910, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 56: for light n (0 to 7) stores the value in the block +0x154, then slot 131 with (n, 0) (label: set context light range).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659910.cpp --va 0x00659910 --bin pc --match sub_00659910
// bin: pc
// va: 0x00659910
// what: pure3d::d3dContext slot 56: for light n (0 to 7) stores the value in the block +0x154, then slot 131 with (n, 0) (label: set context light range).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        virtual void vfunc_131(int light, int a2);
        void sub_00659910(int light, float range);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659910(int light, float range)
{
    if (light < 8) {
        m_Field154->m_Field04[light].m_Field54 = range;
        vfunc_131(light, 0);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_57 (0x00659950, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 57: returns the range of light n (0 to 7) from the block +0x154, else 0 (label: get context light range).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659950.cpp --va 0x00659950 --bin pc --match sub_00659950
// bin: pc
// va: 0x00659950
// what: pure3d::d3dContext slot 57: returns the range of light n (0 to 7) from the block +0x154, else 0 (label: get context light range).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        float sub_00659950(int light);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

float pure3d::d3dContext::sub_00659950(int light)
{
    if (light < 8) {
        return m_Field154->m_Field04[light].m_Field54;
    }
    return 0.0f;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_58 (0x00659980, 78 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 58: for light n (0 to 7) stores three floats in the block +0x154, then slot 131 with (n, 0) (label: set context light attenuation).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659980.cpp --va 0x00659980 --bin pc --match sub_00659980
// bin: pc
// va: 0x00659980
// what: pure3d::d3dContext slot 58: for light n (0 to 7) stores three floats in the block +0x154, then slot 131 with (n, 0) (label: set context light attenuation).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        virtual void vfunc_131(int light, int a2);
        void sub_00659980(int light, float a, float b, float c);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659980(int light, float a, float b, float c)
{
    if (light < 8) {
        m_Field154->m_Field04[light].m_Field58 = a;
        m_Field154->m_Field04[light].m_Field5C = b;
        m_Field154->m_Field04[light].m_Field60 = c;
        vfunc_131(light, 0);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_59 (0x006599D0, 106 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Fetches the first three stored values for a slot, zeroing the outputs when the slot is eight or higher.
// ============================================================================
// bin: pc
// va: 0x006599D0
// what: Fetches the first three stored values for a slot, zeroing the outputs when the slot is eight or higher.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006599D0.cpp --va 0x006599D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_59@d3dContext@pure3d@@|vfunc_59@d3dContext@pure3d@' --size 106

struct Unk_006599D0
{
    char pad_00[0x5C]; /* off 0x0 */
    int unk5c;         /* off 0x5C */
    int unk60;         /* off 0x60 */
    int unk64;         /* off 0x64 */
};

class Class_006599D0
{
public:
    void sub_006599D0(int a1, int* a2, int* a3, int* a4);
    char m_pad00[0x154];
    int m_Field154; // +0x154
};

void Class_006599D0::sub_006599D0(int a1, int* a2, int* a3, int* a4)
{
    if (a1 < 8) {
        int value = ((a1 << 5) - a1) << 2;
        *a2 = ((Unk_006599D0*)(m_Field154 + value))->unk5c;
        *a3 = ((Unk_006599D0*)(m_Field154 + value))->unk60;
        *a4 = ((Unk_006599D0*)(m_Field154 + value))->unk64;
    } else {
        *a4 = 0;
        *a3 = 0;
        *a2 = 0;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_60 (0x00659A40, 78 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 60: for light n (0 to 7) stores three floats in the block +0x154, then slot 131 with (n, 0) (label: set context light cone).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659A40.cpp --va 0x00659A40 --bin pc --match sub_00659A40
// bin: pc
// va: 0x00659A40
// what: pure3d::d3dContext slot 60: for light n (0 to 7) stores three floats in the block +0x154, then slot 131 with (n, 0) (label: set context light cone).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129();
        virtual void vfunc_130();
        virtual void vfunc_131(int light, int a2);
        void sub_00659A40(int light, float a, float b, float c);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659A40(int light, float a, float b, float c)
{
    if (light < 8) {
        m_Field154->m_Field04[light].m_Field64 = a;
        m_Field154->m_Field04[light].m_Field68 = b;
        m_Field154->m_Field04[light].m_Field6C = c;
        vfunc_131(light, 0);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_61 (0x00659A90, 106 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Fetches the later set of three stored values for a slot, zeroing the outputs when the slot is eight or higher.
// ============================================================================
// bin: pc
// va: 0x00659A90
// what: Fetches the later set of three stored values for a slot, zeroing the outputs when the slot is eight or higher.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00659A90.cpp --va 0x00659A90 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_61@d3dContext@pure3d@@|vfunc_61@d3dContext@pure3d@' --size 106

struct Unk_00659A90 {
    char pad_00[0x68]; /* off 0x0 */
    int unk68;         /* off 0x68 */
    int unk6c;         /* off 0x6C */
    int unk70;         /* off 0x70 */
};

class Class_00659A90 {
  public:
    void sub_00659A90(int a1, int a2, int a3, int a4);
    char m_pad00[0x154];
    int m_Field154; // +0x154
};

void Class_00659A90::sub_00659A90(int a1, int a2, int a3, int a4) {
    if (a1 < 8) {
        int value = ((a1 << 5) - a1) << 2;
        *(int *)a2 = ((Unk_00659A90 *)(m_Field154 + value))->unk68;
        *(int *)a3 = ((Unk_00659A90 *)(m_Field154 + value))->unk6c;
        *(int *)a4 = ((Unk_00659A90 *)(m_Field154 + value))->unk70;
        return;
    }
    *(int *)a4 = 0;
    *(int *)a3 = 0;
    *(int *)a2 = 0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_63 (0x00659B10, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_64 (0x0029E160), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_63 (0x00659B10, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual int vfunc_63();
    char m_pad04[0x14C];
    int m_Field150; // +0x150
};

int d3dContext::vfunc_63()
{
    return *(int*)(m_Field150 + 4);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_65 (0x00659B60, 66 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 65: writes the four bytes at +0x18 of the block +0x150 to the four places given.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659B60.cpp --va 0x00659B60 --bin pc --match sub_00659B60
// bin: pc
// va: 0x00659B60
// what: pure3d::d3dContext slot 65: writes the four bytes at +0x18 of the block +0x150 to the four places given.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_00659B60(unsigned char* a, unsigned char* b, unsigned char* c, unsigned char* d);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659B60(unsigned char* a, unsigned char* b, unsigned char* c, unsigned char* d)
{
    *a = m_Field150->m_Field18;
    *b = m_Field150->m_Field19;
    *c = m_Field150->m_Field1A;
    *d = m_Field150->m_Field1B;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_67 (0x00659BC0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_68 (0x0029E210), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_67 (0x00659BC0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual bool vfunc_67();
    char m_pad04[0x14C];
    int m_Field150; // +0x150
};

bool d3dContext::vfunc_67()
{
    return *(bool*)(m_Field150 + 8);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_69 (0x00659BE0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_70 (0x0029E240), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_69 (0x00659BE0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual int vfunc_69();
    char m_pad04[0x14C];
    int m_Field150; // +0x150
};

int d3dContext::vfunc_69()
{
    return *(int*)(m_Field150 + 12);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_71 (0x00659C00, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_72 (0x0029E270), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_71 (0x00659C00, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual bool vfunc_71();
    char m_pad04[0x14C];
    int m_Field150; // +0x150
};

bool d3dContext::vfunc_71()
{
    return *(bool*)(m_Field150 + 16);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_73 (0x00659C20, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_74 (0x0029E2A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_73 (0x00659C20, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual bool vfunc_73();
    char m_pad04[0x158];
    int m_Field15C; // +0x15C
};

bool d3dContext::vfunc_73()
{
    return *(bool*)(m_Field15C + 4);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_75 (0x00659C40, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_76 (0x0029E2D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_75 (0x00659C40, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual int vfunc_75();
    char m_pad04[0x158];
    int m_Field15C; // +0x15C
};

int d3dContext::vfunc_75()
{
    return *(int*)(m_Field15C + 8);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_77 (0x00659C60, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_78 (0x0029E300), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_77 (0x00659C60, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual int vfunc_77();
    char m_pad04[0x158];
    int m_Field15C; // +0x15C
};

int d3dContext::vfunc_77()
{
    return *(int*)(m_Field15C + 12);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_79 (0x00659C80, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_80 (0x0029E330), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_79 (0x00659C80, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual int vfunc_79();
    char m_pad04[0x158];
    int m_Field15C; // +0x15C
};

int d3dContext::vfunc_79()
{
    return *(int*)(m_Field15C + 16);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_81 (0x00659CA0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_82 (0x0029E360), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_81 (0x00659CA0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual int vfunc_81();
    char m_pad04[0x158];
    int m_Field15C; // +0x15C
};

int d3dContext::vfunc_81()
{
    return *(int*)(m_Field15C + 20);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_83 (0x00659CE0, 48 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 83: writes the three values at +0x18 of the block +0x15C to the three places given.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659CE0.cpp --va 0x00659CE0 --bin pc --match sub_00659CE0
// bin: pc
// va: 0x00659CE0
// what: pure3d::d3dContext slot 83: writes the three values at +0x18 of the block +0x15C to the three places given.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_00659CE0(int* a, int* b, int* c);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659CE0(int* a, int* b, int* c)
{
    *a = m_Field15C->m_Field18;
    *b = m_Field15C->m_Field1C;
    *c = m_Field15C->m_Field20;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_85 (0x00659D20, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_86 (0x0029E400), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_85 (0x00659D20, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual int vfunc_85();
    char m_pad04[0x14C];
    int m_Field150; // +0x150
};

int d3dContext::vfunc_85()
{
    return *(int*)(m_Field150 + 20);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_87 (0x00659D40, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_88 (0x0029E430), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_87 (0x00659D40, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual bool vfunc_87();
    char m_pad04[0x154];
    int m_Field158; // +0x158
};

bool d3dContext::vfunc_87()
{
    return *(bool*)(m_Field158 + 4);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_89 (0x00659D80, 48 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 89: writes the three values at +8 of the fog block +0x158 to the three places given (label: get context fog parameters).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659D80.cpp --va 0x00659D80 --bin pc --match sub_00659D80
// bin: pc
// va: 0x00659D80
// what: pure3d::d3dContext slot 89: writes the three values at +8 of the fog block +0x158 to the three places given (label: get context fog parameters).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_00659D80(int* a, int* b, int* c);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659D80(int* a, int* b, int* c)
{
    *a = m_Field158->m_Field08;
    *b = m_Field158->m_Field0C;
    *c = m_Field158->m_Field10;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_90 (0x00659DB0, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 90: stores the argument at +0x208, limited to 255.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659DB0.cpp --va 0x00659DB0 --bin pc --match sub_00659DB0
// bin: pc
// va: 0x00659DB0
// what: pure3d::d3dContext slot 90: stores the argument at +0x208, limited to 255.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_00659DB0(unsigned int value);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

void pure3d::d3dContext::sub_00659DB0(unsigned int value)
{
    if (value > 0xFF) {
        m_Field208 = 0xFF;
    } else {
        m_Field208 = value;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_91 (0x00659DE0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_92 (0x0029E4E0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_91 (0x00659DE0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual int vfunc_91();
    char m_pad04[0x204];
    int m_Field208; // +0x208
};

int d3dContext::vfunc_91()
{
    return m_Field208;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_93 (0x00659DF0, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the table entry at the given index, converted to an integer.
// ============================================================================
// bin: pc
// va: 0x00659DF0
// what: Returns the table entry at the given index, converted to an integer.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_0029C2D0 (Proto 0x0029C2D0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00659DF0
// what:
// tool: the portal's starter code (no AI)

// sub_00659DF0 (Proto 0x00659DF0, 44 bytes)

class Class_00659DF0 {
  public:
    int sub_00659DF0(int arg0);
    char pad_00[0x160]; /* off 0x0 */
    float unk160[1];    /* off 0x160 */
};

int Class_00659DF0::sub_00659DF0(int arg0) {
    float value = unk160[arg0];
    return (int)value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_94 (0x00659E20, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 94: returns the float at index of the table +0x160.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659E20.cpp --va 0x00659E20 --bin pc --match sub_00659E20
// bin: pc
// va: 0x00659E20
// what: pure3d::d3dContext slot 94: returns the float at index of the table +0x160.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        float sub_00659E20(int index);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

float pure3d::d3dContext::sub_00659E20(int index)
{
    return m_Field160[index];
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_96 (0x00659E30, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 96: stores a flag at +0x204.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659E30.cpp --va 0x00659E30 --bin pc --match sub_00659E30
// bin: pc
// va: 0x00659E30
// what: pure3d::d3dContext slot 96: stores a flag at +0x204.
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot / member as in the PC list
// tool: claude-fable-5-2

namespace pure3d
{
    // What +0x14C points at: the values the next clear uses.
    struct d3dContext_ClearState
    {
        int m_Field00;
        unsigned int m_Field04;   // +0x04 colour
        float m_Field08;          // +0x08 depth
        unsigned int m_Field0C;   // +0x0C stencil
    };

    class d3dContext_Declarations
    {
    public:
        void* sub_00656C50();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        void sub_00659E30(bool value);
        void sub_00652BC0();

        char m_pad00[0x4C];
        int m_Field4C;                          // +0x4C
        char m_pad50[0xFC];
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[0x10];
        float m_Field160[0x29];                 // +0x160
        bool m_Field204;                        // +0x204
        char m_pad205[7];
        bool m_Field20C;                        // +0x20C
        char m_pad20D[0xC7];
        d3dContext_Declarations* m_Field2D4;    // +0x2D4
        char m_pad2D8[0x260];
        bool m_Field538;                        // +0x538
        char m_pad539[3];
        float m_Field53C;                       // +0x53C
    };
}

void pure3d::d3dContext::sub_00659E30(bool value)
{
    m_Field204 = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_97 (0x00659E40, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_98 (0x0029E540), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_97 (0x00659E40, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual bool vfunc_97();
    char m_pad04[0x200];
    bool m_Field204; // +0x204
};

bool d3dContext::vfunc_97()
{
    return m_Field204;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_17 (0x00659FE0, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 17: pushes the chosen matrix stack: the new top is a copy of the old one (label: push a copy of the current context matrix).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659FE0.cpp --va 0x00659FE0 --bin pc --match sub_00659FE0
// bin: pc
// va: 0x00659FE0
// what: pure3d::d3dContext slot 17: pushes the chosen matrix stack: the new top is a copy of the old one (label: push a copy of the current context matrix).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        void sub_00659FE0(int which);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x298];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_00659FE0(int which)
{
    d3dContext_MatrixStack* stack = m_Field124[which];
    stack->m_Field08++;
    stack->m_Field0C[stack->m_Field08] = stack->m_Field0C[stack->m_Field08 - 1];
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_18 (0x0065A010, 27 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Drops a reference count on the indexed entry and calls a virtual notify method with that index.
// ============================================================================
// bin: pc
// va: 0x0065A010
// what: Drops a reference count on the indexed entry and calls a virtual notify method with that index.
// tool: claude-haiku
struct Elem
{
    int pad0;
    int pad1;
    int refs;
};

#define VV(n) virtual void v##n() {}

struct Obj
{
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6) VV(7) VV(8) VV(9)
    VV(10) VV(11) VV(12) VV(13) VV(14) VV(15) VV(16) VV(17) VV(18) VV(19)
    VV(20) VV(21) VV(22) VV(23) VV(24) VV(25) VV(26) VV(27) VV(28) VV(29)
    VV(30) VV(31) VV(32) VV(33) VV(34) VV(35) VV(36) VV(37) VV(38) VV(39)
    VV(40) VV(41) VV(42) VV(43) VV(44) VV(45) VV(46) VV(47) VV(48) VV(49)
    VV(50) VV(51) VV(52) VV(53) VV(54) VV(55) VV(56) VV(57) VV(58) VV(59)
    VV(60) VV(61) VV(62) VV(63) VV(64) VV(65) VV(66) VV(67) VV(68) VV(69)
    VV(70) VV(71) VV(72) VV(73) VV(74) VV(75) VV(76) VV(77) VV(78) VV(79)
    VV(80) VV(81) VV(82) VV(83) VV(84) VV(85) VV(86) VV(87) VV(88) VV(89)
    VV(90) VV(91) VV(92) VV(93) VV(94) VV(95) VV(96) VV(97) VV(98) VV(99)
    VV(100) VV(101) VV(102) VV(103) VV(104) VV(105) VV(106) VV(107) VV(108) VV(109)
    VV(110) VV(111) VV(112) VV(113) VV(114) VV(115) VV(116) VV(117) VV(118) VV(119)
    VV(120) VV(121) VV(122) VV(123) VV(124) VV(125) VV(126) VV(127) VV(128)
    virtual void v129(int a) {}
    char pad[0x120];
    Elem* arr[1];
    void sub_0065A010(int a);
};

void Obj::sub_0065A010(int a)
{
    Elem* e = arr[a];
    e->refs--;
    return this->v129(a);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_20 (0x0065A030, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 20: returns the top matrix of the matrix stack chosen by the argument (label: get current context matrix).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065A030.cpp --va 0x0065A030 --bin pc --match sub_0065A030
// bin: pc
// va: 0x0065A030
// what: pure3d::d3dContext slot 20: returns the top matrix of the matrix stack chosen by the argument (label: get current context matrix).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        d3dContext_Matrix* sub_0065A030(int which);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

pure3d::d3dContext_Matrix* pure3d::d3dContext::sub_0065A030(int which)
{
    d3dContext_MatrixStack* stack = m_Field124[which];
    return &stack->m_Field0C[stack->m_Field08];
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_23 (0x0065A050, 82 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext slot 23: pushes the chosen matrix stack, makes the new top the identity, slot 129 (label: push an identity context matrix).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065A050.cpp --va 0x0065A050 --bin pc --match sub_0065A050
// bin: pc
// va: 0x0065A050
// what: pure3d::d3dContext slot 23: pushes the chosen matrix stack, makes the new top the identity, slot 129 (label: push an identity context matrix).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix) = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall SetViewport(const void* viewport) = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(unsigned int value) : m_Field00(value) {}
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        void sub_006608C0();   // identity
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Vector
    {
        float x, y, z;
    };

    struct d3dContext_Light
    {
        d3dContext_Vector m_Field00;   // +0x00 position
        char m_pad0C[0x14];
        d3dContext_Vector m_Field20;   // +0x20 direction
        char m_pad2C[0x28];
        float m_Field54;      // +0x54 range
        float m_Field58, m_Field5C, m_Field60;   // +0x58 attenuation
        float m_Field64, m_Field68, m_Field6C;   // +0x64 cone
        int m_Field70;        // +0x70 type
        d3dContext_Colour m_Field74;   // +0x74 colour
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_Four
    {
        float m_Field00, m_Field04, m_Field08, m_Field0C;
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;              // +0x10
        d3dContext_Four m_Field14;  // +0x14 camera window
        d3dContext_Four m_Field24;  // +0x24 camera frustum
    };

    struct d3dContext_Bytes
    {
        char m_pad00[0x18];
        unsigned char m_Field18, m_Field19, m_Field1A, m_Field1B;   // +0x18
    };

    struct d3dContext_Three
    {
        char m_pad00[8];
        int m_Field08, m_Field0C, m_Field10;   // +0x08
        char m_pad14[4];
        int m_Field18, m_Field1C, m_Field20;   // +0x18
    };

    // The viewport handed to the device: x, y, width, height, nearest and farthest depth.
    struct d3dContext_Viewport
    {
        unsigned int m_Field00[4];
        float m_Field10;   // +0x10
        float m_Field14;   // +0x14
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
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
        virtual void vfunc_45();
        virtual void vfunc_46();
        virtual void vfunc_47();
        virtual void vfunc_48();
        virtual void vfunc_49();
        virtual void vfunc_50();
        virtual void vfunc_51();
        virtual void vfunc_52();
        virtual void vfunc_53();
        virtual void vfunc_54();
        virtual void vfunc_55();
        virtual void vfunc_56();
        virtual void vfunc_57();
        virtual void vfunc_58();
        virtual void vfunc_59();
        virtual void vfunc_60();
        virtual void vfunc_61();
        virtual void vfunc_62();
        virtual void vfunc_63();
        virtual void vfunc_64();
        virtual void vfunc_65();
        virtual void vfunc_66();
        virtual void vfunc_67();
        virtual void vfunc_68();
        virtual void vfunc_69();
        virtual void vfunc_70();
        virtual void vfunc_71();
        virtual void vfunc_72();
        virtual void vfunc_73();
        virtual void vfunc_74();
        virtual void vfunc_75();
        virtual void vfunc_76();
        virtual void vfunc_77();
        virtual void vfunc_78();
        virtual void vfunc_79();
        virtual void vfunc_80();
        virtual void vfunc_81();
        virtual void vfunc_82();
        virtual void vfunc_83();
        virtual void vfunc_84();
        virtual void vfunc_85();
        virtual void vfunc_86();
        virtual void vfunc_87();
        virtual void vfunc_88();
        virtual void vfunc_89();
        virtual void vfunc_90();
        virtual void vfunc_91();
        virtual void vfunc_92();
        virtual void vfunc_93();
        virtual void vfunc_94();
        virtual void vfunc_95();
        virtual void vfunc_96();
        virtual void vfunc_97();
        virtual void vfunc_98();
        virtual void vfunc_99();
        virtual void vfunc_100();
        virtual void vfunc_101();
        virtual void vfunc_102();
        virtual void vfunc_103();
        virtual void vfunc_104();
        virtual void vfunc_105();
        virtual void vfunc_106();
        virtual void vfunc_107();
        virtual void vfunc_108();
        virtual void vfunc_109();
        virtual void vfunc_110();
        virtual void vfunc_111();
        virtual void vfunc_112();
        virtual void vfunc_113();
        virtual void vfunc_114();
        virtual void vfunc_115();
        virtual void vfunc_116();
        virtual void vfunc_117();
        virtual void vfunc_118();
        virtual void vfunc_119();
        virtual void vfunc_120();
        virtual void vfunc_121();
        virtual void vfunc_122();
        virtual void vfunc_123();
        virtual void vfunc_124();
        virtual void vfunc_125();
        virtual void vfunc_126();
        virtual void vfunc_127();
        virtual void vfunc_128();
        virtual void vfunc_129(int which);
        void sub_0065A050(int which);
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        d3dContext_Matrix m_FieldCC;            // +0xCC
        char m_pad10C[0x18];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        d3dContext_Bytes* m_Field150;           // +0x150
        d3dContext_LightState* m_Field154;      // +0x154
        d3dContext_Three* m_Field158;           // +0x158 fog
        d3dContext_Three* m_Field15C;           // +0x15C
        char m_pad160[0xA8];
        unsigned int m_Field208;                // +0x208
        char m_pad20C;
        bool m_Field20D;                        // +0x20D
        char m_pad20E[2];
        float m_Field210;                       // +0x210
        char m_pad214[4];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[4];
        d3dContext_Viewport m_Field238;         // +0x238
        char m_pad250[0x88];
        d3dContext_Matrix m_Field2D8[8];        // +0x2D8 one per light
        bool m_Field4D8[8];                     // +0x4D8
        bool m_Field4E0;                        // +0x4E0
        char m_pad4E1[7];
        __int64 m_Field4E8;                     // +0x4E8
        float m_Field4F0;                       // +0x4F0
    };
}

void pure3d::d3dContext::sub_0065A050(int which)
{
    d3dContext_MatrixStack* stack = m_Field124[which];
    stack->m_Field08++;
    stack->m_Field0C[stack->m_Field08] = stack->m_Field0C[stack->m_Field08 - 1];
    d3dContext_MatrixStack* top = m_Field124[which];
    top->m_Field0C[top->m_Field08].sub_006608C0();
    vfunc_129(which);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_24 (0x0065A0B0, 86 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Pushes the selected matrix stack, loads the supplied matrix, and notifies the object of the changed stack.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065A0B0.cpp --va 0x0065A0B0 --bin pc --match sub_0065A0B0@Class_0065A0B0
// bin: pc
// what: Pushes the selected matrix stack, loads the supplied matrix, and notifies the object of the changed stack.
// va: 0x0065A0B0
// tool: claude-opus
// how: read

struct Blk { int v[16]; };
struct MatStack {
    int m_00, m_04; int m_Top; Blk* m_Data;
    void Push(){ ++m_Top; m_Data[m_Top] = m_Data[m_Top-1]; }
    void Load(const Blk* b){ m_Data[m_Top] = *b; }
};
#define V4(a,b,c,d) virtual void a(); virtual void b(); virtual void c(); virtual void d();
class Class_0065A0B0
{
public:
    V4(v000,v001,v002,v003) V4(v004,v005,v006,v007) V4(v008,v009,v010,v011) V4(v012,v013,v014,v015)
    V4(v016,v017,v018,v019) V4(v020,v021,v022,v023) V4(v024,v025,v026,v027) V4(v028,v029,v030,v031)
    V4(v032,v033,v034,v035) V4(v036,v037,v038,v039) V4(v040,v041,v042,v043) V4(v044,v045,v046,v047)
    V4(v048,v049,v050,v051) V4(v052,v053,v054,v055) V4(v056,v057,v058,v059) V4(v060,v061,v062,v063)
    V4(v064,v065,v066,v067) V4(v068,v069,v070,v071) V4(v072,v073,v074,v075) V4(v076,v077,v078,v079)
    V4(v080,v081,v082,v083) V4(v084,v085,v086,v087) V4(v088,v089,v090,v091) V4(v092,v093,v094,v095)
    V4(v096,v097,v098,v099) V4(v100,v101,v102,v103) V4(v104,v105,v106,v107) V4(v108,v109,v110,v111)
    V4(v112,v113,v114,v115) V4(v116,v117,v118,v119) V4(v120,v121,v122,v123) V4(v124,v125,v126,v127)
    virtual void v128();
    virtual void v129(int idx);
    void sub_0065A0B0(int idx, const Blk* src);
    char m_pad04[0x120];
    MatStack* m_Field124[16];
};

void Class_0065A0B0::sub_0065A0B0(int idx, const Blk* src)
{
    m_Field124[idx]->Push();
    m_Field124[idx]->Load(src);
    v129(idx);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_25 (0x0065A110, 118 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Pushes a copy of the current matrix, combines it with the supplied matrix and notifies the indexed target.
// ============================================================================
// bin: pc
// va: 0x0065A110
// what: Pushes a copy of the current matrix, combines it with the supplied matrix and notifies the indexed target.
// tool: gpt-6.1-sol
// how: read

struct Blk { int d[16];void sub_006614D0(const Blk&,const Blk&);};
struct Rec {char pad[8];int count;Blk*data;};
struct Self{
virtual void v0();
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
virtual void v64();
virtual void v65();
virtual void v66();
virtual void v67();
virtual void v68();
virtual void v69();
virtual void v70();
virtual void v71();
virtual void v72();
virtual void v73();
virtual void v74();
virtual void v75();
virtual void v76();
virtual void v77();
virtual void v78();
virtual void v79();
virtual void v80();
virtual void v81();
virtual void v82();
virtual void v83();
virtual void v84();
virtual void v85();
virtual void v86();
virtual void v87();
virtual void v88();
virtual void v89();
virtual void v90();
virtual void v91();
virtual void v92();
virtual void v93();
virtual void v94();
virtual void v95();
virtual void v96();
virtual void v97();
virtual void v98();
virtual void v99();
virtual void v100();
virtual void v101();
virtual void v102();
virtual void v103();
virtual void v104();
virtual void v105();
virtual void v106();
virtual void v107();
virtual void v108();
virtual void v109();
virtual void v110();
virtual void v111();
virtual void v112();
virtual void v113();
virtual void v114();
virtual void v115();
virtual void v116();
virtual void v117();
virtual void v118();
virtual void v119();
virtual void v120();
virtual void v121();
virtual void v122();
virtual void v123();
virtual void v124();
virtual void v125();
virtual void v126();
virtual void v127();
virtual void v128();
virtual void v129(int);
char pad04[0x120];Rec*records[1];
void sub_0065A110(int,const Blk&);
};
void Self::sub_0065A110(int idx,const Blk& a2){
 Rec*r=records[idx];
 ++r->count;
 r->data[r->count]=r->data[r->count-1];
 r=records[idx];
 Blk tmp;
 tmp.sub_006614D0(a2,r->data[r->count]);
 r->data[r->count]=tmp;
 v129(idx);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_114 (0x0065A190, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: pure3d::d3dContext: multiplies the top of stack 0 with the matrix +0x4C into +0x8C (0x6614D0), returns it (label: get context projection product).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065A190.cpp --va 0x0065A190 --bin pc --match sub_0065A190
// bin: pc
// va: 0x0065A190
// what: pure3d::d3dContext: multiplies the top of stack 0 with the matrix +0x4C into +0x8C (0x6614D0), returns it (label: get context projection product).
// unit: pure3d::d3dContext (PC only code: Direct3D 9); class from RTTI, slot as in the PC list
// names: ScarfaceRecomp Pure3D recovery (DXcool223_DX)
// tool: claude-fable-5-2

// The part of the Direct3D 9 device interface these functions use; method numbers as in the DirectX 9 SDK header.
struct IDirect3DDevice9
{
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value) = 0;
};

namespace pure3d
{
    struct d3dContext_Colour
    {
        d3dContext_Colour(const d3dContext_Colour& other) : m_Field00(other.m_Field00) {}
        unsigned int m_Field00;
    };

    struct d3dContext_Matrix
    {
        void sub_006614D0(const d3dContext_Matrix* a, const d3dContext_Matrix* b);
        float m_Field00[16];
    };

    // One matrix stack: +8 the index of the top, +0xC the matrices.
    struct d3dContext_MatrixStack
    {
        char m_pad00[8];
        int m_Field08;                 // +0x08
        d3dContext_Matrix* m_Field0C;  // +0x0C
    };

    // One of the eight lights, 0x7C bytes.
    struct d3dContext_Light
    {
        char m_pad00[0x54];
        float m_Field54;      // +0x54 range
        char m_pad58[0x18];
        int m_Field70;        // +0x70 type
        char m_pad74[4];
        bool m_Field78;       // +0x78 enabled
    };

    // What +0x154 points at: eight lights from +4, the ambient colour behind them.
    struct d3dContext_LightState
    {
        int m_Field00;
        d3dContext_Light m_Field04[8];     // +0x04
        d3dContext_Colour m_Field3E4;      // +0x3E4
    };

    struct d3dContext_ClearState
    {
        char m_pad00[0x10];
        int m_Field10;   // +0x10
    };

    class d3dContext_Part218
    {
    public:
        void sub_00649640();
    };

    // The Direct3D 9 drawing context of the PC build (class name from the game's type information).
    class d3dContext
    {
    public:
        virtual void vfunc_00();
        d3dContext_Matrix* sub_0065A190();
        char m_pad04[8];
        d3dContext_Matrix m_Field0C;            // +0x0C
        d3dContext_Matrix m_Field4C;            // +0x4C
        d3dContext_Matrix m_Field8C;            // +0x8C
        char m_padCC[0x58];
        d3dContext_MatrixStack* m_Field124[10]; // +0x124
        d3dContext_ClearState* m_Field14C;      // +0x14C
        char m_pad150[4];
        d3dContext_LightState* m_Field154;      // +0x154
        char m_pad158[0xB0];
        unsigned int m_Field208;                // +0x208
        char m_pad20C[0xC];
        d3dContext_Part218* m_Field218;         // +0x218
        char m_pad21C[0x14];
        IDirect3DDevice9* m_Field230;           // +0x230 the device
        char m_pad234[0x2B4];
        __int64 m_Field4E8;                     // +0x4E8
    };
}

pure3d::d3dContext_Matrix* pure3d::d3dContext::sub_0065A190()
{
    d3dContext_MatrixStack* stack = m_Field124[0];
    m_Field8C.sub_006614D0(&stack->m_Field0C[stack->m_Field08], &m_Field4C);
    return &m_Field8C;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_99 (0x0065A1C0, 259 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065A1C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065A1C0.cpp --va 0x0065A1C0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_99@d3dContext@pure3d@@|vfunc_99@d3dContext@pure3d@' --size 259

struct Unk_0065A1C0 {
    char pad_00[8]; /* off 0x0 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
};

struct Unk_0065A1C0_7 {
    char pad_00[8]; /* off 0x0 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
};

struct Unk_0065A1C0_8 {
    char pad_00[8]; /* off 0x0 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
};

struct Unk_0065A1C0_9 {
    char pad_00[8]; /* off 0x0 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
};

struct Unk_0065A1C0_10 {
    char pad_00[8]; /* off 0x0 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
};

struct Unk_0065A1C0_2 {
    virtual void vfunc_00(int);
};

struct Unk_0065A1C0_3 {
    virtual void vfunc_00(int);
};

struct Unk_0065A1C0_4 {
    virtual void vfunc_00(int);
};

struct Unk_0065A1C0_5 {
    virtual void vfunc_00(int);
};

struct Unk_0065A1C0_6 {
    virtual void vfunc_00(int);
};

class Class_0065A1C0 {
  public:
    void sub_0065A1C0(bool a1);
    char m_pad00[0x138]; /* off 0x0 */
    int m_Field138;      /* off 0x138 */
    int m_Field13C;      /* off 0x13C */
    int m_Field140;      /* off 0x140 */
    int m_Field144;      /* off 0x144 */
    int m_Field148;      /* off 0x148 */
    int m_Field14C;      /* off 0x14C */
    int m_Field150;      /* off 0x150 */
    int m_Field154;      /* off 0x154 */
    int m_Field158;      /* off 0x158 */
    int m_Field15C;      /* off 0x15C */
};

void Class_0065A1C0::sub_0065A1C0(bool a1) {
    int value = 0;
    value |= -1;
    if (a1 & 1) {
        ((Unk_0065A1C0 *)m_Field13C)->unk08 += value;
        Unk_0065A1C0_2 *elem =
            (Unk_0065A1C0_2 *)(((Unk_0065A1C0 *)m_Field13C)->unk0C +
                               ((((Unk_0065A1C0 *)m_Field13C)->unk08 * 8) - ((Unk_0065A1C0 *)m_Field13C)->unk08) * 4);
        m_Field150 = (int)elem;
        elem->vfunc_00((int)this);
    }
    if (a1 & 2) {
        ((Unk_0065A1C0_7 *)m_Field138)->unk08 += value;
        Unk_0065A1C0_3 *elem =
            (Unk_0065A1C0_3 *)(((Unk_0065A1C0_7 *)m_Field138)->unk0C +
                               ((((((Unk_0065A1C0_7 *)m_Field138)->unk08 * 8) - ((Unk_0065A1C0_7 *)m_Field138)->unk08) +
                                 ((((Unk_0065A1C0_7 *)m_Field138)->unk08 * 8) -
                                  ((Unk_0065A1C0_7 *)m_Field138)->unk08)) -
                                ((Unk_0065A1C0_7 *)m_Field138)->unk08) *
                                   4);
        m_Field14C = (int)elem;
        elem->vfunc_00((int)this);
    }
    if (a1 & 4) {
        ((Unk_0065A1C0_8 *)m_Field140)->unk08 += value;
        Unk_0065A1C0_4 *elem =
            (Unk_0065A1C0_4
                 *)(((Unk_0065A1C0_8 *)m_Field140)->unk0C +
                    ((((((Unk_0065A1C0_8 *)m_Field140)->unk08 << 6) - ((Unk_0065A1C0_8 *)m_Field140)->unk08) +
                      ((((Unk_0065A1C0_8 *)m_Field140)->unk08 << 6) - ((Unk_0065A1C0_8 *)m_Field140)->unk08) +
                      ((((Unk_0065A1C0_8 *)m_Field140)->unk08 << 6) - ((Unk_0065A1C0_8 *)m_Field140)->unk08) +
                      ((((Unk_0065A1C0_8 *)m_Field140)->unk08 << 6) - ((Unk_0065A1C0_8 *)m_Field140)->unk08)) -
                     ((Unk_0065A1C0_8 *)m_Field140)->unk08) *
                        4);
        m_Field154 = (int)elem;
        elem->vfunc_00((int)this);
    }
    if (a1 & 8) {
        ((Unk_0065A1C0_9 *)m_Field144)->unk08 += value;
        Unk_0065A1C0_5 *elem =
            (Unk_0065A1C0_5 *)(((Unk_0065A1C0_9 *)m_Field144)->unk0C +
                               ((((Unk_0065A1C0_9 *)m_Field144)->unk08 + (((Unk_0065A1C0_9 *)m_Field144)->unk08 * 4)) *
                                4));
        m_Field158 = (int)elem;
        elem->vfunc_00((int)this);
    }
    if (a1 & 16) {
        ((Unk_0065A1C0_10 *)m_Field148)->unk08 += value;
        Unk_0065A1C0_6 *elem = (Unk_0065A1C0_6 *)(((Unk_0065A1C0_10 *)m_Field148)->unk0C +
                                                  ((((Unk_0065A1C0_10 *)m_Field148)->unk08 +
                                                    (((Unk_0065A1C0_10 *)m_Field148)->unk08 * 8)) *
                                                   4));
        m_Field15C = (int)elem;
        elem->vfunc_00((int)this);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_121 (0x0065A430, 515 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Allocates five matrix arrays containing 32, 2, 2, 2, and 2 elements and initializes every matrix to identity.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065A430.cpp --va 0x0065A430 --bin pc --match sub_0065A430@Self
// bin: pc
// what: Allocates five matrix arrays containing 32, 2, 2, 2, and 2 elements and initializes every matrix to identity.
// va: 0x0065A430
// tool: claude-haiku
// how: read

extern "C" void* OperatorNew(unsigned int);
extern "C" char DAT_007683f4;
extern "C" char DAT_00768638;

namespace math {
struct Matrix {
  void sub_006608C0();
};
}

struct Arr {
  void* vt;
  int count;
  int pad8;
  void* data;
};

__forceinline Arr* MakeArr(int count, unsigned size) {
  Arr* p = (Arr*)OperatorNew(0x10);
  Arr* r;
  if (p) {
    p->vt = (void*)&DAT_007683f4;
    p->data = OperatorNew(size);
    p->pad8 = 0;
    p->count = count;
    p->vt = (void*)&DAT_00768638;
    for (int i = 0, off = 0; i < p->count; ++i, off += 0x40)
      ((math::Matrix*)((char*)p->data + off))->sub_006608C0();
    r = p;
  } else {
    r = 0;
  }
  return r;
}

struct Self {
  char pad0[0x124];
  Arr* f124;
  Arr* f128;
  Arr* f12c;
  Arr* f130;
  Arr* f134;
  void sub_0065A430();
};

void Self::sub_0065A430() {
  f124 = MakeArr(0x20, 0x800);
  f128 = MakeArr(2, 0x80);
  f12c = MakeArr(2, 0x80);
  f130 = MakeArr(2, 0x80);
  f134 = MakeArr(2, 0x80);
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_122 (0x0065AA00, 286 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates the graphics context's five resource pools, each with four entries, and stores where each pool's data ends.
// ============================================================================
// bin: pc
// va: 0x0065AA00
// what: Creates the graphics context's five resource pools, each with four entries, and stores where each pool's data ends.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065AA00.cpp --va 0x0065AA00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_122@d3dContext@pure3d@@|vfunc_122@d3dContext@pure3d@' --size 286

// origin-what: Creates the graphics context's five resource pools, each with four entries, and stores where each pool's data ends.
// origin-how: twin
// unit: same source as xb 0x0029F050 (pure3d::d3dContext::vfunc_122): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

struct Unk_0065AA00 {
    char pad_00[0x138]; /* off 0x0 */
    int unk138;         /* off 0x138 */
    int unk13c;         /* off 0x13c */
    int unk140;         /* off 0x140 */
    int unk144;         /* off 0x144 */
    int unk148;         /* off 0x148 */
    int unk14c;         /* off 0x14c */
    int unk150;         /* off 0x150 */
    int unk154;         /* off 0x154 */
    int unk158;         /* off 0x158 */
    int unk15c;         /* off 0x15c */
};

struct Unk_0065AA00_2 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int unk0c;        /* off 0xc */
};

struct Unk_0065AA00_3 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int unk0c;        /* off 0xc */
};

struct Unk_0065AA00_4 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int unk0c;        /* off 0xc */
};

struct Unk_0065AA00_5 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int unk0c;        /* off 0xc */
};

struct Unk_0065AA00_6 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int unk0c;        /* off 0xc */
};

extern "C" int __cdecl sub_0043CE00(...);
struct C_0029ed60 {
    int sub_0065A650(unsigned int);
};
struct C_0029edf0 {
    int sub_0065A700(unsigned int);
};
struct C_0029ee80 {
    int sub_0065A800(unsigned int);
};
struct C_0029ef30 {
    int sub_0065A8C0(unsigned int);
};
struct C_0029efc0 {
    int sub_0065A960(unsigned int);
};

extern "C" int __fastcall sub_0065AA00(char *value, int unused) {
    Unk_0065AA00 *self = (Unk_0065AA00 *)value;
    int ptr2;
    int ptr3;
    int ptr5;
    int ptr6;
    int ptr8;
    int ptr9;
    int ptr11;
    int ptr12;
    int ptr14;
    int ptr15;
    int ptr = (int)sub_0043CE00((unsigned int)16);
    if (ptr != 0) {
        ptr2 = ptr;
        ptr3 = (int)((C_0029ed60 *)ptr2)->sub_0065A650((unsigned int)4);
    } else {
        ptr3 = 0;
    }
    self->unk138 = ptr3;
    int value2 = ((Unk_0065AA00_2 *)ptr3)->unk08;
    int value3 = ((Unk_0065AA00_2 *)ptr3)->unk0c;
    int value4 = value2 * 52;
    int value5 = value4 + value3;
    self->unk14c = value5;
    int ptr4 = (int)sub_0043CE00((unsigned int)16);
    if (ptr4 != 0) {
        ptr5 = ptr4;
        ptr6 = (int)((C_0029edf0 *)ptr5)->sub_0065A700((unsigned int)4);
    } else {
        ptr6 = 0;
    }
    self->unk13c = ptr6;
    int value6 = ((Unk_0065AA00_3 *)ptr6)->unk08;
    int value7 = ((Unk_0065AA00_3 *)ptr6)->unk0c;
    int value8 = value6 * 28;
    int value9 = value8 + value7;
    self->unk150 = value9;
    int ptr7 = (int)sub_0043CE00((unsigned int)16);
    if (ptr7 != 0) {
        ptr8 = ptr7;
        ptr9 = (int)((C_0029ee80 *)ptr8)->sub_0065A800((unsigned int)4);
    } else {
        ptr9 = 0;
    }
    self->unk140 = ptr9;
    int value10 = ((Unk_0065AA00_4 *)ptr9)->unk08;
    int value11 = ((Unk_0065AA00_4 *)ptr9)->unk0c;
    int value12 = value10 * 1004;
    int value13 = value12 + value11;
    self->unk154 = value13;
    int ptr10 = (int)sub_0043CE00((unsigned int)16);
    if (ptr10 != 0) {
        ptr11 = ptr10;
        ptr12 = (int)((C_0029ef30 *)ptr11)->sub_0065A8C0((unsigned int)4);
    } else {
        ptr12 = 0;
    }
    self->unk144 = ptr12;
    int value14 = ((Unk_0065AA00_5 *)ptr12)->unk08;
    int value15 = ((Unk_0065AA00_5 *)ptr12)->unk0c;
    int value16 = value14 << 2;
    int value17 = value14 + value16;
    int value18 = value17 << 2;
    int value19 = value15 + value18;
    self->unk158 = value19;
    int ptr13 = (int)sub_0043CE00((unsigned int)16);
    if (ptr13 != 0) {
        ptr14 = ptr13;
        ptr15 = (int)((C_0029efc0 *)ptr14)->sub_0065A960((unsigned int)4);
    } else {
        ptr15 = 0;
    }
    self->unk148 = ptr15;
    int value20 = ((Unk_0065AA00_6 *)ptr15)->unk08;
    int result = ((Unk_0065AA00_6 *)ptr15)->unk0c;
    int value21 = value20 << 3;
    int value22 = value20 + value21;
    int value23 = value22 << 2;
    int value24 = result + value23;
    self->unk15c = value24;
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_98 (0x0065AB20, 409 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances the flag-selected record stacks, copies fields from their previous entries, and updates the current entry pointers.
// ============================================================================
// bin: pc
// va: 0x0065AB20
// what: Advances the flag-selected record stacks, copies fields from their previous entries, and updates the current entry pointers.
// tool: gpt-6.2-sol
// how: read

struct Hdr { int u0; int u4; int count; char* data; };

struct Ctl {
    char pad[0x138];
    Hdr* p138;
    Hdr* p13c;
    Hdr* p140;
    Hdr* p144;
    Hdr* p148;
    char* e14c;
    char* e150;
    char* e154;
    char* e158;
    char* e15c;

    void sub_0065AB20(unsigned char flags);
};

struct Small{char data[52];void sub_0065A2D0(const Small*);};
struct Large{char data[1004];void sub_0065A330(const Large*);};
extern "C" void __fastcall sub_0065A7A0(Hdr* h);

void Ctl::sub_0065AB20(unsigned char flags) {
    unsigned one = 1;
    if (flags & one) {
        sub_0065A7A0(p13c);
        e150 = p13c->data + p13c->count * 28;
    }
    if (flags & 2) {
        Hdr* h=p138;
        h->count+=one;
        Small* now=(Small*)h->data+h->count;
        now->sub_0065A2D0(now-1);
        e14c = p138->data + p138->count * 52;
    }
    if (flags & 4) {
        Hdr* h = p140;
        h->count += one;
        Large* now=(Large*)h->data+h->count;
        now->sub_0065A330(now-1);
        e154 = p140->data + p140->count * 1004;
    }
    if (flags & 8) {
        Hdr* h = p144;
        h->count += one;
        char* e = h->data + h->count * 20;
        char* prev = e - 20;
        e[4] = prev[4];
        *(int*)(e + 8) = *(int*)(prev + 8);
        *(int*)(e + 12) = *(int*)(prev + 12);
        *(int*)(e + 16) = *(int*)(prev + 16);
        e158 = p144->data + p144->count * 20;
    }
    if (flags & 0x10) {
        Hdr* h = p148;
        h->count += one;
        char* e = h->data + h->count * 36;
        char* prev = e - 36;
        e[4] = prev[4];
        *(int*)(e + 8) = *(int*)(prev + 8);
        *(int*)(e + 12) = *(int*)(prev + 12);
        *(int*)(e + 16) = *(int*)(prev + 16);
        *(int*)(e + 20) = *(int*)(prev + 20);
        *(int*)(e + 24) = *(int*)(prev + 24);
        *(int*)(e + 28) = *(int*)(prev + 28);
        *(int*)(e + 32) = *(int*)(prev + 32);
        e15c = p148->data + p148->count * 36;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_113 (0x006DD460, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_114 (0x0029D770), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_113 (0x006DD460, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
{
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void* vfunc_113();
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
};

void* d3dContext::vfunc_113()
{
    return &m_Field4C;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_22 (0x006E4260, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// pure3d::d3dContext::vfunc_22 (PC 0x006E4260, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void* vfunc_22();
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

void* d3dContext::vfunc_22()
{
    return &m_Field0C;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dContext::vfunc_13 (0x00703DB0, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_13 (0x0029D5D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dContext::vfunc_13 (0x00703DB0, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dContext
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
    virtual void vfunc_13(int a1, int a2, int a3, int a4);
};

void d3dContext::vfunc_13(int a1, int a2, int a3, int a4)
{
}

}

