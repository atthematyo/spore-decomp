// src/game/SPGonzago/SPPlanetaryArtifactView.cpp -- migrated from slice(s) s00e8ffa0, s00e90e00 by tools/migrate/rewrite.py
// Object file: SPGonzago/SPPlanetaryArtifactView.obj.  Function bodies keep the slice's code; types, members and virtual calls use the
// canonical headers under src/game/include.  Each function keeps its '// @ 0xVA' marker.

#include "EA/Allocator/GlobalOperators.h"
#include "game/types.h"

// unnamed retail callees and globals (address in the comment)
extern "C" float DAT_01485720;             // 0x01485720  (1.0f)
extern float g_thr;             // 0x01485378
float g_defR = 0.0f;            // 0x016c5a60
float g_defG = 0.0f;            // 0x016c5a64
float g_defB = 0.0f;            // 0x016c5a68
#include <math.h>
#include "sse_helpers.h"
#include "cSPTransform.h"
#include "SP/cCommodityNode.h"
#include "SP/cGameNounManager.h"
#include "SP/cPlanetModel.h"
#include "SP/cSpatialObject.h"
#include <float.h>
#include <new>
#include "rw/math/fpu/VectorTemplates.h"
#include "SP/cGameTimeManager.h"
typedef rw::math::fpu::Vector3Template<float, 0> Vector3;
namespace SP { class cIModelWorld; }
namespace SP { SP::cIModelWorld* GonzagoModelWorld(); }  // 0x00b3d520
namespace SP { class cEmpire; }
namespace SP { SP::cEmpire* GetPlayerEmpire(); }  // 0x01021300
namespace EA { namespace ResourceMan { class Key; } }
namespace Simulator {
struct cSpatialObjectView {  // defined in SPGonzago/SPSpatialObjectView.cpp
    void SetAnimationsRunning(int, EA::ResourceMan::Key*);  // 0x00e93160
}; }
struct cSPVector3;
namespace SP {
struct cViewer {  // defined in SPEngine/SPGraphicsViewer.cpp
    void GetCameraLocationInfo(cSPVector3*, cSPVector3*, cSPVector3*, cSPVector3*) const;  // 0x007c3d30
}; }
namespace SP { class cGameTimeManager; }
namespace SP { ::SP::cGameTimeManager* GameTimeManager(); }  // 0x00b3d380
namespace SP { class cPlanetModel; }
namespace SP { ::SP::cPlanetModel* PlanetModel(); }  // 0x00b3d350
namespace SP { class cIApp; }
namespace SP { ::SP::cIApp* App(); }  // 0x0067dd10
namespace EA { namespace Hash { unsigned int FNV1_String8(char const*, unsigned int, int); } }  // 0x00932e80

// ---- items of slice s00e90e00 begin (TODO(rewrite): local stubs, replace by canonical classes)
extern float g_k13f6a30;        // 0x013f6a30
float g_k13f9428 = 0.001f;        // 0x013f9428
float g_k13f26dc = 0.33333334f;        // 0x013f26dc
static inline uint32_t id(const char* s) { return EA::Hash::FNV1_String8(s, 0x811c9dc5, 1); }
struct PlanetModelOps {
    void* DirectionToSurfacePosition(const void* pDir, const void* pPos);  // 0x00b815a0 (ecx=planet model, ret 8)
};
struct GameTimeOps {
};
extern "C" void* __cdecl AppModeSpace() throw(...);                                       // 0x00fd9c60
struct EmpireOps {
    Vector3 GetColor();  // 0x00c32cd0 (ecx=empire, V3 returned through a hidden pointer)
};
struct ViewerOps {
};
#define VF(o, off)  (*(void**)(*(char**)(o) + (off)))
struct cModel {
    void*    mpObj;        // +0x00
    union {
        uint32_t mFlags;       // +0x04 (dword view)
        uint8_t  mFlagBytes[4];// +0x04 (byte view)
        struct { uint32_t mPadBit : 15; uint32_t mwFlagF : 1; };  // bit 15
        struct { uint32_t mPadBit2 : 14; uint32_t mwFieldE : 1; }; // bit 14
        struct { unsigned char mbFlag0 : 1; };                    // bit 0 (byte unit)
    };
    uint16_t mField08;     // +0x08
    uint16_t mField0a;     // +0x0a
    uint8_t  pad_0c[0x0c];
    float    mField18;     // +0x18
    uint8_t  pad_1c[0x24];
    uint32_t mRefCount;    // +0x40
    uint8_t  pad_44[0x08];
    Vector3       mColor;       // +0x4c
    float    mField58;     // +0x58
    uint8_t  pad_5c[0x30];
    float    mField8c;     // +0x8c
    uint8_t  pad_90[0x63c - 0x90];
    uint32_t mField63c;    // +0x63c
    uint32_t mField640;    // +0x640
    float    mField644;    // +0x644
    float    mField648;    // +0x648
    uint8_t  pad_64c[0x0c];
    uint32_t mField658;    // +0x658
    uint8_t  mbField65c;   // +0x65c
    uint8_t  mbField65d;   // +0x65d
    uint8_t  pad_65e[0x02];
    float    mField660;    // +0x660
};
struct cSpatialObject;
class cViewA {
public:
    virtual void v00();

