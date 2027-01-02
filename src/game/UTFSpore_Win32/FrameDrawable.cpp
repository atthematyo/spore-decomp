// src/game/UTFSpore_Win32/FrameDrawable.cpp -- migrated from slice(s) s0096f3f0, s0096e3a0 by tools/migrate/rewrite.py
// Object file: UTFSpore_Win32/FrameDrawable.obj.  Function bodies keep the slice's code; types, members and virtual calls use the
// canonical headers under src/game/include.  Each function keeps its '// @ 0xVA' marker.

// addresses retail relocates here, named so the build relocates them too
extern "C" void* kWinProcBaseVtbl[];
extern "C" char g_14424bc[];
extern "C" char g_14424d4[];
extern "C" char DAT_01485720[];  // 0x01485720

#include "game/types.h"
#include <math.h>
#include "EA/UTFWin/CustomDrawable.h"
#include "EA/UTFWin/Draw2D.h"
#include "EA/UTFWin/RenderContext.h"
#include "EA/UTFWinControls/WinGrid.h"
#include <intrin.h>
struct Batch2D;
struct IRenderMode;
struct RenderCtx {  // defined in UTFSpore_Win32/Render.cpp
    Batch2D* Begin2D(IRenderMode*);  // 0x0095bc10
};
#pragma intrinsic(sqrt)

// ---- items of slice s0096e3a0 begin (TODO(rewrite): local stubs, replace by canonical classes)
struct Ctx96 : public EA::UTFWin::CustomDrawable {
    char pad[0x50];
    void a(float* p, float f);       // 0x96f1b0
    void b(float* p);                // 0x96f1f0
    int  q(EA::COM::InterfaceId iid); // 0x96f240
    __declspec(noinline) int  s(unsigned flags);          // 0x96f280
};
// ---- items of slice s0096e3a0 end

// ---- items of slice s0096f3f0 begin (TODO(rewrite): local stubs, replace by canonical classes)
namespace EA {
namespace UTFWin {
struct DrawParams {
    uint32_t mState;        // +0x00  picks the style, 0x0096f280
    uint32_t mUnknown04;    // +0x04
    uint32_t mFillColor;    // +0x08  0 draws no background
};
struct Canvas;              // Draw2D, under the name RenderUtils.cpp defines the call with
namespace Drawing {
void __cdecl GradientBox(Canvas*, const float* outer, const float* inner, const float* outerColors, const float* innerColors);  // 0x0095d540
}
namespace Color {
unsigned int Lerp(unsigned int from, unsigned int to, float t);  // 0x007f5eb0
}
}
}
namespace EA {
namespace UTFWinControls {
class FrameDrawable { public:
    void* vtbl;            // +0x00
    void* vtblSer;         // +0x04
    int   mRefCount;       // +0x08
    struct Style {
        int      mStyle;       // +0x00  how the frame is drawn, 0 to 10
        uint32_t mColor;       // +0x04
    };
    Style mStyles[8];          // +0x0c  one for each button state, 0x0096f280 picks
    RectT<float> mBorderWidth; // +0x4c
    uint32_t mOutlineColor;    // +0x5c

    FrameDrawable();                                                        // 0x0096fe30
    void CreateRenderables(UTFWin::RenderContext& context, const RectT<float>& area, const UTFWin::DrawParams& params);  // 0x0096f3f0
};
}
}
// ---- items of slice s0096f3f0 end

// @ 0x0096f1b0
void Ctx96::a(float* p, float f)
{
    (*(void(__thiscall**)(void*, float, float, float, float, float))((char*)*(void**)this + 0x1c))(
        this, p[0], p[1], p[2], p[3], f);
}

// @ 0x0096f1f0
void Ctx96::b(float* p)
{
    (*(void(__thiscall**)(void*, float, float, float, float))((char*)*(void**)this + 0x38))(
        this, p[0], p[1], p[2], p[3]);
}

