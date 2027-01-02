// SP::cSPSimulatorSpaceGame::FUN_00bfa660 (0x00bfa660, 2492 bytes): thiscall, ret 4.
// Target-city chooser for the space game: slot 0x458 (param 0) or 0x45c (param 1),
// each paired with a cSPTimer at +0x148 / +0x168.  Retail field offsets are used
// (the 2008 PDB layout differs).  Flags: /O2 /MD /Gy /EHsc /TP
#include "types.h"
#include "SP/cCivilization.h"
#include "SP/cPlanetModel.h"
#include "SP/GonzagoSystems.h"

typedef void* P;

// ---- callees (thiscall unless noted) ----------------------------------------
struct Key3 { int a, b, c; };
struct Ext {
    P        GetPlayerCivilization();                        // 0xb25fb0 (ret 0)
    P        GetGameDataVector(P a, P b, P c, P d, P e);     // 0xb21340 (ret 0x14)
    P        GetCurrentTerrainSphere();                      // 0xf67d90 (ret 0)
    int      FUN_00c75420();                                 // 0xc75420 (ret 0)
    P        GetCivilization();                              // 0xbd9bf0 (ret 0)
    int      GetVehicleSpecialty();                          // 0xbd81d0 (ret 0)
    int      FUN_00bd8210();                                 // 0xbd8210 (ret 0)
    int      FUN_00bd9b70();                                 // 0xbd9b70 (ret 0)
    float    FUN_00bd7d00();                                 // 0xbd7d00 (ret 0)
    P        FUN_00fa0e00();                                 // 0xfa0e00 (ret 0; position vector)
    bool     FUN_00be4000(P sim, bool flag);                  // 0xbe4000 (ret 8)
    bool     FUN_00bf0110(P city, int flag);                 // 0xbf0110 (ret 8)
    bool     FUN_00beff90(P pos, int flag);                  // 0xbeff90 (ret 8)
    int      GetContinent(P pos);                            // 0xb88590 cPlanetModel (ret 4)
    float    DistanceBetweenPoints(int a, int b);            // 0xb81470 cPlanetModel (ret 8)
    float    FUN_00bf5b90(P city);                           // 0xbf5b90 (ret 4)
    float    FUN_00b7e4d0();                                 // 0xb7e4d0 (ret 0)
    int      FUN_00d00a70(int a, int b, int c);              // 0xd00a70 RelationshipManager (ret 0xc)
    float    FUN_00d00a10(int a, int b, int c);              // 0xd00a10 RelationshipManager (ret 0xc)
    int      SpaceTelemetry_Add(int flag);                   // 0xbf2100 (ret 4)
    float    FUN_00bf2170(int a, int b);                     // 0xbf2170 (ret 8)
    bool     FUN_00bdb930(int a, int b);                     // 0xbdb930 (ret 8)
    void     FUN_00bddda0(int a, int b, Key3 key, bool flag); // 0xbddda0 (ret 0x18)
    P        FUN_00bf9700(P s);                              // 0xbf9700 (ret 4; this = this+0x6c)
    void     Restart();                                      // 0xbc3130 cSPTimer::Restart (ret 0)
    uint64_t GetElapsedTime();                               // 0xbc3190 cSPTimer::GetElapsedTime (ret 0)
    uint32_t RandomUint32Uniform(uint32_t n);                // 0xa68fb0 (ret 4)
};

// ---- free functions (cdecl) -------------------------------------------------
// NounManager: SP/GonzagoSystems.h                                           // 0xb3d300
// PlanetModel: SP/GonzagoSystems.h                                           // 0xb3d350
P   RelationshipManager();                                   // 0xb3d2c0
int GetCurrentGameMode();                                    // 0xb5b800
int FUN_00c9e6d0(int a, int b);                              // 0xc9e6d0
bool Vector3_NotEqual(const float* a, const float* b);        // 0x41dd30

extern float DAT_0168c514[3];                                // zero vector, 0x168c514..1c
extern char  g_RandomLCG[];                                  // 0x1601760
static const float kF_156f89c = 3.14159274f;               // 0x156f89c (pi, verified in binary)

// Vtable call helpers: [vptr + off] with the object as ECX.
template <class R> inline R VC0(void* o, int off) {
    return ((R(__thiscall*)(void*))((*(void***)o)[off / 4]))(o);
}
template <class R, class A> inline R VC1(void* o, int off, A a) {
    return ((R(__thiscall*)(void*, A))((*(void***)o)[off / 4]))(o, a);
}
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

static inline bool IsZeroVec(const float* v) {
    return v[0] == DAT_0168c514[0] && v[1] == DAT_0168c514[1] && v[2] == DAT_0168c514[2];
}

