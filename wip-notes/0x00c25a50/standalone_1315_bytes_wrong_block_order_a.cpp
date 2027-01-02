#include <new>
//@@
typedef unsigned int u32; typedef unsigned short u16;
struct V3 { float x, y, z; }; struct C3 : V3 { __forceinline C3(const V3& o) { x = o.x; y = o.y; z = o.z; } }; extern const V3 kZero; extern const float kH; extern const float k20;
struct Bx { V3 lo, hi; };
#define P1(n) virtual void n();
struct Tree; struct Item { int id; char p4[0x10]; float amt; };
struct Loc { P1(a0)P1(a1)P1(a2)P1(a3)P1(a4)P1(a5)P1(a6)P1(a7)P1(a8)P1(a9)P1(a10) virtual const V3& Pos(int i); };
struct Tb { char p[0x34]; }; struct Tree { char p0[0x34]; Loc loc; char p38[0x128 - 0x38]; int res; u32 kind; int p130; float left; };
struct Bun { P1(a0)P1(a1)P1(a2)P1(a3)P1(a4)P1(a5)P1(a6)P1(a7)P1(a8)P1(a9)P1(a10)P1(a11)P1(a12)P1(a13) virtual float Max(int kind); virtual float Cap(); float Load(); Tree* Src(); char p4[0x88]; };
struct Phy { P1(b0)P1(b1)P1(b2)P1(b3)P1(b4)P1(b5)P1(b6)P1(b7)P1(b8)P1(b9)P1(b10)P1(b11)P1(b12)P1(b13)P1(b14)P1(b15)P1(b16)P1(b17)P1(b18)P1(b19)P1(b20)P1(b21)P1(b22)P1(b23)P1(b24)P1(b25) virtual const Bx& Box(); };
struct BM { void Drop(float a, Bun* b, int kind); float Take(float a, int res, Tree* t); }; BM* Buns();
struct Tm { u16 f, n; V3 p; float s; float m[9]; Tm(); __forceinline void Scale(float v) { s = v; ++n; } };
struct Mdl { P1(a0)P1(a1)P1(a2)P1(a3)P1(a4)P1(a5) virtual void SetT(const Tm& t); P1(a7) virtual void GetT(Tm& t); };
struct Eff { char p[8]; int idx; char pc[0x80]; Mdl* mdl; };
struct Rw { int id; char p[0x2b8]; }; struct T1 { char p[0x2e4]; Rw* rows; }; struct T2 { char p[0x17c]; T1* t; }; struct T3 { char p[0x590]; float grow; }; struct Tl { int id; char p[0x20]; };
struct Pr2 { void* a; int b; __forceinline Pr2(void* x, int y) : a(x), b(y) {} __forceinline operator void* const*() const { return (void* const*)this; } };
struct Two { void* a; int b; };
struct Cz { char p0[0x34]; Bun bun; Phy phy; char pc4[0xb20 - 0xc4]; T3* b20; char pb24[0xb54 - 0xb24]; T2* b54; char pb58[0xe40 - 0xb58]; Tl* tools; char pe44[0xfc4 - 0xe44]; int fc4; void* fc8; char pfcc[0xffc - 0xfcc]; int ffc; char p1000[2]; bool f1002; V3 off; char p1010[4]; int f1014;
 __forceinline bool HasWood(const Tree* tree) const { return tree && tree->left > 0.0f; } static __forceinline u32 Anim(int c) { return 0x66897b4 + (c >= 2 ? 1 : 0); } __forceinline bool Can(const Tree* tree) { return tree && tree->left > 0.0f && bun.Load() < bun.Cap(); } __forceinline bool No(const Tree* tree) { return !tree || !(tree->left > 0.0f) || !(bun.Load() < bun.Cap()); } __forceinline bool Can2(const Tree* tree) { if (!tree) return false; if (!(tree->left > 0.0f)) return false; return bun.Load() < bun.Cap(); } __forceinline const Tl& Tool() { return tools[ToolIx()]; } int Count(); Item* Held(u32 id, int a); bool IsAnim(u32 a); u32 PlayAt(u32 a, const V3& p); u32 PlayOn(u32 a, Loc* l, int i, void* w); int ToolIx(); bool Wait(u32 ev, void* out, u32 a, int b, int c); int KindOf(u32 k); void Give(int k, Item* it); Item* Swap(Item* it, int a); void Fin(int i); void Snd(int s, int a); void Fx(int a, int i, int b, int s, int c); Eff* Find(int s); void Att(int id, Eff* e); void Vis(int a, int b, int i, int c); void Soc(Tree* t, int a); bool Done(u32 a); bool Upd(Tree* tree); };
