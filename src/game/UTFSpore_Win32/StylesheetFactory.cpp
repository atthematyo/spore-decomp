// src/game/UTFSpore_Win32/StylesheetFactory.cpp -- migrated from slice(s) s008ff610, s00900410 by tools/migrate/rewrite.py
// Object file: UTFSpore_Win32/StylesheetFactory.obj.  Function bodies keep the slice's code; types, members and virtual calls use the
// canonical headers under src/game/include.  Each function keeps its '// @ 0xVA' marker.

#include "game/types.h"
#include "EA/IO/MemoryStream.h"
#include <new>
#include "EA/Allocator/ICoreAllocator.h"
#include <string.h>
#include <intrin.h>
#include "EA/IO/IStream.h"
#include "EA/XHTML/Style/Stylesheet.h"
#include "eastl/string.h"
using EA::IO::IStream;
void* operator new(size_t size, const char* pName, int flags, unsigned debugFlags, const char* pFile, int line);   // 0x00f473a0

// ---- items of slice s008ff610 begin (TODO(rewrite): local stubs, replace by canonical classes)
namespace eastl {
template <class T> class vector_s004c_10e0 {   // defined in SPBake/_at_004c0000.cpp
public:
    void DoInsertValues(T* pos, unsigned int n, const T& v);     // 0x004c10e0
};
}
struct CharVec {
    char* mpBegin;
    char* mpEnd;
    void DoInsertValues(char* pos, unsigned n, const char& v)
    {   // the byte and bool vectors share this code
        ((eastl::vector_s004c_10e0<bool>*)this)->DoInsertValues((bool*)pos, n, (const bool&)v);
    }
};
struct EncodingSniffer {
    char pad[8];
    CharVec buf;    // +8
    int Detect(IStream* s);
};
int __cdecl DetectEncoding(const char* p, unsigned n, int a, int b);   // 0x0093c730
// ---- items of slice s008ff610 end

// @ 0x00900370
int EncodingSniffer::Detect(IStream* s)
{
    unsigned sz = buf.mpEnd - buf.mpBegin;
    if (sz < 0x40) {
        char fill = 0;
        buf.DoInsertValues(buf.mpEnd, 0x40 - sz, fill);
    } else {
        char* nf = buf.mpBegin + 0x40;
        char* last = buf.mpEnd;
        memcpy(nf, last, last - last);
        buf.mpEnd += nf - last;
    }
    s->SetPosition(0, EA::IO::kPositionTypeBegin);
    if (s->Read(buf.mpBegin, 0x40) != 0) {
        s->SetPosition(0, EA::IO::kPositionTypeBegin);
        return DetectEncoding(buf.mpBegin, 0x40, 0, 0);
    }
    return 0;
}

