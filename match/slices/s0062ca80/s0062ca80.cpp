// SP::cSPPlayMode / cSPPlayMode_Creature helpers. Region 0x62ca80-0x62da05.
// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast (no /EHsc).
#include "types.h"
#include <math.h>

typedef void (__thiscall *TF0)(void*);
typedef void (__thiscall *TF1)(void*, int);

extern void* gThemeMusicVt; // 0x14774b0
extern void* gVt13fe1bc;    // 0x13fe1bc
extern void* gVt13ec458;    // 0x13ec458

struct Vec12 { void* a; void* b; void* c; };

// @ 0x0062ca80
struct BlockPath { void BlockCircle(float x, float y, float z, int one); };
void __fastcall FUN_0062ca80(void* self) {
  char* s = (char*)self;
  char* mgr = *(char**)(s + 0x14);
  int n = (*(int*)(mgr + 0x80) - *(int*)(mgr + 0x7c)) >> 2;
  if (n == 1) return;
  for (int i = 0; i < n; ++i) {
    char* c = *(char**)(*(int*)(mgr + 0x7c) + i * 4);
    if (c == s) continue;
    char* e = *(char**)(*(char**)(c + 8) + 0x180);
    float x = *(float*)(c + 0x20) + *(float*)(s + 0x20);
    ((BlockPath*)*(void**)(s + 0x18))->BlockCircle(*(float*)(e + 0xc), *(float*)(e + 0x10), x, 1);
  }
}

// @ 0x0062cb90
void __fastcall FUN_0062cb90(void* self) {
  char* s = (char*)self;
  int n = (*(int*)(s + 0x40) - *(int*)(s + 0x3c)) >> 2;
  if (n > 0) {
    do {
      *(int*)(s + 0x40) -= 4;
      int o = **(int**)(s + 0x40);
      if (o != 0) {
        char* vt = *(char**)o;
        ((TF0)(*(void**)(vt + 8)))((void*)o);
      }
      --n;
    } while (n != 0);
  }
}

// @ 0x0062cd30
void* __fastcall FUN_0062cd30(void* self) {
  char* s = (char*)self;
  *(int*)(s + 4) = 0;
  *(void**)s = (void*)&gVt13fe1bc;
  *(int*)(s + 0x18) = 0;
  *(int*)(s + 0x38) = 0;
  Vec12* vec = (Vec12*)(s + 0x3c);
  vec->a = 0; vec->b = 0; vec->c = 0;
  *(int*)(s + 8) = 0;
  *(int*)(s + 0xc) = 0;
  *(int*)(s + 0x10) = 0;
  *(int*)(s + 0x1c) = -1;
  *(float*)(s + 0x20) = 0.0f;
  *(unsigned char*)(s + 0x24) = 0;
  *(float*)(s + 0x28) = 0.0f;
  *(float*)(s + 0x34) = 0.0f;
  return self;
}

// @ 0x0062cdb0
extern void __fastcall VecDtorFn(void*);
extern "C" void __cdecl EASTL_free(void*);
void* __fastcall FUN_0062cdb0(void* self, char flag) {
  char* s = (char*)self;
  *(void**)s = (void*)&gVt13fe1bc;
  VecDtorFn(s + 0x3c);
  {
    void* p = *(void**)(s + 0x38);
    if (p != 0) { ((TF0)(*(void**)(*(char**)p + 8)))(p); }
  }
  {
    void* p = *(void**)(s + 0x18);
    if (p != 0) { ((TF0)(*(void**)(*(char**)p + 8)))(p); }
  }
  *(void**)s = (void*)&gVt13ec458;
  if (flag & 1) {
    EASTL_free(s);
  }
  return self;
}

// ---- 0x0062d0f0 (cSPPlayMode_Creature: walk / dodge-around-other-creature controller) ----

void* operator new(size_t size, const char* pName, int flags, unsigned debugFlags, const char* pFile, int line);

