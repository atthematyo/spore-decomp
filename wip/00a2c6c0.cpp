typedef unsigned int u32; typedef unsigned char u8; typedef unsigned int uint;
inline void* operator new(unsigned, void* p) throw() { return p; }
// ---- items of slice s00a2c6c0 begin (TODO(rewrite): local stubs, replace by canonical classes)
template<class R> __forceinline R vcall(void* o, int off)
{ return ((R (__thiscall*)(void*))(*(void***)o)[off / 4])(o); }
template<class R, class A1> __forceinline R vcall(void* o, int off, A1 a1)
{ return ((R (__thiscall*)(void*, A1))(*(void***)o)[off / 4])(o, a1); }
template<class R, class A1, class A2> __forceinline R vcall(void* o, int off, A1 a1, A2 a2)
{ return ((R (__thiscall*)(void*, A1, A2))(*(void***)o)[off / 4])(o, a1, a2); }
template<class R, class A1, class A2, class A3> __forceinline R vcall(void* o, int off, A1 a1, A2 a2, A3 a3)
{ return ((R (__thiscall*)(void*, A1, A2, A3))(*(void***)o)[off / 4])(o, a1, a2, a3); }
template<class R, class A1, class A2, class A3, class A4>
__forceinline R vcall(void* o, int off, A1 a1, A2 a2, A3 a3, A4 a4)
{ return ((R (__thiscall*)(void*, A1, A2, A3, A4))(*(void***)o)[off / 4])(o, a1, a2, a3, a4); }
template<class R, class A1, class A2, class A3, class A4, class A5>
__forceinline R vcall(void* o, int off, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5)
{ return ((R (__thiscall*)(void*, A1, A2, A3, A4, A5))(*(void***)o)[off / 4])(o, a1, a2, a3, a4, a5); }
namespace EA {
namespace Audio {
struct Vec3  { float x, y, z; };
}
}
namespace EA {
namespace Audio {
struct Mat33 { float m[9]; };
}
}
namespace EA {
namespace Audio {
struct Key { u32 instance, type, group; };
}
}
namespace EA {
namespace Audio {
class Command_s00a0_f350 {
public:
    u8* mCommandStart; u8* mCommandEnd; u8* mCommandPtr;
    u32 mCommandId; u32 mCommandSize; u32 mNumParameters;
    u32  Type();                                   // 0xfc7e50 (returns mCommandId)
    bool SetT1(int id, int* type, int* size);      // 0xa0fa50
    bool GetFloat(int id, float* out);             // 0xa0fa70
    bool GetUint32(int id, u32* out);              // 0xa0fab0
    const char* GetString8(int id);                // 0xa0fb60
    bool GetVoidPtr(int id, void** out);           // 0xa0fb90
    void* GetData(int id, void** outSize);         // 0xa0fbd0
    bool GetVector3(int id, float* out);           // 0xa0fc10
    bool GetMatrix33(int id, float* out);          // 0xa0fc60
};
}
}
namespace EA {
namespace Audio {
struct IVisualEffect {
    virtual void v000();
    virtual int Release();                                                      // +0x4
    virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024();
    virtual void v028(); virtual void v02c(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048();
    virtual bool GetKeys(u32 property, u32* count, Key** keys);                 // +0x4c
};
struct IStyle {
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void Start(u32 parameter, IVisualEffect* effect);                   // +0x18
    virtual void Stop(u32 parameter, IVisualEffect* effect);                    // +0x1c
};
}
}
struct AutoRefCount {
    void* p;
    AutoRefCount* AsPPTypeParam();                 // 0x00a16f40
};
namespace EA {
namespace Audio {
struct VisualEffectRef : ::AutoRefCount {
    VisualEffectRef() { p = 0; }
    ~VisualEffectRef() { if (p) get()->Release(); }
    IVisualEffect* get() const { return (IVisualEffect*)p; }
    IVisualEffect* operator->() const { return (IVisualEffect*)p; }
};
}
}
namespace EA {
namespace Audio {
struct ListNode { ListNode* next; ListNode* prev; };
}
}
namespace EA {
namespace Audio {
struct ISound_s00a2_c6c0 {
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014(); virtual void v018();
    virtual void Pause(bool pause, u32 mode, float time, bool fade);            // +0x1c
    virtual bool IsPlaying(int, int);                                           // +0x20
    virtual void v024(); virtual void v028(); virtual void v02c(); virtual void v030();
    virtual void Refresh();                                                     // +0x34
    virtual bool BelongsTo(u32 handle);                                         // +0x38
    virtual bool IsInGroup(u32 group);                                          // +0x3c
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void Finish(int mode, int);                                         // +0x80
};
struct SoundBase_s00a2_c6c0 : ISound_s00a2_c6c0 { u32 pad[3]; };
struct Sound_s00a2_c6c0 : SoundBase_s00a2_c6c0, ListNode {};
}
}
namespace EA {
namespace Audio {
static inline Sound_s00a2_c6c0* ToSound(ListNode* n) { return static_cast<Sound_s00a2_c6c0*>(n); }
struct SoundIter {
    Sound_s00a2_c6c0* p;
    SoundIter() : p(0) {}
    SoundIter(const SoundIter& x) : p(x.p) {}
    SoundIter& operator=(const SoundIter& x) { p = x.p; return *this; }
    Sound_s00a2_c6c0* operator->() const { return p; }
    bool operator!=(const SoundIter& x) const { return p != x.p; }
    SoundIter& operator++();
};
}
}
namespace EA {
namespace Audio {
struct SoundList {
    ListNode anchor;
    __declspec(noalias) SoundIter begin();                             // 0xa21c70
    __declspec(noalias) SoundIter end();                               // 0xa21c90
};
}
}
namespace EA {
namespace Audio {
}
}
namespace EA {
namespace Audio {
inline SoundIter& SoundIter::operator++() { p = static_cast<Sound_s00a2_c6c0*>(p->next); return *this; }
}
}
namespace EA {
namespace Audio {
struct HashNode { u32 key; struct IStyle* value; HashNode* next; };
}
}
namespace EA {
namespace Audio {
struct HashIter {
    HashNode* node; HashNode** bucket;
    HashIter() : node(0), bucket(0) {}
    explicit HashIter(HashNode** b) : node(*b), bucket(b) {}
};
}
}
namespace EA {
namespace Audio {
struct StyleTable {
    u32 pad0;
    HashNode** mpBucketArray;
    u32 mnBucketCount;
    HashIter find(const u32& key) const;           // 0x645ed0
    HashIter end() const { return HashIter(mpBucketArray + mnBucketCount); }
};
}
}
namespace EA {
namespace Audio {
struct UIntVector {
    u32* mpBegin; u32* mpEnd; u32* mpCapacity;
    __declspec(noalias) void DoInsertValue(u32* pos, const u32& v);    // 0x899480
};
}
}
namespace EA {
namespace Audio {
struct Lookup12 { u32 a, b, c; Lookup12() {} };
}
}
namespace EA {
namespace Audio {
struct LookupTable {
    Lookup12 Find(const u32& key);                 // 0xa27600
};
}
}
namespace EA {
namespace Audio {
struct ISystem_s00a2_c6c0 {
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void SetPaused(bool paused);                                        // +0x80
    virtual void v084(); virtual void v088(); virtual void v08c(); virtual void v090();
    virtual bool Play(u32 patch, u32 handle, int, const Vec3* position, int);   // +0x94
    virtual void Stop(u32 handle, bool fade);                                   // +0x98
    virtual void v09c();
    virtual void SetGain(u32 handle, float gain);                               // +0xa0
    virtual void SetPosition(u32 handle, float x, float y, float z);            // +0xa4
    virtual void SetData(u32 handle, u32 id, const void* data, u32 size);       // +0xa8
    virtual void SetParameter(u32 handle, u32 id, float value, bool immediate); // +0xac
    virtual void SetGlobalParameter(u32 id, float value, bool immediate);       // +0xb0
    virtual void v0b4(); virtual void v0b8(); virtual void v0bc(); virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0();
    virtual void v0d4();
    virtual void SetName(u32 handle, const char* name);                         // +0xd8
    virtual void v0dc();
    virtual void SetPitch(u32 handle, float pitch);                             // +0xe0
    virtual bool GetEffect(u32 id, ::AutoRefCount* effect);                     // +0xe4
    virtual void v0e8(); virtual void v0ec(); virtual void v0f0(); virtual void v0f4(); virtual void v0f8();
    virtual void SetGroupValue(u32 group, float value);                         // +0xfc
    virtual void v100();
    virtual void AddToGroup(u32 group, u32 handle);                             // +0x104
    virtual void v108();
    virtual void RemoveFromGroup(u32 group, u32 handle);                        // +0x10c
    virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void StopGroup(u32 group);                                          // +0x120
    virtual void v124();
    virtual void Post(u32 message, u32 handle, int, int, int);                  // +0x128
    virtual void v12c(); virtual void v130(); virtual void v134();
    virtual bool GetPropertyList(u32 instance, ::AutoRefCount* list, u32 group);// +0x138
    virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158();
    virtual void v15c(); virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178();
    virtual void v17c(); virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190();
    virtual void Preload(const Key* key, int, int);                             // +0x194
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0(); virtual void v1b4();
    virtual void v1b8();
    virtual void SetOwner(const u32* info);                                     // +0x1bc
    virtual void v1c0(); virtual void v1c4(); virtual void v1c8(); virtual void v1cc(); virtual void v1d0();
    virtual Sound_s00a2_c6c0* FindSound(u32 handle);                            // +0x1d4
    virtual void Attach(u32 handle, u32 id);                                    // +0x1d8
    virtual void Detach(u32 handle, u32 id);                                    // +0x1dc
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8();
    virtual void OnCommand(Command_s00a0_f350* cmd);                            // +0x1ec
    virtual void v1f0();
    virtual void StartGroup(u32 id, const void* data, u32 count, void* callback, void* context);// +0x1f4
    virtual void StartItem(u32 id, u32 item, u32 index, void* callback, void* context);// +0x1f8
    virtual void EndItem(u32 id);                                               // +0x1fc
    virtual bool Redirect(Command_s00a0_f350* cmd, u32 handle);                 // +0x200
};
struct System_s00a2_c6c0 : ISystem_s00a2_c6c0 {
    u32 pad0[(0x3fc - 4) / 4];
    u8  mbFlag3fc;                                 // +0x3fc
    u8  pad3fd[7];
    StyleTable mStyleTable;                        // +0x404
    u32 pad1[(0x13769c - 0x404 - sizeof(StyleTable)) / 4];
    UIntVector mUIntVector;                        // +0x13769c
    u32 pad2[(0x13795c - 0x13769c - sizeof(UIntVector)) / 4];
    LookupTable mLookup;                           // +0x13795c
    u32 pad3[(0x157438 - 0x13795c - sizeof(LookupTable)) / 4];
    SoundList mSounds;                             // +0x157438
    u32 pad4[(0x15b6d8 - 0x157438 - sizeof(SoundList)) / 4];
    Vec3  mListenerPos[2];                         // +0x15b6d8 (indexed by listener id)
    Mat33 mListenerMat[1];                         // +0x15b6f0 (indexed by listener id)
    u32 pad5[(0x15bbe4 - 0x15b6f0 - sizeof(Mat33)) / 4];
    Vec3 mVec15bbe4;                               // +0x15bbe4
    u8   mbHasVec15bbe4;                           // +0x15bbf0