void Tint(Cz* c, u32 anim, void* const* a, int na, void* const* b, int nb);
__forceinline const float& Min(const float& a, const float& b) { return b < a ? b : a; }
static const float kMx = 20.0f;
#define GATHER const float mx = bun.Max(tree->kind); const float ld = bun.Load(); float amt = tree->left; amt = Min(amt, kMx); amt = Min(mx - ld, amt);
#define WW Pr2 w(fc8, tools[ToolIx()].id);
#define GG { if (!IsAnim(anim)) { \
            const u32 p = PlayAt(anim, tree->loc.Pos(fc4)); \
            if (count >= 2) if (count > 2) { WW Tint(this, p, w, 2, w, 2); } \
        } else if (Wait(0x2109513e, &held, anim, 0, 1)) { \
            int k = 7; if (tree->kind <= 4) k = KindOf(tree->kind); \
            Give(k, held); \
            Item* const it = Swap(held, 0); \
            GATHER \
            Buns()->Take(amt, tree->res, tree); \
            it->amt = amt; \
        } }
#define DD { if (!IsAnim(anim)) { \
            const u32 p = PlayOn(anim, tree ? &tree->loc : 0, -1, fc8); \
            if (count >= 2) if (count > 2) { void* w[2]; w[0] = fc8; w[1] = (void*)held->id; Tint(this, p, w, 2, w, 2); } \
        } else { int ev; if (Wait(0xb79daccc, &ev, anim, 0, 1)) { \
            u32 kind = 1; if (bun.Src()) kind = bun.Src()->kind; else if (tree) kind = tree->kind; \
            Buns()->Drop(held->amt, &bun, kind); \
            int ix = ev; if (ix == -1) ix = fc4; \
            Fin(ix); \
            const int snd = ix + 0x2735300; \
            Snd(snd, 1); \
            if (ix == fc4) ffc = 0; \
            const Bx& bx = phy.Box(); const float s = (bx.hi.z - bx.lo.z) * kH; \
            Fx(0, ix, 0, snd, 1); \
            Eff* const e = Find(snd); \
            if (e && f1014) { \
                Att(b54->t->rows[e->idx].id, e); \
                Vis(0, 0, e->idx, 0); \
                if (e->mdl) { Tm t; e->mdl->GetT(t); t.Scale(s); e->mdl->SetT(t); } \
            } \
        } } }
#define II { if (!f1002) { \
        if (!IsAnim(0x2796b30)) { Tree* const o = bun.Src(); PlayOn(0x2796b30, o ? &o->loc : 0, -1, fc8); } \
        else { int ix; if (Wait(0xbfa50b5a, &ix, 0x2796b30, 0, 1)) { \
            off = C3(kZero); f1002 = true; Soc(bun.Src(), -1); \
        } } \
    } else return Done(anim) && Done(0x2796b30); }
bool Cz::Upd(Tree* tree)
{
    int count = Count(); if (b20->grow == 0.0f) count = 1;
    const u32 anim = 0x66897b4 + (count >= 2);
    Item* held = Held(0x800780, 0);
//@ S:a
if (tree && tree->left > 0.0f && bun.Load() < bun.Cap() && !held) GG else if (held) DD else II return false;
//@ end
}