// @ 0x0096f240
extern "C" int __fastcall FUN_0096f240(char* self, int edx_unused, int a4)
{
    int t1000;
    int t5;
    int t1002;
    int t1003;
    int t1004;
    t1000 = (int)((int)(a4));
    if (t1000 != (int)51205292) {
        if (t1000 != (int)(-289045630)) {
            *(int*)&(a4) = (int)(t1000);
            t5 = (int)reinterpret_cast<EA::UTFWin::CustomDrawable*>(self)->EA::UTFWin::CustomDrawable::AsInterface(static_cast<EA::COM::InterfaceId>(a4));
            return (int)(t5);
        }
        if ((int)(self) != (int)0) {
            t1002 = (int)((int)(self) + (int)4);
            return (int)(t1002);
        }
        t1003 = (int)((int)0);
        return (int)(t1003);
    }
    t1004 = (int)((int)(self));
    return (int)(t1004);
}

// @ 0x0096f280
int Ctx96::s(unsigned flags)
{
    char* self = (char*)this;
    switch (flags & 7) {
    case 0:
        if ((flags & 8) != 0 && *(int*)(self + 0x2c) != 0)
            return (int)(self + 0x2c);
        break;
    case 1:
        if ((flags & 8) != 0 && *(int*)(self + 0x34) != 0)
            return (int)(self + 0x34);
        if (*(int*)(self + 0x14) != 0)
            return (int)(self + 0x14);
        break;
    case 2:
        if ((flags & 8) != 0) {
            if (*(int*)(self + 0x3c) != 0)
                return (int)(self + 0x3c);
            if (*(int*)(self + 0x2c) != 0)
                return (int)(self + 0x2c);
        }
        if (*(int*)(self + 0x1c) != 0)
            return (int)(self + 0x1c);
        break;
    case 3:
        if ((flags & 8) != 0) {
            if (*(int*)(self + 0x44) != 0)
                return (int)(self + 0x44);
            if (*(int*)(self + 0x2c) != 0)
                return (int)(self + 0x2c);
        }
        if (*(int*)(self + 0x24) != 0)
            return (int)(self + 0x24);
        break;
    }
    return (int)(self + 0x0c);
}

// @ 0x0096f3b0
const char* __stdcall FUN_0096f3b0(int) { return "FrameDrawable"; }

