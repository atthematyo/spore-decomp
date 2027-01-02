#include "types.h"
typedef unsigned int u32;
struct Less { bool operator()(u32 a, u32 b) const { return a < b; } };
struct Action { int mType; int mObject; int mOther; int mAmount; int m10; int mFlags; char p18[0x184 - 0x18]; int mState; };   // 0x188
struct Act { char p[0x84]; Action* mpBegin; Action* mpEnd; int size() const { return mpEnd - mpBegin; } };
struct Entry { bool mbDone; int mCount; char p08[0x1ac - 8]; };
struct Progress { Entry* mpEntries; };
struct Object { bool IsUnique(); };
struct ActInfo { char m0, m1; bool mbVisible; char p03[0x4e0 - 3]; };
struct Info { char p[0x70]; ActInfo* mpActs; };
struct Pair { u32 first; int second; };
__declspec(noinline) Pair* lower_bound(Pair* first, Pair* last, const u32& key, Less compare) {
    int count = last - first;
    while (count > 0) { Pair* it = first; int half = count >> 1; it += half; if (it->first < key) { first = ++it; count -= half + 1; } else count = half; }
    return first;
}
struct Costs { Pair* mpBegin; Pair* mpEnd; Pair* mpCapacity; int mAllocator[2]; Less mCompare; 
    Costs() : mpBegin(0), mpEnd(0), mpCapacity(0) {} ~Costs() { if (mpBegin) operator delete[](mpBegin); }
    __declspec(noalias) int& operator[](const u32& key); 
    Pair* end() { return mpEnd; }
    struct Range { Pair* first; Pair* second; Range(Pair* a, Pair* b) : first(a), second(b) {} };
    Range equal_range(const u32& key) { Pair* it = lower_bound(mpBegin, mpEnd, key, mCompare); if (it == mpEnd || mCompare(key, it->first)) return Range(it, it); return Range(it, it + 1); }
    Pair* find(const u32& key) { Range r = equal_range(key); return r.first != r.second ? r.first : mpEnd; } };
struct Record { int first; int pad; Object second; char p[0x27e8 - 9]; };
__declspec(noinline) Record* lower_bound(Record* first, Record* last, const int& key, bool compare) {
    int count = last - first;
    while (count > 0) { Record* it = first; int half = count >> 1; it += half; if (it->first < key) { first = ++it; count -= half + 1; } else count = half; }
    return first;
}
struct IdLess { bool m; bool operator()(int a, int b) const { return a < b; } };
struct Records { Record* mpBegin; Record* mpEnd; Record* mpCapacity; int mAllocator[2]; bool mCompare;
    Record* end() { return mpEnd; }
    struct Range { Record* first; Record* second; Range(Record* a, Record* b) : first(a), second(b) {} };
    Range equal_range(const int& key) { Record* it = lower_bound(mpBegin, mpEnd, key, mCompare); if (it == mpEnd || IdLess()(key, it->first)) return Range(it, it); return Range(it, it + 1); }
    Record* find(const int& key) { Range r = equal_range(key); return r.first != r.second ? r.first : mpEnd; } };
struct Owner { char p[0x2bf4]; Records mRecords; };
struct Scenario { char p[0x10]; Owner* mpOwner;
    bool CountCosts(int act, Action* action, int index, int* first, Progress* progress);
    int CountOf(int act, Action* a, int id, Entry* e, int, int, bool* flag, int); Info* GetInfo(int id); bool IsVisible(int id, int act);
    __forceinline Object* GetObject(int id) { Object* o = 0; Record* it = mpOwner->mRecords.find(id); if (mpOwner->mRecords.end() != it) o = &it->second; return o; } };
Act* __stdcall GetAct(int act);
inline bool IsCounted(int t) { return t == 3 || t == 7 || t == 6 || t == 10 || t == 9; }
inline bool IsPlain(const Action* a) { return a->mType != 4 && a->mType != 5 && a->mType != 11; }
// @ 0x00f420d0
bool Scenario::CountCosts(int act, Action* action, int index, int* first, Progress* progress)
{
    bool any = false, chosen = false;
    bool open;
    Costs costs;
    Act* const data = GetAct(act);
    int count = data->size();
    if (index >= count)
        count = index + 1;
    if (first)
        *first = -1;
    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i < count; ++i) {
            Action* const a = action && index == i ? action : &data->mpBegin[i];
            if (!IsCounted(a->mType))
                continue;
            if (pass != !IsCounted(a->mType))
                continue;
            if (progress && progress->mpEntries[i].mbDone)
                continue;
            if (a->mObject != -1) {
                int cost = CountOf(act, a, a->mObject, progress ? &progress->mpEntries[i] : 0, 0, 0, &open, 0);
                const int id = a->mObject;
                Object* const object = GetObject(id);
                if (cost == 0 && open && progress && IsPlain(a)) {
                    Info* const info = GetInfo(id);
                    if ((!info || !info->mpActs[act].mbVisible) && (!object || object->IsUnique()))
                        cost = 0x7fffffff;
                }
                int used = 0;
                {
                    Pair* const it = costs.find(a->mObject);
                    if (it != costs.end())
                        used = it->second;
                }
                const int rest = cost - used;
                int need = a->mAmount;
                if (need == 0)
                    need = cost;
                if (progress)
                    need -= progress->mpEntries[i].mCount;
                if (need > rest && used > 0) {
                    any = true;
                    if (!action || a == action) {
                        a->mFlags |= 1;
                        if (a->mState == -1)
                            a->mState = 0x18;
                        if (a == action)
                            chosen = true;
                        if (first && *first == -1)
                            *first = i;
                    }
                }
                if (pass == 0)
                    costs[a->mObject] += need;
            }
            if ((a->mType == 9 || a->mType == 6 || a->mType == 10) && a->mOther != -1) {
                int cost = CountOf(act, a, a->mOther, progress ? &progress->mpEntries[i] : 0, 0, 0, &open, 0);
                const int id = a->mOther;
                Object* const object = (Object*)GetInfo(id);
                if (cost == 0 && open && progress && IsPlain(a) && !IsVisible(id, act) && (!object || object->IsUnique()))
                    cost = 0x7fffffff;
                int used = 0;
                {
                    Pair* const it = costs.find(a->mOther);
                    if (it != costs.end())
                        used = it->second;
                }
                const int rest = cost - used;
                int need = a->mAmount;
                if (need == 0)
                    need = cost;
                if (progress)
                    need -= progress->mpEntries[i].mCount;
                if (need > rest && used > 0) {
                    any = true;
                    if (!action || a == action) {
                        a->mFlags |= 1;
                        if (a->mState == -1)
                            a->mState = 0x18;
                        if (a == action)
                            chosen = true;
                        if (first && *first == -1)
                            *first = i;
                    }
                }
                if (pass == 0)
                    costs[a->mOther] += need;
            }
        }
    }
    return action ? chosen : any;
}