struct AxisVec {
  float x, y, z;
  AxisVec(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
  AxisVec(const AxisVec& o) : x(o.x), y(o.y), z(o.z) {}
};
struct Vec3 {
  float x, y, z;
  Vec3() {}
  Vec3(const AxisVec& v) : x(v.x), y(v.y), z(v.z) {}
  Vec3& operator=(const AxisVec& v) { x = v.x; y = v.y; z = v.z; return *this; }
  Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
  void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
  Vec3& operator+=(const Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
  Vec3& operator-=(const Vec3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
};
inline AxisVec operator-(const Vec3& a, const Vec3& b) { return AxisVec(a.x - b.x, a.y - b.y, a.z - b.z); }
inline AxisVec operator+(const Vec3& a, const Vec3& b) { return AxisVec(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator*(const Vec3& a, float s) { return Vec3(a.x * s, a.y * s, a.z * s); }
inline Vec3 Cross(const Vec3& a, const AxisVec& b) { return Vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
inline float Length(const Vec3& v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
struct Quat { float x, y, z, w; };

Vec3 __cdecl Normalize(const Vec3& in);                                   // 0x436ce0
AxisVec __cdecl RotateByQuat(const Vec3& v, const Quat& q);                  // 0x59aed0
float __cdecl SignedDot(const Vec3* a, const Vec3* b, const AxisVec* axis);  // 0x69b760

static float sPi = 3.14159274f;          // 0x1522600
static AxisVec sAxisA(1.0f, 0.0f, 0.0f);   // 0x1522610
static AxisVec sAxisB(0.0f, 1.0f, 0.0f);   // 0x152261c
static AxisVec sAxisC(0.0f, 0.0f, 1.0f);   // 0x1522628
static AxisVec kFwd = sAxisB;   // 0x15f7164
static AxisVec kUp = sAxisC;    // 0x15f70e8

struct RefCountObj {
  virtual void slot0();
  virtual int AddRef();
  virtual int Release();
  int mnRefCount;
};

struct PathT : RefCountObj {
  Vec3 mTarget;
  Vec3 mTeleport;
  float mSpeed;
  float mReached;
  unsigned char mType, mCount, mPriority, mRoom;
  PathT() { mnRefCount = 0; }
  Vec3 GetTarget() const { return mTarget; }
};

template <class T> struct ARC {
  T* p;
  __forceinline ARC& operator=(T* q) {
    if (q != p) {
      T* old = p;
      if (q) q->AddRef();
      p = q;
      if (old) old->Release();
    }
    return *this;
  }
  __forceinline void Reset() {
    T* t = p;
    if (t) { p = 0; t->Release(); }
  }
};

struct PlayModeCreature;
struct AnimCreature { char pad0[4]; Vec3 mPosition; Quat mRotation; };
struct AnimData {
  char pad0[0x2c];                 // +0x00
  Vec3 mTargetPosition;            // +0x2c
  Vec3 mActualPosition;            // +0x38
  char pad1[0x4c - 0x44];          // +0x44
  float mMovementSpeed;            // +0x4c
  float mRotationSpeed;            // +0x50
  Vec3 GetActualPosition() const { return mActualPosition; }
  const Vec3& GetActualPositionRef() const { return mActualPosition; }
  void SetTargetPosition(const Vec3* p, int a, int b);  // 0x59b0f0
  void SetTargetAngle(float angle, int b);              // 0x59b2f0
};
struct PlayMode {
  char pad[0x7c];
  struct { ARC<PlayModeCreature>* mpBegin; ARC<PlayModeCreature>* mpEnd; } mCreatures;
  void StopWalk(AnimCreature* c, unsigned id);  // 0x62a1a0
  void FUN_00628960(AnimCreature* c, unsigned id);  // 0x00628960
};
struct CasualPath {
  void SetPositionOffset(float x, float y);                      // 0x62da00
  bool FindPath(float x, float y, float tx, float ty);           // 0x62e010
  void StartPath();                                              // 0x62dbf0
  bool GetNextPathPoint(Vec3* out);                              // 0x62de30
};
struct PathVec {
  ARC<PathT>* mpBegin;
  ARC<PathT>* mpEnd;
  ARC<PathT>* mpCap;
  unsigned size() const { return mpEnd - mpBegin; }
  void EraseFirst(ARC<PathT>* it);                              // 0x6b5990
  void PushBack(ARC<PathT>* end, ARC<PathT>* value);            // 0x5c8480
};

struct PlayModeCreature : RefCountObj {
  AnimCreature* mAnimCreature;   // +8
  void* mEditorBaseMode;         // +0xc
  AnimData* mData;               // +0x10
  PlayMode* mPlayMode;           // +0x14
  CasualPath* mPath;             // +0x18
  unsigned mCreatureID;          // +0x1c
  float mCollisionRadius;        // +0x20
  bool mCollision;               // +0x24
  float mPathWaitTime;           // +0x28
  float mSaveSpeed;              // +0x2c
  float mSaveRot;                // +0x30
  float mWaitAfter;              // +0x34
  ARC<PathT> mPathInWaiting;     // +0x38
  PathVec mPathList;             // +0x3c

  Vec3 GetPosition() const { return mData->GetActualPosition(); }
  PathT* NewPath(const Vec3* pos, float speed, char type, float reached);  // 0x62cb20
  bool AtFirstTarget(const Vec3* p);                                      // 0x62cbc0
  void BlockOthers();                                                      // 0x62ca80
  void AddPathTarget(PathT* p, bool replace);                              // 0x62ce00

  bool MoveTo(int unused, int unused2, bool go, bool follow);  // @ 0x0062d0f0
};

static inline bool Empty(const PathVec& v) { return ((((char*)v.mpEnd - (char*)v.mpBegin) >> 2) == 0); }

static __forceinline void ClearList(PathVec& v) {
  int n = ((char*)v.mpEnd - (char*)v.mpBegin) >> 2;
  if (n > 0) {
    do {
      v.mpEnd--;
      PathT* t = v.mpEnd->p;
      if (t) t->Release();
      --n;
    } while (n != 0);
  }
}

// @ 0x0062cb20  SP::cSPPlayMode_Creature::NewPath
PathT* PlayModeCreature::NewPath(const Vec3* pos, float speed, char type, float reached) {
  PathT* o = (PathT*)operator new(0x2c, "Casual", 0, 0, 0, 0);
  if (o != 0) {
    o->mnRefCount = 0;
    *(void**)o = (void*)&gThemeMusicVt;
  } else {
    o = 0;
  }
  o->mTarget = *pos;
  o->mSpeed = speed;
  o->mType = type;
  o->mReached = reached;
  o->mPriority = 0;
  o->mCount = 0;
  o->mRoom = 0;
  return o;
}

// @ 0x0062cbc0  SP::cSPPlayMode_Creature::AtFirstTarget
bool PlayModeCreature::AtFirstTarget(const Vec3* p) {
  PathT* t = mPathList.mpBegin[0].p;
  float d[2];
  d[0] = t->mTarget.x - p->x;
  d[1] = t->mTarget.y - p->y;
  if (fabsf(d[0]) < 1.52587890625e-05f &&
      fabsf(d[1]) < 1.52587890625e-05f)
    return true;
  return false;
}

// @ 0x0062cc20  SP::cSPPlayMode_Creature::SetTarget
void __fastcall FUN_0062cc20(void* self, int unused, const Vec3* p, int unused2) {
  PlayModeCreature* c = (PlayModeCreature*)self;
  AnimData* d = c->mData;
  d->SetTargetPosition(p, 0, 1);
  Vec3 pos = d->mActualPosition;
  if (p->x == pos.x && p->y == pos.y && p->z == pos.z) return;
  Vec3 fwd;
  fwd.x = -kFwd.x;
  fwd.y = -kFwd.y;
  fwd.z = -kFwd.z;
  Vec3 dir;
  dir.x = p->x - pos.x;
  dir.y = p->y - pos.y;
  dir.z = p->z - pos.z;
  float angle = -SignedDot(&dir, &fwd, &kUp);
  d->SetTargetAngle(angle, 0);
}

// Part ids in the creature's animation data that leave the walker running.
enum { kPathIdA = 0x452b634, kPathIdB = 0x452b64a };

// @ 0x0062CE00  SP::cSPPlayMode_Creature::AddPathTarget
void PlayModeCreature::AddPathTarget(PathT* p, bool replace) {
  if (replace) FUN_0062cb90(this);
  if (Empty(mPathList)) {
    unsigned id;
    void* vt = *(void**)mAnimCreature;
    typedef void (__thiscall* PartIdFn)(void*, unsigned*, int, int, int);
    ((PartIdFn)(*(void**)((char*)vt + 0x58)))(mAnimCreature, &id, 0, 0, 0);
    if (id == kPathIdA || id == kPathIdB) {
      FUN_0062cc20(this, 0, &p->mTarget, 0);
    } else {
      FUN_0062cc20(this, 0, &p->mTarget, 0);
      mPlayMode->FUN_00628960(mAnimCreature, mCreatureID);
    }
    int* dst = (int*)&p->mTarget;
    const int* src = (const int*)&mData->mTargetPosition;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
  }
  ARC<PathT> tmp;
  tmp.p = p;
  if (p != 0) p->AddRef();
  if (mPathList.mpEnd < mPathList.mpCap) {
    ARC<PathT>* slot = mPathList.mpEnd;
    mPathList.mpEnd = slot + 1;
    if (slot != 0) {
      slot->p = p;
      if (p != 0) p->AddRef();
    }
  } else {
    mPathList.PushBack(mPathList.mpEnd, &tmp);
  }
  if (tmp.p != 0) tmp.p->Release();
}

// @ 0x0062cef0  SP::cSPPlayMode_Creature::UpdateMovement
void __fastcall FUN_0062cef0(void* self, int unused, unsigned int dtMs) {
  PlayModeCreature* c = (PlayModeCreature*)self;
  if (!c->mAnimCreature) return;
  float dt = dtMs * 0.001f;
  if (c->mWaitAfter > 0.0f) {
    c->mWaitAfter -= dt;
    if (c->mWaitAfter < 0.0f) c->mWaitAfter = 0.0f;
  }
  if (Empty(c->mPathList)) {
    PathT* w = c->mPathInWaiting.p;
    if (!w) return;
    c->mPathWaitTime -= dt;
    if (c->mPathWaitTime > 0.0f) return;
    w->mReached = (float)w->mCount * 0.3f + w->mReached + 0.6f;
    float ax = c->mAnimCreature->mPosition.x;
    float ay = c->mAnimCreature->mPosition.y;
    float az = c->mAnimCreature->mPosition.z;
    float dx = ax - w->mTarget.x;
    float dy = ay - w->mTarget.y;
    float dz = az - w->mTarget.z;
    if (w->mReached < sqrtf(dx * dx + dy * dy + dz * dz)) {
      w->mCount = w->mCount + 1;
      c->AddPathTarget(c->mPathInWaiting.p, 0);
      c->mPathWaitTime = 0.5f;
      return;
    }
    if (w->mType == 1) c->mWaitAfter = 2.0f;
    c->mPlayMode->StopWalk(c->mAnimCreature, c->mCreatureID);
    c->mPathInWaiting.Reset();
    return;
  }
  PathT* first = c->mPathList.mpBegin[0].p;
  float ax = c->mAnimCreature->mPosition.x;
  float ay = c->mAnimCreature->mPosition.y;
  float az = c->mAnimCreature->mPosition.z;
  float dx = ax - first->mTarget.x;
  float dy = ay - first->mTarget.y;
  float dz = az - first->mTarget.z;
  if (first->mReached < sqrtf(dx * dx + dy * dy + dz * dz)) return;
  unsigned count = (unsigned)(c->mPathList.mpEnd - c->mPathList.mpBegin);
  if (count > 1) {
    FUN_0062cc20(c, 0, &c->mPathList.mpBegin[1].p->mTarget, 0);
    c->mPathList.mpBegin[1].p->mTarget = c->mData->mTargetPosition;
    c->mPathList.EraseFirst(c->mPathList.mpBegin);
    return;
  }
  if (first->mType == 1) c->mWaitAfter = 2.0f;
  c->mPlayMode->StopWalk(c->mAnimCreature, c->mCreatureID);
  c->mPathInWaiting.Reset();
  c->mPathList.EraseFirst(c->mPathList.mpBegin);
}

// @ 0x0062d0f0
bool PlayModeCreature::MoveTo(int, int, bool go, bool follow) {
  if (!go) {
    if (Empty(mPathList)) return false;
    float spd = mData->mMovementSpeed;
    float rot = mData->mRotationSpeed;
    if (spd != 0.0f) {
      mSaveSpeed = spd;
      mSaveRot = rot;
      mPlayMode->StopWalk(mAnimCreature, mCreatureID);
    }
    AnimData* d = mData;
    d->mMovementSpeed = 0.0f;
    d->mRotationSpeed = rot;
    return true;
  }
  PlayModeCreature* other = mPlayMode->mCreatures.mpBegin[0].p;
  if (follow && !Empty(other->mPathList)) {
    if (!Empty(mPathList) && mPathList.mpBegin[0].p->mType == 1) return true;
    Vec3 otherPos = other->mData->GetActualPosition();
    Vec3 target = other->mPathList.mpBegin[0].p->GetTarget();
    Vec3 dir = target - otherPos;
    dir.z = 0.0f;
    dir = Normalize(dir);
    Vec3 side = Cross(dir, kUp);
    side = Normalize(side);
    Vec3 pos = mData->GetActualPosition();
    otherPos = pos - otherPos;
    otherPos.z = 0.0f;
    otherPos = Normalize(otherPos);
    dir = kFwd;
    dir = RotateByQuat(dir, other->mAnimCreature->mRotation);
    dir = Normalize(dir);
    float dot = SignedDot(&dir, &otherPos, &kUp);
    Vec3 offset = side * (other->mCollisionRadius + mCollisionRadius);
    Vec3 newPos;
    if (dot < sPi)
      newPos = AxisVec(offset.x + pos.x, offset.y + pos.y, offset.z + pos.z);
    else
      newPos = AxisVec(pos.x - offset.x, pos.y - offset.y, pos.z - offset.z);
    if (Length(newPos) > 5.0f) {
      if (dot < sPi)
        newPos = pos - offset * 2.0f;
      else
        newPos = offset * 2.0f + pos;
    }
    PathT* np = NewPath(&newPos, 2.0f, 0, 0.2f);
    if (np) {
      np->mType = 1;
      np->mPriority = 1;
      AddPathTarget(np, 1);
      return true;
    }
    return true;
  }

  {
  Vec3 cur = mData->mActualPosition;
  if (Empty(mPathList)) {
    mData->SetTargetPosition(&cur, 0, 1);
    return mPathInWaiting.p;
  }
  unsigned i;
  for (i = 0; i < mPathList.size() - 1; ++i) {
    if (mPathList.mpBegin[i].p->mPriority == 1) break;
  }
  PathT* sp = mPathList.mpBegin[i].p;
  unsigned type = sp->mType;
  unsigned prio = sp->mPriority;
  float speed = sp->mSpeed;
  mPath->SetPositionOffset(cur.x, cur.y);
  BlockOthers();
  sp = mPathList.mpBegin[i].p;
  if (mPath->FindPath(cur.x, cur.y, sp->mTarget.x, sp->mTarget.y)) {
    ClearList(mPathList);
    mPath->StartPath();
    Vec3 point;
    point.z = 0.0f;
    bool done;
    do {
      Vec3 raw;
      CasualPath* path = mPath;
      done = path->GetNextPathPoint(&raw);
      point.x = raw.x;
      point.y = raw.y;
      if (point.x != cur.x || point.y != cur.y || point.z != cur.z) {
        PathT* o = NewPath(&point, speed, 0, 0.2f);
        if (done) {
          o->mType = type;
          o->mPriority = prio;
        }
        AddPathTarget(o, 0);
      }
    } while (!done);
    return true;
  }
  mData->SetTargetPosition(&cur, 0, 1);
  mPlayMode->StopWalk(mAnimCreature, mCreatureID);
  if (mPathList.mpBegin[i].p->mPriority == 1) {
    if (mPathInWaiting.p != 0) mPathInWaiting.Reset();
    PathT* src = mPathList.mpBegin[i].p;
    PathT* np = NewPath(&src->mTarget, 1.5f, 0, 0.2f);
    mPathInWaiting = np;
    mPathInWaiting.p->mSpeed = mPathList.mpBegin[i].p->mSpeed;
    mPathInWaiting.p->mType = mPathList.mpBegin[i].p->mType;
    mPathInWaiting.p->mPriority = mPathList.mpBegin[i].p->mPriority;
    mPathInWaiting.p->mReached = mPathList.mpBegin[i].p->mReached;
    mPathInWaiting.p->mRoom = mPathList.mpBegin[i].p->mRoom;
    PathT* s2 = mPathList.mpBegin[i].p;
    PathT* d2 = mPathInWaiting.p;
    d2->mTeleport = s2->mTeleport;
    mPathInWaiting.p->mCount = mPathList.mpBegin[i].p->mCount;
    mPathWaitTime = 0.5f;
  } else {
    mPathInWaiting.Reset();
  }
  ClearList(mPathList);
  return true;
  }
}

// ---- 0x0062d8a0 (64x64 navigation-grid neighbour table) ----

extern const float kGridStep;  // 0x013fe21c  (1/63)
extern const float kNegHalf;   // 0x013ec488  (-0.5)

struct GridCell {
  float x;                 // +0x00
  float y;                 // +0x04
  GridCell* n[8];          // +0x08  [0]=left [2]=down [4]=right [6]=up; odd slots null
  char pad28[8];           // +0x28
  unsigned char flag;      // +0x30
  char pad31[0x0f];        // +0x31
};

struct GridTable {
  char pad00[8];           // +0x00
  float mWidth;            // +0x08
  float mHeight;           // +0x0c
  float mStepX;            // +0x10
  float mStepY;            // +0x14
  float mOriginX;          // +0x18
  float mOriginY;          // +0x1c
  char pad20[0x18];        // +0x20
  GridCell mCells[64 * 64];  // +0x38

  void Build(float width, float height);  // 0x0062d8a0
};

// @ 0x0062D8A0
void GridTable::Build(float width, float height) {
  mStepX = width * kGridStep;
  mWidth = width;
  mHeight = height;
  mStepY = height * kGridStep;
  mOriginX = width * kNegHalf;
  mOriginY = height * kNegHalf;
  for (int row = 0; row < 64; ++row) {
    for (int col = 0; col < 64; ++col) {
      GridCell* c = &mCells[row * 64 + col];
      c->x = (float)row * mStepX + mOriginX;
      c->y = (float)col * mStepY + mOriginY;
      c->flag = 0;
      for (int k = 0; k < 8; ++k) {
        switch (k) {
          case 0: c->n[0] = col > 0 ? c - 1 : 0; break;
          case 1:
          case 3:
          case 5:
          case 7: c->n[k] = 0; break;
          case 2: c->n[2] = row < 63 ? c + 64 : 0; break;
          case 4: c->n[4] = col < 63 ? c + 1 : 0; break;
          case 6: c->n[6] = row > 0 ? c - 64 : 0; break;
        }
      }
    }
  }
}
