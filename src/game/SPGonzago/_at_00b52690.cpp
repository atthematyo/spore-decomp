// 0x00b52690: placing a spatial object and its Havok body on the planet's surface.  In a file of its own, with the callees
// under the names their definitions have; SPGonzago/_at_00b50000.cpp has its neighbours and its caller.
#include "game/types.h"
#include <math.h>
#include <stddef.h>
#include "hkReferencedObject.h"
#include "SP/GonzagoSystems.h"
#include "SP/cPlanetModel.h"
#define STANDIN_ONLY
#define STANDIN_PLANET_ORIENT
#define STANDIN_HKENTITY_01088960
#include "SPGonzago/StandInCallees.h"

typedef float hkReal;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define VFN(p, off) ((*(void***)(p))[(off) / 4])
#define PVCAT2(a, b) a##b
#define PVCAT(a, b) PVCAT2(a, b)
#define PV virtual void PVCAT(pv_, __COUNTER__)();
#define PV2 PV PV
#define PV4 PV2 PV2
#define PV8 PV4 PV4

struct Point3 { float x, y, z; };
struct Quat4 { float x, y, z, w; };
struct BoundingBox { Point3 lower, upper; };

// ---- callees ----
class cSpatialObject;
class hkRigidBody_s00b5_2690;
struct HkRef;
struct hkVector4_s00ae_f610;
class hkPhantom_s0108_2350;
class hkShape_c140;
class hkTransform_c140;
void __cdecl FUN_00b523e0(void*, void*);                                                             // 0x00b523e0
bool __cdecl FUN_00b52230(void*, void*);                                                             // 0x00b52230
class hkMemory { public: static hkMemory* s_instance; };                                             // 0x016e4178
class hkRigidBody_s00ae_f610 { public: void setPosition(const hkVector4_s00ae_f610& p); };           // 0x01087820
class hkWorld_s00ae_f610 {
public:
    hkPhantom_s0108_2350* addPhantom(hkPhantom_s0108_2350* phantom);                                 // 0x01083320
    void removePhantom(HkRef* phantom);                                                              // 0x01083400
};
extern hkWorld_s00ae_f610* sWorld;                                                                   // 0x0167ecd0