using SP::NounManager; using SP::PlanetModel;
// The retail tail of cCivilization is not where the generated header puts it (mExpansionBudget is at +0x4b0 in retail).
static inline float& CivExpansionBudget(SP::cCivilization* civ) { return FLD(float, civ, 0x4b0); }
static inline int CivField4d0(SP::cCivilization* civ) { return FLD(int, civ, 0x4d0); }
static inline int CivNumCities(const SP::cCivilization* civ) { return (int)civ->mCities.size(); }
#define Difficulty() ( ((Ext*)((Ext*)NounManager())->GetCurrentTerrainSphere())->FUN_00c75420())
static inline int RandomInt(int n) { return (int)((Ext*)g_RandomLCG)->RandomUint32Uniform(n); }
static inline bool CityIsDestroyed(SP::cCity* city) { return VC0<bool>(city, 0x2c); }

static inline int RelationLevel(unsigned int a, unsigned int b) { return ((Ext*)RelationshipManager())->FUN_00d00a70(a, b, 1); }

typedef eastl::vector<EA::AutoRefCount<SP::cCity>, eastl::sp_vector_allocator> CityVector;
struct CityList { bool mDirty; CityVector mNouns; };

inline SP::cCivilization* SP::cCivilization::GetNemesisCiv() { return mNemesisCiv; }