    cViewA();                                   // 0x00e915d0
    ~cViewA();                                  // 0x00e915f0

    bool  GetFlag0();                           // 0x00e91400
    void  Update_916a0(int a, int b);           // 0x00e916a0
    void  SetModelFlag(bool b);                 // 0x00e91ba0
    void  SetFlag0(bool b);                     // 0x00e91bd0
    bool  GetFlagF();                           // 0x00e91bf0

    uint32_t mField04;                          // +0x04
    uint32_t mField08;                          // +0x08
    cSpatialObject* mpObject;                   // +0x0c
    void*    mpField10;                         // +0x10
    cModel*  mModel;                            // +0x14
    uint32_t mField18;                          // +0x18
};
class cSpatialObjectView {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void* v28(void*, void*);            // +0x28
    virtual cModel* GetModel();                 // +0x2c
    virtual void* GetTransform();               // +0x30

    __declspec(noinline) void BaseInit();       // mirrors ctor 0x00e92af0

    void  HandleSimulationUpdate(int a, int b); // 0x00e92ca0

    void  Update_90e00(int a, int b);           // 0x00e90e00
    cSpatialObjectView* MakeView_91060(void* gamedata);  // 0x00e91060
    cSpatialObjectView* MakeView_911f0(void* gamedata);  // 0x00e911f0
    cViewA* MakeView_91990(void* gamedata);              // 0x00e91990

    cSpatialObject* mpObject;                   // +0x0c
    void*    mpObjectCombatant;                 // +0x10
    uint8_t  mField14;                          // +0x14
    char     pad_15[3];
    Vector3       mColor;                            // +0x18
};
class cSubView1 : public cSpatialObjectView { };
class cSubView2 : public cSpatialObjectView { };
class cDamageView : public cSpatialObjectView {
public:
    void HandleSimulationUpdate_91190(int a, int b);
};
inline void cSpatialObjectView::BaseInit()
{
    uint32_t z = 0;
    *(uint32_t*)((char*)this + 8) = z;
    *(uint32_t*)((char*)this + 4) = z;
    *(void**)this = (void*)0x1486c00;
    mpObject = 0;
    mpObjectCombatant = 0;
    mField14 = 0;
    mColor.x = g_defR;
    mColor.y = g_defG;
    mColor.z = g_defB;
    *(uint32_t*)((char*)this + 0x24) = z;
    *(uint32_t*)((char*)this + 0x28) = z;
    *(uint32_t*)((char*)this + 0x2c) = z;
    *(uint8_t*)((char*)this + 0x30) = 0;
    *(uint8_t*)((char*)this + 0x31) = 0;
    *(uint8_t*)((char*)this + 0x32) = 0;
}
// ---- items of slice s00e90e00 end

// ---- items of slice s00e8ffa0 begin (TODO(rewrite): local stubs, replace by canonical classes)
extern "C" char g_14869f0[];
typedef unsigned char      u8;
typedef unsigned int       u32;
namespace SP {
class cSpatialObjectView_s00e8_ffa0 {
public:
    void** mVTable;                    // +0x00
    void*  mpPrev;                     // +0x04
    void*  mpNext;                     // +0x08
    void*  mpObject;                   // +0x0c
    void*  mpObjectCombatant;          // +0x10
    u8     mField14;                   // +0x14
    u8     mPad15[3];
    Vector3   mColor;                     // +0x18
    u32    mKeyType;                   // +0x24
    u32    mKeyGroup;                  // +0x28
    u32    mKeyInstance;               // +0x2c
    u8     mField30;                   // +0x30
    u8     mField31;                   // +0x31
    u8     mField32;                   // +0x32
    u8     mPad33;                     // +0x33