    bool DoCommand(Command_s00a0_f350* cmd);  // 0x00a2c6c0 (EA::Audio::System::DoCommand)
};
}
}
// @ 0x00a2c6c0
namespace EA { namespace Audio {
bool System_s00a2_c6c0::DoCommand(Command_s00a0_f350* cmd)
{
    OnCommand(cmd);
    switch (cmd->Type()) {

    case 0x3475331: {
        u32 id, handle;
        cmd->GetUint32(0x3475381, &id);
        cmd->GetUint32(0x3475385, &handle);
        Vec3 pos;
        Vec3* ppos = 0;
        if (cmd->GetVector3(0x39e41ea, &pos.x))
            ppos = &pos;
        if (Play(id, handle, 0, ppos, 0))
            break;
        mLookup.Find(id);
        Stop(handle, true);
        return false;
    }

    case 0x407ab40: {
        u32 a, b;
        cmd->GetUint32(0x3475385, &a);
        cmd->GetUint32(0x34753a7, &b);
        Detach(a, b);
        break;
    }

    case 0x437419c: {
        u32 a = 0, b = 0, c = 0;
        cmd->GetUint32(0x43741f1, &a);
        cmd->GetUint32(0x43741ff, &b);
        cmd->GetUint32(0x43743cb, &c);
        if (a == 0 || b == 0 || c == 0)
            break;
        HashIter it = mStyleTable.find(b);
        if (it.node == mStyleTable.end().node)
            break;
        IStyle* style = it.node->value;
        VisualEffectRef ref;
        if (GetEffect(a, ref.AsPPTypeParam()))
            style->Start(c, ref.get());
        break;
    }

    case 0x43741d8: {
        u32 a = 0, b = 0, c = 0;
        cmd->GetUint32(0x43741f1, &a);
        cmd->GetUint32(0x43741ff, &b);
        cmd->GetUint32(0x43743cb, &c);
        if (a == 0 || b == 0 || c == 0)
            break;
        HashIter it = mStyleTable.find(b);
        if (it.node == mStyleTable.end().node)
            break;
        IStyle* style = it.node->value;
        VisualEffectRef ref;
        if (GetEffect(a, ref.AsPPTypeParam()))
            style->Stop(c, ref.get());
        break;
    }

    case 0x3475365: {
        u32 handle;
        if (!cmd->GetUint32(0x3475385, &handle))
            return false;
        if (!Redirect(cmd, handle))
            Post(0x3a129ee, handle, 0, 0, 0);
        break;
    }

    case 0x347537a: {
        u32 a, b, size;
        cmd->GetUint32(0x3475385, &a);
        cmd->GetUint32(0x34753a7, &b);
        void* data = cmd->GetData(0x34753b0, (void**)&size);
        SetData(a, b, data, size);
        break;
    }

    case 0x347536f: {
        u32 handle; float v;
        cmd->GetUint32(0x3475385, &handle);
        cmd->GetFloat(0x34753a4, &v);
        SetGain(handle, v);
        break;
    }

    case 0x4fe2220: {
        u32 a;
        cmd->GetUint32(0x4362049, &a);
        StopGroup(a);
        break;
    }

    case 0x7f43dd0:
        mbHasVec15bbe4 = 0;
        break;
    case 0x7f43dc0:
        cmd->GetVector3(0x39e41ea, &mVec15bbe4.x);
        mbHasVec15bbe4 = 1;
        break;

    case 0x399197f: {
        u32 handle;
        cmd->GetUint32(0x3475385, &handle);
        SetName(handle, cmd->GetString8(0x347537e));
        break;
    }

    case 0x7ead55c: {
        u32 a;
        if (cmd->GetUint32(0x4362049, &a)) {
            SoundIter first = mSounds.begin();
            SoundIter last = mSounds.end();
            for (Sound_s00a2_c6c0 *s = first.p, *end = last.p; s != end; s = static_cast<Sound_s00a2_c6c0*>(s->next)) {
                if (s->IsInGroup(a))
                    s->Finish(3, 0);
            }
        }
        break;
    }

    case 0x436201e: {
        u32 handle;
        u32 info[3] = { 0, 0, 0 };
        cmd->GetUint32(0x4362059, &info[1]);
        cmd->GetUint32(0x3475385, &info[0]);
        cmd->GetUint32(0x4362049, &info[2]);
        SetOwner(info);
        cmd->GetUint32(0x3475385, &handle);
        Sound_s00a2_c6c0* first = ToSound(mSounds.anchor.next);
        Sound_s00a2_c6c0* s = first;
        Sound_s00a2_c6c0* end = ToSound(&mSounds.anchor);
        for (; s != end; s = static_cast<Sound_s00a2_c6c0*>(s->next)) {
            if (s->BelongsTo(handle))
                s->Refresh();
        }
        break;
    }

    case 0x4503efa: {
        u32 a;
        cmd->GetUint32(0x4501144, &a);
        EndItem(a);
        break;
    }

    case 0x3475373: {
        u32 handle; float a, b, c;
        cmd->GetUint32(0x3475385, &handle);
        cmd->GetFloat(0x3475391, &a);
        cmd->GetFloat(0x3475395, &b);
        cmd->GetFloat(0x3475398, &c);
        SetPosition(handle, a, b, c);
        break;
    }

    case 0x3991984: {
        u32 handle; float v;
        cmd->GetUint32(0x3475385, &handle);
        cmd->GetFloat(0x34753aa, &v);
        SetPitch(handle, v);
        break;
    }

    case 0x3992099: {
        u32 listener = 0;
        Vec3 pos;
        Mat33 mat;
        cmd->GetUint32(0x490d2eb, &listener);
        cmd->GetVector3(0x3abafae, &pos.x);
        mListenerPos[listener] = pos;
        cmd->GetMatrix33(0x39e41fc, mat.m);
        mListenerMat[listener] = mat;
        break;
    }

    case 0x44f2b21: {
        u32 id, b;
        u32 c = 0, d = 1;
        cmd->GetUint32(0x3475385, &id);
        cmd->GetUint32(0x42c8c8b, &b);
        cmd->GetUint32(0x47fc2f4, &c);
        cmd->GetUint32(0x47fc2fa, &d);
        bool bB = b != 0;
        bool bD = d != 0;
        SoundIter first = mSounds.begin();
        SoundIter last = mSounds.end();
        for (Sound_s00a2_c6c0 *s = first.p, *end = last.p; s != end; s = static_cast<Sound_s00a2_c6c0*>(s->next)) {
            if (s->IsInGroup(id))
                s->Pause(bB, c, 2.0f, bD);
        }
        UIntVector& v = mUIntVector;
        for (u32 *p = mUIntVector.mpBegin, *last = mUIntVector.mpEnd; p != last; ++p) {
            if (*p == id) {
                if (b == 0) {
                    *p = last[-1];
                    --v.mpEnd;
                }
                return true;
            }
        }
        if (v.mpEnd < v.mpCapacity)
            ::new (v.mpEnd++) u32(id);
        else
            v.DoInsertValue(v.mpEnd, id);
        break;
    }

    case 0x566783b: {
        u32 a, e = 0;
        float f;
        cmd->GetUint32(0x34753a7, &a);
        if (cmd->SetT1(0x34753ad, 0, 0))
            cmd->GetUint32(0x34753ad, &e);
        cmd->GetFloat(0x34753aa, &f);
        SetGlobalParameter(a, f, e != 0);
        break;
    }

    case 0x435b26d:
        mbFlag3fc = 1;
        break;

    case 0x3475376: {
        u32 a, b, e = 0;
        float f;
        cmd->GetUint32(0x3475385, &a);
        cmd->GetUint32(0x34753a7, &b);
        if (cmd->SetT1(0x34753ad, 0, 0))
            cmd->GetUint32(0x34753ad, &e);
        cmd->GetFloat(0x34753aa, &f);
        SetParameter(a, b, f, e != 0);
        break;
    }

    case 0x3cdd1a9: {
        u32 a; float v;
        cmd->GetUint32(0x34753a7, &a);
        cmd->GetFloat(0x34753aa, &v);
        SetGroupValue(a, v);
        break;
    }

    case 0x45010e7: {
        u32 a, b, c;
        void* p = 0;
        void* q = 0;
        cmd->GetUint32(0x4501144, &a);
        cmd->GetUint32(0x4502374, &b);
        cmd->GetUint32(0x4597e49, &c);
        cmd->GetVoidPtr(0x45705b8, &p);
        cmd->GetVoidPtr(0x45706c7, &q);
        StartItem(a, c, b, p, q);
        break;
    }

    case 0x60c62f5: {
        u32 size;
        u32* ids = (u32*)cmd->GetData(0x60c631d, (void**)&size);
        if (ids) {
            const u32 numIds = size >> 2;
            for (u32 n = 0; n < numIds; ++n) {
                u32 id = *ids++;
VisualEffectRef ref;
                if (GetPropertyList(id, ref.AsPPTypeParam(), 0x21407ee)) {
                    u32 count;
                    Key* keys;
                    if (ref->GetKeys(0x701ed91e, &count, &keys)) {
                        for (u32 i = 0; i < count; ++i) {
                            Key k = *keys++;
                            k.type = 0x1a527db;
                            k.group = 0x21407ee;
                            Preload(&k, 0, 0);
                        }
                    }
                } else {
                    Key k;
                    k.instance = id;
                    k.type = 0x1a527db;
                    k.group = 0x21407ee;
                    Preload(&k, 0, 0);
                }
            }
        }
        break;
    }

    case 0x407ab38: {
        u32 a, b;
        cmd->GetUint32(0x3475385, &a);
        cmd->GetUint32(0x34753a7, &b);
        Attach(a, b);
        break;
    }

    case 0x44888b0: {
        u32 flag = 0;
        cmd->GetUint32(0x34753a0, &flag);
        SetPaused(flag != 0);
        break;
    }

    case 0x673a543: {
        u32 a, b;
        cmd->GetUint32(0x4362049, &a);
        cmd->GetUint32(0x3475385, &b);
        AddToGroup(a, b);
        break;
    }

    case 0x673a567: {
        u32 a, b;
        cmd->GetUint32(0x4362049, &a);
        cmd->GetUint32(0x3475385, &b);
        RemoveFromGroup(a, b);
        break;
    }

    case 0x42c8c77: {
        u32 a, b, c = 0, d = 1;
        cmd->GetUint32(0x3475385, &a);
        cmd->GetUint32(0x42c8c8b, &b);
        cmd->GetUint32(0x47fc2f4, &c);
        cmd->GetUint32(0x47fc2fa, &d);
        Sound_s00a2_c6c0* obj = FindSound(a);
        if (obj)
            obj->Pause(b != 0, c, -1.0f, d != 0);
        break;
    }

    case 0x4640907: {
        u32 a, size;
        u32 n = 0;
        void* p = 0;
        void* q = 0;
        cmd->GetUint32(0x4501144, &a);
        cmd->GetVoidPtr(0x45705b8, &p);
        cmd->GetVoidPtr(0x45706c7, &q);
        void* data = cmd->GetData(0x4501150, (void**)&size);
        if (data)
            n = size >> 2;
        StartGroup(a, data, n, p, q);
        break;
    }

    case 0x347536b:
    case 0x3a12a81: {
        u32 handle, flag;
        cmd->GetUint32(0x3475385, &handle);
        cmd->GetUint32(0x34753a0, &flag);
        Stop(handle, flag != 0);
        break;
    }

    case 0x44888b5: {
        SoundIter first = mSounds.begin();
        SoundIter last = mSounds.end();
        for (Sound_s00a2_c6c0 *s = first.p, *end = last.p; s != end; s = static_cast<Sound_s00a2_c6c0*>(s->next)) {
            if (s->IsPlaying(-1, 0))
                s->Finish(3, 0);
        }
        break;
    }

    }
    return true;
}
}}