// @ 0x00bfa660
void SP::cCivilization::UpdateExpansionCity(SP::eVehiclePurpose purpose)
{
    if (mIsNeutral)
        return;
    SP::cCivilization* pPlayerCiv = (SP::cCivilization*)((Ext*)NounManager())->GetPlayerCivilization();
    if (pPlayerCiv)
    {
        if (!pPlayerCiv->mHasDeveloped)
            return;
        if (!mDiploAttackCity && Difficulty() <= 1 && CivNumCities(pPlayerCiv) < CivNumCities(this)
            && (Difficulty() <= 0 || CivField4d0(pPlayerCiv) < 2))
        {
            mMilitaryExpansionCity = 0;
            mBuildMilitaryUnitsTimer.Restart();
            mReligiousExpansionCity = 0;
            mBuildReligionUnitsTimer.Restart();
            return;
        }
    }

    bool bNeedNewCity = false;
    SP::cCity* pCurrent = (purpose == 0) ? mMilitaryExpansionCity.get() : mReligiousExpansionCity.get();
    if (pCurrent)
    {
        if (pCurrent->GetPoliticalID() == GetPoliticalID()
            || (RelationLevel(GetPoliticalID(), pCurrent->GetPoliticalID()) > 1
                && !pCurrent->GetCivilization()->mIsNeutral))
            bNeedNewCity = true;
    }
    if (mDiploAttackCity)
    {
        if (purpose == 0)
        {
            if (mMilitaryExpansionCity != mDiploAttackCity)
                bNeedNewCity = true;
        }
        else
        {
            if (mReligiousExpansionCity != mDiploAttackCity)
                bNeedNewCity = true;
        }
    }
    if (bNeedNewCity)
    {
        if (purpose == 0)
            mMilitaryExpansionCity = 0;
        else
            mReligiousExpansionCity = 0;
    }
    if (!bNeedNewCity)
    {
        if (purpose == 0)
        {
            if (mBuildMilitaryUnitsTimer.GetElapsedTime() <= 40000)
                return;
        }
        else
        {
            if (mBuildReligionUnitsTimer.GetElapsedTime() <= 50000)
                return;
        }
    }

    SP::cCity* pTarget = mDiploAttackCity;
    float bestScore = 0.0f;
    if (!pTarget)
    {
        P gv = ((Ext*)NounManager())->GetGameDataVector((P)0xcd7d10, (P)0xd3d420, (P)0xacdff0, (P)0xb1e500, (P)0x18c43e8);
        const CityVector& cities = ((CityList*)gv)->mNouns;
        int numCities = (int)cities.size();
        for (int i = 0; i < numCities; i++)
        {
            SP::cCity* pCity = cities[i];
            if (CityIsDestroyed(pCity))
                continue;
            if (pCity->GetCivilization() == this)
                continue;
            if (pCity->GetIsPlayerOwned())
            {
                if (!pPlayerCiv)
                    continue;
                if (Difficulty() <= 0 && CivNumCities(pPlayerCiv) <= CivNumCities(this))
                    continue;
            }
            if (RelationLevel(GetPoliticalID(), pCity->GetPoliticalID()) > 1
                && !pCity->GetCivilization()->mIsNeutral)
                continue;

            bool bReachable = false;
            if (mVehicleTechLevel >= 3)
                bReachable = true;
            if (mVehicleTechLevel >= 2 && ((Ext*)this)->FUN_00beff90(((Ext*)pCity)->FUN_00fa0e00(), purpose))
                bReachable = true;
            if ((mVehicleTechLevel >= 1 && ((Ext*)this)->FUN_00bf0110(pCity, purpose)) || bReachable)
            {
                if (!((Ext*)pCity)->FUN_00be4000(this, 1) && ((Ext*)pCity)->FUN_00be4000(this, 0))
                    continue;

                float score = (float)(RandomInt(50) + RandomInt(50) + 50);
                if (purpose == 0)
                    score += (10 - ((Ext*)pCity)->FUN_00bd9b70()) * 20.0f;
                else if (purpose == 1)
                    score += (100.0f - ((Ext*)pCity)->FUN_00bd7d00()) * 4.0f;
                score -= ((Ext*)RelationshipManager())->FUN_00d00a10(GetPoliticalID(), pCity->GetPoliticalID(), 1) * 10.0f;
                if (pCity->GetCivilization()->mIsNeutral)
                    score *= 10.0f;
                if (((Ext*)this)->FUN_00bf0110(pCity, purpose))
                    score *= 6.0f;
                if (Vector3_NotEqual((const float*)((Ext*)pCity)->FUN_00fa0e00(), DAT_0168c514))
                    score *= 4.0f;
                if (pCity->GetCivilization()->GetNemesisCiv() == this)
                    score *= 3.0f;
                const EA::AutoRefCount<SP::cCity>& current = (purpose == 0) ? mMilitaryExpansionCity : mReligiousExpansionCity;
                if (pCity == current)
                    score *= 2.0f;
                float distance = ((Ext*)this)->FUN_00bf5b90(pCity);
                score = (2.0f - distance / (((Ext*)PlanetModel())->FUN_00b7e4d0() * kF_156f89c)) * score * 8.0f;
                if (Difficulty() <= 0 && !pCity->GetCivilization()->mIsPlayerOwned)
                    score *= 16.0f;
                if (score > bestScore)
                {
                    pTarget = pCity;
                    bestScore = score;
                }
            }
        }
    }

    if (pTarget)
    {
        SP::cCity* pSource = 0;
        float bestSourceScore = 0.0f;
        int numOwnCities = CivNumCities(this);
        for (int i = 0; i < numOwnCities; i++)
        {
            SP::cCity* pCity = mCities[i];
            if (CityIsDestroyed(pCity))
                continue;
            if (pCity->GetVehicleSpecialty() != purpose)
                continue;
            bool bReachable = false;
            if (mVehicleTechLevel >= 3)
                bReachable = true;
            if (mVehicleTechLevel >= 2 && !IsZeroVec((const float*)((Ext*)pCity)->FUN_00fa0e00())
                && !IsZeroVec((const float*)((Ext*)pTarget)->FUN_00fa0e00())
                && ((Ext*)PlanetModel())->GetContinent(((Ext*)pCity)->FUN_00fa0e00())
                   == ((Ext*)PlanetModel())->GetContinent(((Ext*)pTarget)->FUN_00fa0e00()))
                bReachable = true;
            if ((mVehicleTechLevel >= 1 && ((Ext*)pCity)->FUN_00bd8210() == ((Ext*)pTarget)->FUN_00bd8210()) || bReachable)
            {
                float distance = PlanetModel()->DistanceBetweenPoints(
                    pCity->GetPosition(), pTarget->GetPosition());
                float score = (2.0f - distance / (((Ext*)PlanetModel())->FUN_00b7e4d0() * kF_156f89c)) * 100.0f;
                if (score > bestSourceScore)
                {
                    pSource = pCity;
                    bestSourceScore = score;
                }
            }
        }

        if (pSource)
        {
            int locomotion = -1;
            if (mVehicleTechLevel >= 3)
                locomotion = 2;
            else if (mVehicleTechLevel >= 2 && !IsZeroVec((const float*)((Ext*)pSource)->FUN_00fa0e00())
                     && !IsZeroVec((const float*)((Ext*)pTarget)->FUN_00fa0e00())
                     && ((Ext*)PlanetModel())->GetContinent(((Ext*)pSource)->FUN_00fa0e00())
                        == ((Ext*)PlanetModel())->GetContinent(((Ext*)pTarget)->FUN_00fa0e00()))
                locomotion = 1;
            else if (mVehicleTechLevel >= 1 && ((Ext*)pSource)->FUN_00bd8210() == ((Ext*)pTarget)->FUN_00bd8210())
                locomotion = 0;

            if (locomotion != -1 && ((Ext*)pSource)->FUN_00bdb930(purpose, locomotion))
            {
                float cost = ((Ext*)this)->FUN_00bf2170(purpose, locomotion);
                while (CivExpansionBudget(this) >= cost)
                {
                    if (((Ext*)this)->SpaceTelemetry_Add(purpose) <= 0)
                        break;
                    P key = ((Ext*)&mCultureSet)->FUN_00bf9700((P)FUN_00c9e6d0(purpose, locomotion));
                    ((Ext*)pSource)->FUN_00bddda0(purpose, locomotion, *(Key3*)key, GetCurrentGameMode() == 0x1654c05);
                    CivExpansionBudget(this) -= cost;
                }
            }
        }
    }

    if (purpose == 0)
    {
        mMilitaryExpansionCity = pTarget;
        mBuildMilitaryUnitsTimer.Restart();
    }
    else
    {
        mReligiousExpansionCity = pTarget;
        mBuildReligionUnitsTimer.Restart();
    }
}