// @ 0x0096f3f0
namespace EA { namespace UTFWinControls {

typedef RectT<float> Rect;
typedef UTFWin::Draw2D Draw2D;
static inline void SetRect(Rect& out, const Rect& in)
{
    out.mLeft = in.mLeft;
    out.mTop = in.mTop;
    out.mRight = in.mRight;
    out.mBottom = in.mBottom;
}
static inline void Expand(Rect& rect, float left, float top, float right, float bottom)
{
    rect.mLeft -= left;
    rect.mTop -= top;
    rect.mRight += right;
    rect.mBottom += bottom;
}
static inline const float& Smaller(const float& a, const float& b) { return b < a ? b : a; }
static inline void Fill(Draw2D* canvas, const Rect& rect) { canvas->Fill(rect.mLeft, rect.mTop, rect.mRight, rect.mBottom); }
static inline void GradientBox(Draw2D* canvas, const Rect& outer, const Rect& inner, const uint32_t* outerColors, const uint32_t* innerColors)
{
    UTFWin::Drawing::GradientBox((UTFWin::Canvas*)canvas, &outer.mLeft, &inner.mLeft, (const float*)outerColors, (const float*)innerColors);
}
void FrameDrawable::CreateRenderables(UTFWin::RenderContext& context, const Rect& area, const UTFWin::DrawParams& params)
{
    Draw2D* const canvas = (Draw2D*)((RenderCtx*)&context)->Begin2D(0);
    canvas->SetColor(0xffffffff);
    const Style* const style = (const Style*)((Ctx96*)this)->s(params.mState);

    Rect outer, inner;
    {
        Rect border;
        SetRect(border, mBorderWidth);
        const float width = area.mRight - area.mLeft;
        if (border.mLeft + border.mRight > width) {
            border.mLeft = Smaller(border.mLeft, (float)floor(width * 0.5f));
            border.mRight = width - border.mLeft;
        }
        const float height = area.mBottom - area.mTop;
        if (border.mTop + border.mBottom > height) {
            const float top = Smaller(border.mTop, (float)floor(height * 0.5f));
            border.mTop = top;
            border.mBottom = height - top;
        }
        SetRect(outer, area);
        if (style->mStyle == 9)
            Expand(outer, -1.0f, -1.0f, -1.0f, -1.0f);
        SetRect(inner, outer);
        Expand(inner, -border.mLeft, -border.mTop, -border.mRight, -border.mBottom);
        Rect background;
        SetRect(background, inner);
        if (style->mStyle == 10)
            Expand(background, -1.0f, -1.0f, -1.0f, -1.0f);
        if (params.mFillColor != 0) {
            canvas->SetColor(params.mFillColor);
            Fill(canvas, background);
        }
        const uint32_t color=style->mColor; const uint32_t c2=style->mColor;
        const uint32_t dark = UTFWin::Color::Lerp(color, color & 0xff000000, 0.2f);
        const uint32_t darker = UTFWin::Color::Lerp(color, c2 & 0xff000000, 0.6f);
        const uint32_t light = UTFWin::Color::Lerp(color, color | 0x00ffffff, 0.2f);
        const uint32_t lighter = UTFWin::Color::Lerp(color, c2 | 0x00ffffff, 0.6f);
        switch (style->mStyle) {
        case 0:
        case 2:
            canvas->SetColor(color);
            canvas->Fill(outer.mLeft, outer.mTop, outer.mRight, inner.mTop);
            canvas->Fill(outer.mLeft, inner.mBottom, outer.mRight, outer.mBottom);
            canvas->Fill(outer.mLeft, inner.mTop, inner.mLeft, inner.mBottom);
            canvas->Fill(inner.mRight, inner.mTop, outer.mRight, inner.mBottom);
            break;
        case 3:
        case 4: {
            float scale = 1.0f;     // length of a dash in border widths
            if (style->mStyle == 4)
                scale = 3.0f;
            canvas->SetColor(color);
            {
            const float dash = scale * border.mTop;
            for (float x = outer.mLeft; x <= outer.mRight; x += dash * 2.0f) {
                float end = x + dash;
                if (end + dash > outer.mRight)
                    end = outer.mRight;
                canvas->Fill(x, outer.mTop, end, inner.mTop);
            }
            }
            {
            const float dash = scale * border.mBottom;
            for (float x = outer.mLeft; x <= outer.mRight; x += dash * 2.0f) {
                float end = x + dash;
                if (end + dash > outer.mRight)
                    end = outer.mRight;
                canvas->Fill(x, inner.mBottom, end, outer.mBottom);
            }
            }
            {
            const float dash = scale * border.mLeft;
            for (float y = inner.mTop + dash; y <= inner.mBottom; y += dash * 2.0f) {
                float end = y + dash;
                if (end + dash > inner.mBottom)
                    end = inner.mBottom;
                canvas->Fill(outer.mLeft, y, inner.mLeft, end);
            }
            }
            {
            const float dash = scale * border.mRight;
            for (float y = inner.mTop + dash; y <= inner.mBottom; y += dash * 2.0f) {
                float end = y + dash;
                if (end + dash > inner.mBottom)
                    end = inner.mBottom;
                canvas->Fill(inner.mRight, y, outer.mRight, end);
            }
            }
            break;
        }
        case 5: {
            const uint32_t outerColors[4] = { dark, dark, lighter, lighter };
            const uint32_t innerColors[4] = { darker, darker, light, light };
            canvas->SetColor(0xffffffff);
            GradientBox(canvas, outer, inner, outerColors, innerColors);
            break;
        }
        case 6: {
            const uint32_t outerColors[4] = { light, light, darker, darker };
            const uint32_t innerColors[4] = { lighter, lighter, dark, dark };
            canvas->SetColor(0xffffffff);
            GradientBox(canvas, outer, inner, outerColors, innerColors);
            break;
        }
        case 10: {
            const uint32_t outerColors[4] = { dark, dark, lighter, lighter };
            const uint32_t innerColors[4] = { darker, darker, light, light };
            canvas->SetColor(0xffffffff);
            GradientBox(canvas, outer, inner, outerColors, innerColors);
            canvas->SetColor(mOutlineColor);
            ((Ctx96*)canvas)->a(&inner.mLeft, 1.0f);
            break;
        }
        case 9: {
            const uint32_t outerColors[4] = { light, light, darker, darker };
            const uint32_t innerColors[4] = { lighter, lighter, dark, dark };
            canvas->SetColor(0xffffffff);
            GradientBox(canvas, outer, inner, outerColors, innerColors);
            canvas->SetColor(mOutlineColor);
            ((Ctx96*)canvas)->a((float*)&area.mLeft, 1.0f);
            break;
        }
        case 7:
        case 8: {
            Rect middle;
            middle.mLeft = (outer.mLeft + inner.mLeft) * 0.5f;
            middle.mRight = (outer.mRight + inner.mRight) * 0.5f;
            middle.mTop = (outer.mTop + inner.mTop) * 0.5f;
            middle.mBottom = (outer.mBottom + inner.mBottom) * 0.5f;
            canvas->SetColor(0xffffffff);
            const uint32_t raised[4] = { dark, dark, lighter, lighter };
            const uint32_t sunken[4] = { lighter, lighter, dark, dark };
            if (style->mStyle == 8) {
                GradientBox(canvas, outer, middle, sunken, sunken);
                GradientBox(canvas, middle, inner, raised, raised);
            } else {
                GradientBox(canvas, outer, middle, raised, raised);
                GradientBox(canvas, middle, inner, sunken, sunken);
            }
            break;
        }
        }
    }
}
}}  // namespace EA::UTFWinControls