    cSpatialObjectView_s00e8_ffa0();              // 0x00e92af0
    void BaseCtor();                   // 0x00e92af0
    void HandleSimulationUpdate(int a, int b);   // 0x00e92ca0
};
}
namespace SP {
class cPlanetaryArtifact : public cSpatialObjectView_s00e8_ffa0 {
public:
    cPlanetaryArtifact();
};
}
using SP::cSpatialObjectView_s00e8_ffa0;
using SP::cPlanetaryArtifact;
// ---- items of slice s00e8ffa0 end

// callees this slice defines outside this object (rewrite.py held_callee_protos)
Vector3* __cdecl GetPropertyV3a(Vector3* out, uint32_t group, int a, uint32_t prop, Vector3 def);  // 0x00e91410 (stays in the slice: not this object's)

// @ 0x00e90d80
SP::cPlanetaryArtifact::cPlanetaryArtifact()
: cSpatialObjectView_s00e8_ffa0()
{
    Vector3 c = { 1.0f, 1.0f, 1.0f };
    mVTable = (void**)g_14869f0;
    mColor = c;
}


struct SpaceModeSettings { uint8_t mPad00[0x138]; float mFarDistance; float mFarScale; };   // +0x138, +0x13c
static __forceinline Vector3 Between(const Vector3& a, const Vector3& b) { Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
static __forceinline float Length(const Vector3& v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
#define VCALL0(R, o, off) ((R (__thiscall*)(void*))VF(o, off))((void*)(o))
static __forceinline float Approach(float from, float to, float t)
{
    float result = from;
    if (result != to) {
        t = SseClamp(t, 0.0f, 1.0f);
        if (t != 1.0f)
            to = (to - from) * t + from;
        result = to;
    }
    return result;
}
// @ 0x00e90e00
void cSpatialObjectView::Update_90e00(int a, int b)
{
    cModel* const model = GetModel();
    const float oldScale = model ? model->mField18 : 1.0f;
    HandleSimulationUpdate(a, b);

    void* const object = *(void**)((char*)this + 0xc);
    cModel* const artifact = object ? (cModel*)((void*(__thiscall*)(void*, uint32_t))VF(object, 0xb8))(object, 0x2dd8c33) : 0;
    if (model == 0)
        return;

    float scale = 1.0f;
    if (artifact->mField648 > g_thr)
        scale = artifact->mField648;

    if (artifact->mbField65d) {
        const float farDistance = ((SpaceModeSettings*)AppModeSpace())->mFarDistance;
        float farScale = ((SpaceModeSettings*)AppModeSpace())->mFarScale;
        if (artifact->mField644 > g_thr)
            farScale = artifact->mField644;

        Vector3 camera;
        void* const app = SP::App();
        void* const layer = VCALL0(void*, app, 0x50);
        SP::cViewer* const viewer = VCALL0(SP::cViewer*, layer, 0x1c);
        if (viewer)
            viewer->GetCameraLocationInfo((cSPVector3*)&camera, 0, 0, 0);
        Vector3 ground;
        const Vector3& surface = *(const Vector3*)((PlanetModelOps*)SP::PlanetModel())->DirectionToSurfacePosition(&ground, &camera);
        float square = (camera.y - surface.y) * (camera.y - surface.y);
        square += (camera.z - surface.z) * (camera.z - surface.z);
        square += (camera.x - surface.x) * (camera.x - surface.x);
        if (sqrtf(square) > farDistance)
            scale = farScale * scale;
    }

    if (artifact->mField660 >= 0.0f)
        scale = artifact->mField660 * scale;
    ((cSPTransform*)&model->mField08)->SetScale(Approach(oldScale, scale, (uint32_t)a * 0.008f));

    if (artifact->mField640 != 0) {
        const uint32_t now = (uint32_t)(((SP::cGameTimeManager*)SP::GameTimeManager())->GetTimeAtStartOfFrame() / 1000);
        if (artifact->mField640 < now && now - artifact->mField640 >= 0x129)
            model->mField58 -= (uint32_t)b * g_k13f26dc * g_k13f9428;
    }
}

// @ 0x00e91060
cSpatialObjectView* cSpatialObjectView::MakeView_91060(void* gamedata)
{
    cSubView1* v = (cSubView1*)operator new[](0x34, "Simulator/cView1", 0, 0, 0, 0);
    if (v != 0) {
        v->BaseInit();
        Vector3 c;
        c.x = DAT_01485720;
        c.y = DAT_01485720;
        c.z = DAT_01485720;
        v->mColor = c;
        *(void**)v = (void*)0x14869bc;
    } else {
        v = 0;
    }

    if (gamedata == 0)
        return 0;
    void* o = ((void*(__thiscall*)(void*, uint32_t))VF(gamedata, 0xc))(gamedata, 0x4e3faaf);
    if (o == 0)
        return 0;

    void* sub = (char*)o + 0x34;
    void* pos = ((void*(__thiscall*)(void*))VF(sub, 0x98))(sub);
    Vector3 p;
    p.x = ((float*)pos)[0];
    p.y = ((float*)pos)[1];
    p.z = ((float*)pos)[2];
    v->mColor = p;

    void* world = ((void*(__stdcall*)(void*, const void*))(void* (__cdecl*)())&SP::GonzagoModelWorld)
                      ((char*)this + 0x18, &p);
    ((void(__thiscall*)(void*, void*, void*))VF(v, 0x28))(v, gamedata, world);

    cModel* m = (cModel*)((void*(__thiscall*)(void*))VF(v, 0x2c))(v);
    if (m != 0) {
        m->mField0a++;
        m->mField18 = DAT_01485720;
        m->mFlags |= 4;
        Vector3 col = ((EmpireOps*)SP::GetPlayerEmpire())->GetColor();
        m->mColor.x = col.x;
        m->mColor.y = col.y;
        m->mColor.z = col.z;
    }
    return v;
}

// @ 0x00e91190
void cDamageView::HandleSimulationUpdate_91190(int a, int b)
{
    HandleSimulationUpdate(a, b);

    cModel* m = GetModel();
    if (m == 0)
        return;
    uint32_t fl = m->mFlags;
    bool on = ((fl >> 0xe) & 1) != 0;
    if (!on)
        return;
    float dmgDist = m->mField8c;
    if (dmgDist > g_thr)
        ((Simulator::cSpatialObjectView*)this)->SetAnimationsRunning(0, 0);
    else
        ((Simulator::cSpatialObjectView*)this)->SetAnimationsRunning(1, 0);
}

// @ 0x00e911f0
cSpatialObjectView* cSpatialObjectView::MakeView_911f0(void* gamedata)
{
    cSubView2* v = (cSubView2*)operator new[](0x34, "Simulator/cView2", 0, 0, 0, 0);
    if (v != 0) {
        v->BaseInit();
        Vector3 c;
        c.x = DAT_01485720;
        c.y = DAT_01485720;
        c.z = DAT_01485720;
        v->mColor = c;
        *(void**)v = (void*)0x14869f0;
    } else {
        v = 0;
    }

    if (gamedata == 0)
        return 0;
    void* o = ((void*(__thiscall*)(void*, uint32_t))VF(gamedata, 0xc))(gamedata, 0x2dd8c33);
    if (o == 0)
        return 0;

    void* sub = (char*)o + 0x34;
    void* pos = ((void*(__thiscall*)(void*))VF(sub, 0x98))(sub);
    Vector3 p;
    p.x = ((float*)pos)[0];
    p.y = ((float*)pos)[1];
    p.z = ((float*)pos)[2];
    v->mColor = p;

    void* world = ((void*(__stdcall*)(void*, const void*))(void* (__cdecl*)())&SP::GonzagoModelWorld)
                      ((char*)this + 0x18, &p);
    ((void(__thiscall*)(void*, void*, void*))VF(v, 0x28))(v, gamedata, world);

    cModel* m = (cModel*)((void*(__thiscall*)(void*))VF(v, 0x2c))(v);
    if (m != 0) {
        m->mField0a++;
        m->mField18 = DAT_01485720;
        m->mFlags |= 2;
    }
    if (m != 0) {
        Vector3 c;
        c.x = g_defR;
        c.y = g_defG;
        c.z = g_defB;
        GetPropertyV3a(&c, id((const char*)0x1486acc), 0,
                       id((const char*)0x146868c), c);
        m->mColor = c;
    }
    return v;
}

// globals this file uses, with the values the game starts with
float g_thr = 0.0f;  // 0x01485378