// ---- Havok's types, as far as this function sees them ----
struct __declspec(align(16)) HavokVector {
    float x, y, z, w;
    HavokVector() {}
    HavokVector(const HavokVector& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    HavokVector(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    void operator=(const HavokVector& v) { x = v.x; y = v.y; z = v.z; w = v.w; }
};
class hkQuaternionOps { public: float x, y, z, w; };
struct __declspec(align(16)) hkRotation_s01209f50 {
    HavokVector m_col0, m_col1, m_col2;
    hkRotation_s01209f50() {}
    void set(const hkQuaternionOps& q);                                         // 0x010824a0
};
struct __declspec(align(16)) BodyTransform {
    hkRotation_s01209f50 m_rotation;
    HavokVector m_translation;
    BodyTransform() {}
};
class ShapeBounds { public: HavokVector m_min, m_max; };
class ChunkAllocator {
public:
    PV4
    virtual void* allocateChunk(int nbytes, int cl);                         // 0x10
    virtual void freeChunk(void* p, int align, int nbytes);                  // 0x14
    static ChunkAllocator& getInstance() { return *(ChunkAllocator*)hkMemory::s_instance; }   // 0x016e4178
};
class CountedObject {
public:
    virtual ~CountedObject();                                           // 0x00
    u16 m_memSizeAndFlags;                                                   // 0x04
    short m_referenceCount;                                                    // 0x06
    void removeReference()
    {
        if (m_memSizeAndFlags != 0 && --m_referenceCount == 0)
            ((void (__thiscall*)(CountedObject*, int))VFN(this, 0))(this, 1);
    }
};
class ShapeView : public CountedObject {
public:
    PV2
    virtual void getAabb(const BodyTransform& localToWorld, hkReal tolerance, ShapeBounds& out) const;   // 0x0c
};
class WorldMember : public CountedObject {
public:
    void* m_world;                                                           // 0x08
    void* m_userData;                                                        // 0x0c
};
class BodyMotion {
public:
    PV8 PV8 PV4 PV2                                                          // slots 0..21
    virtual void setAngularVelocity(const HavokVector& v);                     // 0x58
    virtual void setLinearVelocity(const HavokVector& v);                      // 0x5c
    u8 pad[0x80 - 4];                                                        // motion state: transform at +0x10 (position +0x40)
    hkQuaternionOps m_rotation;                                                 // 0x80
};
extern "C" const HavokVector hkVector4_zero;                                       // 0x016e42d0
extern "C" const HavokVector g_hkQuadRealMinusHalf;                                                // 0x0149d620 (-0.5 x4)
class BodyView : public WorldMember {
public:
    u8 pad10[0x1c - 0x10];
    ShapeView* m_shape;                                                        // 0x1c (collidable's shape)
    u8 pad20[0x58 - 0x20];
    BodyMotion* m_motion;                                                      // 0x58
    __forceinline void setPosition(const HavokVector& p) { ((hkRigidBody_s00ae_f610*)this)->setPosition(*(const hkVector4_s00ae_f610*)&p); }   // 0x01087820
    void activate();                                                         // 0x01088ae0
    __forceinline void setLinearVelocity(const HavokVector& v)
    {
        ((hkEntity_s0108_8960*)this)->activate();
        m_motion->setLinearVelocity(v);
    }
    __forceinline void setAngularVelocity(const HavokVector& v)
    {
        ((hkEntity_s0108_8960*)this)->activate();
        m_motion->setAngularVelocity(v);
    }
};
struct CastInput {
    HavokVector m_to;
    hkReal m_maxExtraPenetration;
    hkReal m_startPointTolerance;
    CastInput() {}
};
struct CastHit {
    HavokVector m_position;
    HavokVector m_separatingNormal;   // w = distance
    const void* m_rootCollidableA;
    unsigned m_shapeKeyA;
    const void* m_rootCollidableB;
    unsigned m_shapeKeyB;
};
class CastCollector {
public:
    hkReal m_earlyOutDistance;
    virtual ~CastCollector() {}
    virtual void addCdPoint(const void* event) = 0;
    virtual void reset() = 0;
};
class ClosestHitCollector : public CastCollector {   // vtable 0x013ef52c
public:
    CastHit m_hitPoint;                                    // +0x10
    __forceinline ClosestHitCollector()
    {
        m_hitPoint.m_rootCollidableA = 0;
        m_hitPoint.m_separatingNormal.w = 3.40282e+038f;
        m_earlyOutDistance = 3.40282e+038f;
    }
    virtual ~ClosestHitCollector() {}
    virtual void addCdPoint(const void* event);
    virtual void reset();
    bool hasHit() const { return m_hitPoint.m_rootCollidableA != 0; }
};
class CastPhantomBase : public WorldMember {};
class hkSimpleShapePhantom_c140 : public CastPhantomBase {
public:
    void* operator new(size_t nbytes)
    {
        CountedObject* b = (CountedObject*)ChunkAllocator::getInstance().allocateChunk((int)nbytes, 0x2e);
        b->m_memSizeAndFlags = (u16)nbytes;
        return b;
    }
    void operator delete(void*) {}
    hkSimpleShapePhantom_c140(const hkShape_c140* shape, const hkTransform_c140& transform, unsigned int collisionFilterInfo);   // 0x0108c750
    PV8 PV2 PV                                                               // slots 1..11 (own)
    virtual void setPositionAndLinearCast(const HavokVector& position, const CastInput& input,
                                          CastCollector& castCollector,
                                          CastCollector* startCollector);   // 0x30
    PV                                                                       // slot 13 (0x34)
    virtual void collect(void* out);                                         // slot 14 (0x38)
    u8 pad[0x130 - 0x10];
};

class SpatialObjectView {
public:
    PV8 PV2 PV
    virtual const Point3& GetPosition();                                    // 0x2c
    virtual const Quat4& GetOrientation();                              // 0x30
    virtual float GetScale();                                                // 0x34
    virtual void SetPosition(const Point3& v);                              // 0x38
    virtual void SetOrientation(const Quat4& q);                        // 0x3c
    PV8 PV2
    virtual const BoundingBox& GetLocalExtents();                            // 0x68
    virtual int slot6C(int);                                                 // 0x6c
    virtual float GetBoundingRadius();                                       // 0x70
};

// The surface orientations come back by value; their definitions (SPGonzago/SPPlanetModel.cpp) spell out the result slot.
// The casts stand at the calls: through an inline wrapper the arguments are evaluated in another order.
struct SurfaceQuat : Quat4 {};
struct PlanetModelView {
    typedef SurfaceQuat (PlanetModelView::*AtFn)(const Point3& position);
    typedef SurfaceQuat (PlanetModelView::*TurnedFn)(const Point3& position, const Quat4& orientation);
    typedef SurfaceQuat (PlanetModelView::*TiltedFn)(const Point3& position, const Quat4& orientation, float radius);
};

// Havok's quaternion and vector steps, as its headers inline them.
struct __declspec(align(16)) hkQuaternion {
    float x, y, z, w;
    hkQuaternion() {}
};
struct hkQuadReal { float v[4]; };

static __forceinline hkQuaternion ToHavok(const Quat4& q)
{
    hkQuaternion r;
    r.w = q.w;
    r.x = q.x;
    r.y = q.y;
    r.z = q.z;
    return r;
}

static __forceinline void SetCross(hkQuaternion& out, const hkQuaternion& a, const hkQuaternion& b)
{
    const float nx = a.y * b.z - a.z * b.y;
    const float ny = a.z * b.x - a.x * b.z;
    const float nz = a.x * b.y - a.y * b.x;
    out.x = nx;
    out.y = ny;
    out.z = nz;
    out.w = 0.0f;
}

static __forceinline void AddMul4(hkQuaternion& out, float s, const hkQuaternion& a)
{
    out.x = s * a.x + out.x;
    out.y = s * a.y + out.y;
    out.z = s * a.z + out.z;
    out.w = s * a.w + out.w;
}

static __forceinline void SubMul4(hkQuaternion& out, float s, const hkQuaternion& a)
{
    out.x = out.x - s * a.x;
    out.y = out.y - s * a.y;
    out.z = out.z - s * a.z;
    out.w = out.w - s * a.w;
}

// out = inverse(q0) * q1
static __forceinline void SetInverseMul(hkQuaternion& out, const hkQuaternion& q0, const hkQuaternion& q1)
{
    SetCross(out, q1, q0);
    AddMul4(out, q0.w, q1);
    SubMul4(out, q1.w, q0);
    const float& w1 = q1.w;
    const float s = w1;
    const float partial = s * q0.w + q0.y * q1.y;
    out.w = (partial + q0.x * q1.x) + q0.z * q1.z;
}

// out = v rotated by q
static __forceinline void SetRotatedDir(HavokVector& out, const hkQuaternion& q, const HavokVector& v)
{
    const hkQuadReal half = *(const hkQuadReal*)&g_hkQuadRealMinusHalf;
    const float partial = q.z * v.z + q.y * v.y;
    const float dot = partial + q.x * v.x;
    out.x = ((dot * q.x + (q.w * q.w + half.v[2]) * v.x) + (q.y * v.z - q.z * v.y) * q.w) * 2.0f;
    out.y = ((dot * q.y + (q.w * q.w + half.v[2]) * v.y) + (q.z * v.x - q.x * v.z) * q.w) * 2.0f;
    out.z = ((dot * q.z + (q.w * q.w + half.v[2]) * v.z) + (q.x * v.y - q.y * v.x) * q.w) * 2.0f;
}

static __forceinline void SetMul4(HavokVector& out, float s, const HavokVector& a)
{
    out.x = a.x * s;
    out.y = a.y * s;
    out.z = a.z * s;
    out.w = a.w * s;
}

static __forceinline void SetInterpolate4(HavokVector& out, const HavokVector& a, const HavokVector& b, float t)
{
    const float s = 1.0f - t;
    out.x = t * b.x + s * a.x;
    out.y = t * b.y + s * a.y;
    out.z = t * b.z + s * a.z;
    out.w = t * b.w + s * a.w;
}

static __forceinline void SetIdentity(hkRotation_s01209f50& r)
{
    r.m_col0.y = 0.0f; r.m_col0.z = 0.0f; r.m_col0.w = 0.0f;
    r.m_col1.x = 0.0f; r.m_col1.z = 0.0f; r.m_col1.w = 0.0f;
    r.m_col2.x = 0.0f; r.m_col2.y = 0.0f; r.m_col2.w = 0.0f;
    r.m_col0.x = 1.0f; r.m_col1.y = 1.0f; r.m_col2.z = 1.0f;
}

static __forceinline void SetZero4(HavokVector& v) { v.x = v.y = v.z = v.w = 0.0f; }

static __forceinline float Element(const HavokVector& v, int i) { return (&v.x)[i]; }

static __forceinline Point3 Sum(const Point3& a, const Point3& b)
{
    Point3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline Point3 Scaled(const Point3& a, float s)
{
    Point3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static __forceinline HavokVector ToHavok(const Point3& v) { return HavokVector(v.x, v.y, v.z, 0.0f); }

static __forceinline const Point3& PositionOf(const BodyView* body) { return *(const Point3*)((const char*)body->m_motion + 0x40); }
static __forceinline const hkQuaternion& RotationOf(const BodyView* body) { return *(const hkQuaternion*)&body->m_motion->m_rotation; }

// Orients the object on the planet's surface, then drops its body straight down (or from its own distance to the
// centre) onto whatever a cast of the shape hits.
// @ 0x00b52690
void PlaceObjectOnSurface(cSpatialObject* object, hkRigidBody_s00b5_2690* rigidBody, bool useCenterDistance, int orientMode, int optA, int optB, int optC)
{
    SpatialObjectView* obj = (SpatialObjectView*)object;
    BodyView* body = (BodyView*)rigidBody;
    PlanetModelView* planet = (PlanetModelView*)SP::PlanetModel();
    Quat4 q;
    switch (orientMode) {
    case 3:
        q = (planet->*(PlanetModelView::TiltedFn)&cPlanetModel_s00b7_ea80::BuildSurfaceNormalOrientation)(obj->GetPosition(), obj->GetOrientation(), obj->GetBoundingRadius());
        obj->SetOrientation(q);
        break;
    case 2:
        q = (planet->*(PlanetModelView::TiltedFn)&cPlanetModel_s00b7_ea80::BuildPitchedSurfaceOrientation)(obj->GetPosition(), obj->GetOrientation(), obj->GetBoundingRadius());
        obj->SetOrientation(q);
        break;
    case 1:
        q = (planet->*(PlanetModelView::TurnedFn)&cPlanetModel_s00b7_ea80::BuildSurfaceOrientation_2)(obj->GetPosition(), obj->GetOrientation());
        obj->SetOrientation(q);
        break;
    }
    FUN_00b523e0(obj, body);

    // rotation of the body relative to the surface orientation at its position
    const hkQuaternion surface = ToHavok((planet->*(PlanetModelView::AtFn)&cPlanetModel_s00b7_ea80::BuildSurfaceOrientation)(PositionOf(body)));
    hkQuaternion relative;
    const hkQuaternion& rotation = RotationOf(body);
    SetInverseMul(relative, surface, rotation);

    BodyTransform transform;
    SetIdentity(transform.m_rotation);
    SetZero4(transform.m_translation);
    transform.m_rotation.set(*(const hkQuaternionOps*)&relative);

    ShapeBounds aabb;
    body->m_shape->getAabb(transform, 0.0f, aabb);

    // lowest point of the shape: AABB minimum plus the rotated center of the local extents
    const BoundingBox& extents = obj->GetLocalExtents();
    const HavokVector center = ToHavok(Scaled(Sum(extents.upper, extents.lower), 0.5f));
    HavokVector rotated;
    SetRotatedDir(rotated, relative, center);
    const float heightOffset = Element(aabb.m_min, 2) + Element(rotated, 2);

    Point3 up;
    ((cPlanetModel_s00b82470*)planet)->ProjectToSurface((Vec3_s00b82470*)&up, (const Vec3_s00b82470*)((char*)body->m_motion + 0x40), optA, optB, optC, 0);
    float dist = sqrtf(up.x * up.x + (up.z * up.z + up.y * up.y));
    obj->GetBoundingRadius();
    const float inverse = 1.0f / dist;
    HavokVector normal(up.x * inverse, up.y * inverse, up.z * inverse, 0.0f * inverse);
    HavokVector from;
    HavokVector to;
    if (useCenterDistance) {
        const Point3& position = PositionOf(body);
        dist = sqrtf(position.x * position.x + position.y * position.y + position.z * position.z);
        SetMul4(from, dist - heightOffset, normal);
        SetMul4(to, dist - 0.05f, normal);
    } else {
        SetMul4(from, dist - heightOffset, normal);
        SetMul4(to, dist - 0.05f, normal);
    }

    ShapeView* const shape = body->m_shape;
    hkSimpleShapePhantom_c140* phantom =
        new hkSimpleShapePhantom_c140((const hkShape_c140*)shape, *(const hkTransform_c140*)((char*)body->m_motion + 0x10), 0xc);
    sWorld->addPhantom((hkPhantom_s0108_2350*)phantom);
    ((hkReferencedObject*)phantom)->removeReference();

    CastInput input;
    input.m_to = to;
    input.m_maxExtraPenetration = 0.05f;
    input.m_startPointTolerance = 0.05f;
    ClosestHitCollector collector;
    phantom->setPositionAndLinearCast(from, input, collector, 0);
    if (collector.hasHit()) {
        HavokVector hit;
        SetInterpolate4(hit, from, to, collector.m_hitPoint.m_separatingNormal.w);
        body->setPosition(hit);
        FUN_00b52230(obj, body);
        body->setLinearVelocity(hkVector4_zero);
        body->setAngularVelocity(hkVector4_zero);
    }
    ((hkWorld_s00ae_f610*)phantom->m_world)->removePhantom((HkRef*)phantom);
}