struct ILogListener;
struct D_004c0410 { void FUN_004c0410(int n); };                   // 0x004c0410: the byte vector's resize
namespace EA { namespace Text {
struct WStr;
unsigned int ConvertEncoding(const wchar_t* pSource, unsigned int nSourceLength, unsigned int sourceEncoding, WStr* pDest);   // 0x0093cfb0
} }
namespace EA { namespace Allocator { class cStackAllocator; } }
namespace EA { namespace XHTML { namespace Style {
class CSSParser {
public:
    char mPad00[0x48];
    ::ILogListener* mpErrorListener;                          // +0x48
    char mPad4c[0x64 - 0x4c];
    void* InitCount(EA::Allocator::cStackAllocator* pAlloc, wchar_t* begin, int count);   // 0x008f3970
    bool Parse(Stylesheet* pSheet);                                // 0x008f9220
};
} } }
void __fastcall Fn8e2ed0(void* pThis);                             // 0x008e2ed0: CSSParser's destructor
struct ILogListener;
struct IRC;
struct IUnk;
struct ResourceRequest {
    ResourceRequest* mpNext;                                       // +0x00
    ResourceRequest* mpPrev;                                       // +0x04
    ILogListener*    mpErrorListener;                              // +0x08
    void*            mpURL;                                        // +0x0c
    char*            mTypeBegin;                                   // +0x10
    char*            mTypeEnd;                                     // +0x14
    char*            mTypeCap;                                     // +0x18
    int              mTypePad;                                     // +0x1c
    IUnk*            mpResource;                                   // +0x20
    int              mEncoding;                                    // +0x24
    int              mEncodingSource;                              // +0x28
    char             mPad2c[0x3c - 0x2c];
    IStream*         mpStream;                                     // +0x3c
    bool SetEncoding(int enc, int src);                            // 0x009002f0
};
extern const char* g_154db10;                                      // 0x0154db10: the style sheet MIME type
inline void ClearText(eastl::basic_string<wchar_t>& text) { if (text.mpBegin != text.mpEnd) { *text.mpBegin = 0; text.mpEnd = text.mpBegin; } }
class StylesheetFactory {
public:
    void*                        mpVtable;                         // +0x00
    int                          mnRefCount;                       // +0x04
    CharVec                      mBuffer;                          // +0x08
    char                         mPad10[0x1c - 0x10];
    eastl::basic_string<wchar_t> mText;                            // +0x1c
    int CreateResource(EA::XHTML::Style::Stylesheet** ppResource, unsigned int* pSize, ResourceRequest* pRequest);
};
struct StylesheetPtr {
    EA::XHTML::Style::Stylesheet* mpObject;
    StylesheetPtr(EA::XHTML::Style::Stylesheet* p) : mpObject(p) { if (mpObject) mpObject->AddRef(); }
    ~StylesheetPtr() { if (mpObject) mpObject->Release(); }
};
struct ScopedCSSParser : EA::XHTML::Style::CSSParser {
    ScopedCSSParser(EA::Allocator::cStackAllocator* pAlloc, wchar_t* begin, int count) { InitCount(pAlloc, begin, count); }
    ~ScopedCSSParser() { Fn8e2ed0(this); }
};

// @ 0x00900410
int StylesheetFactory::CreateResource(EA::XHTML::Style::Stylesheet** ppResource, unsigned int* pSize, ResourceRequest* pRequest)
{
    using namespace EA::XHTML::Style;
    if (strcmp(pRequest->mTypeBegin, g_154db10) == 0) {
        StylesheetPtr pSheet(new ("StylesheetFactory", 0, 0, 0, 0) Stylesheet((const wchar_t*)pRequest->mpURL));
        IStream* const pStream = pRequest->mpStream;
        *pSize = pStream->GetSize();
        if (pRequest->mEncodingSource > 1) {
            const int encoding = ((EncodingSniffer*)this)->Detect(pStream);
            if (encoding != 0)
                pRequest->SetEncoding(encoding, 1);
        }

        const unsigned int size = pStream->GetSize();
        if (pRequest->mEncoding == 0x10) {
            mText.resize(size / 2);
            if (pStream->Read(mText.mpBegin, size) != size) {
                pStream->Close();
                return 1;
            }
        } else {
            ((D_004c0410*)&mBuffer)->FUN_004c0410(size);
            if (pStream->Read(mBuffer.mpBegin, size) != size) {
                pStream->Close();
                return 1;
            }
            ClearText(mText);
            EA::Text::ConvertEncoding((const wchar_t*)mBuffer.mpBegin, size, pRequest->mEncoding, (EA::Text::WStr*)&mText);
        }

        ScopedCSSParser parser((EA::Allocator::cStackAllocator*)&pSheet.mpObject->mAllocator, mText.mpBegin, (int)mText.length());
        parser.mpErrorListener = pRequest->mpErrorListener;
        if (!parser.Parse(pSheet.mpObject))
            return 1;
        pSheet.mpObject->AddRef();
        *ppResource = pSheet.mpObject;
        return 0;
    }
    return 3;
}
