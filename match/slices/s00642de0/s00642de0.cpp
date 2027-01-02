// eastl::vector<T>::operator= for elements that are copied as plain memory. Retail keeps one copy per element type; the
// types are only known by size, so the records below are named after it.
//
// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast
#include "game/types.h"
inline void* operator new(size_t, void* p) { return p; }
#include "eastl/memory.h"
#include "eastl/vector.h"
#include "EA/Allocator/GlobalOperators.h"

struct EditorRecord16 { uint32_t mWords[4]; };
struct Record16 { uint32_t mWords[4]; };
struct PageRecord32 { uint32_t mWords[8]; };

// eastl::copy's and eastl::uninitialized_copy's loops, one copy per element type
typedef eastl::false_type CopyTag;
template <typename T>
T* CopyElements(const T* first, const T* last, T* dest);
template <typename T>
eastl::pointer_iterator<T> UninitializedCopyElements(eastl::pointer_iterator<const T> first,
                                                     eastl::pointer_iterator<const T> last,
                                                     eastl::pointer_iterator<T> dest, CopyTag);

template <typename T>
struct RecordVector : public eastl::VectorBase<T> {
    RecordVector& operator=(const RecordVector& x);

 private:
    T* DoAllocateAndCopy(uint32_t n, const T* first, const T* last);

    static T* UninitializedCopy(const T* first, const T* last, T* dest)
    {
        const eastl::pointer_iterator<T> end(UninitializedCopyElements(eastl::pointer_iterator<const T>(first),
            eastl::pointer_iterator<const T>(last), eastl::pointer_iterator<T>(dest), CopyTag()));
        return end.base();
    }
    // the word in front of a block is 0 when the block is not to be freed
    static bool OwnsBlock(const T* p) { return p && reinterpret_cast<const int*>(p)[-1]; }
};

template <typename T>
RecordVector<T>& RecordVector<T>::operator=(const RecordVector& x)
{
    if (&x != this) {
        const uint32_t n = x.mpEnd - x.mpBegin;
        if (n > (uint32_t)(this->mpCapacity - this->mpBegin)) {
            T* const pNewData = DoAllocateAndCopy(n, x.mpBegin, x.mpEnd);
            if (OwnsBlock(this->mpBegin))
                operator delete[](this->mpBegin);
            this->mpBegin = pNewData;
            this->mpCapacity = this->mpBegin + n;
        } else if (n > (uint32_t)(this->mpEnd - this->mpBegin)) {
            CopyElements<T>(x.mpBegin, x.mpBegin + (this->mpEnd - this->mpBegin), this->mpBegin);
            UninitializedCopy(x.mpBegin + (this->mpEnd - this->mpBegin), x.mpEnd, this->mpEnd);
        } else {
            CopyElements<T>(x.mpBegin, x.mpEnd, this->mpBegin);
        }
        this->mpEnd = this->mpBegin + n;
    }
    return *this;
}

// @ 0x00642de0 calls 0x00642aa0, 0x00705250 and 0x007f1890
template RecordVector<EditorRecord16>& RecordVector<EditorRecord16>::operator=(const RecordVector& x);
// @ 0x0076e4b0 calls 0x0076e260, 0x0076de80 and 0x0076de20
template RecordVector<PageRecord32>& RecordVector<PageRecord32>::operator=(const RecordVector& x);
// @ 0x007f19e0 calls 0x007f1920, 0x00705250 and 0x007f1890
template RecordVector<Record16>& RecordVector<Record16>::operator=(const RecordVector& x);