// @ 0x0096fe30
namespace EA { namespace UTFWinControls {
FrameDrawable::FrameDrawable()
{
    const float one = *(const float*)DAT_01485720;
    *(void* volatile*)((char*)this + 4) = (void*)kWinProcBaseVtbl;
    *(void**)((char*)this + 0) = (void*)g_14424d4;
    *(void* volatile*)((char*)this + 4) = (void*)g_14424bc;
    _ReadWriteBarrier();
    int zero = 0;
    *(int*)((char*)this + 8) = zero;
    *(float*)((char*)this + 0x4c) = one;
    *(float*)((char*)this + 0x50) = one;
    *(float*)((char*)this + 0x54) = one;
    *(float*)((char*)this + 0x58) = one;
    *(int*)((char*)this + 0x5c) = (int)0xff000000;
    *(int*)((char*)this + 0x18) = zero;
    *(int*)((char*)this + 0x14) = zero;
    *(int*)((char*)this + 0x20) = zero;
    *(int*)((char*)this + 0x1c) = zero;
    *(int*)((char*)this + 0x28) = zero;
    *(int*)((char*)this + 0x24) = zero;
    *(int*)((char*)this + 0x30) = zero;
    *(int*)((char*)this + 0x2c) = zero;
    *(int*)((char*)this + 0x38) = zero;
    *(int*)((char*)this + 0x34) = zero;
    *(int*)((char*)this + 0x40) = zero;
    *(int*)((char*)this + 0x3c) = zero;
    *(int*)((char*)this + 0x48) = zero;
    *(int*)((char*)this + 0x44) = zero;
    *(int*)((char*)this + 0x10) = -1;
    *(int*)((char*)this + 0x0c) = 2;
}
}}  // namespace EA::UTFWinControls
