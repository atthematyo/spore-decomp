// EA::Swarm::cMaterialDescription -- hand-written from the dev PDB: a material that effects share.  Retail confirms
// mMaterialID (cEffectsParser::ResourceIDFromName, 0x00a6ec40, returns it); the members after it are the dev build's.
#ifndef GAME_EA_SWARM_CMATERIALDESCRIPTION_H
#define GAME_EA_SWARM_CMATERIALDESCRIPTION_H
#include "game/types.h"
#include "EA/Swarm/cDescription.h"
#include "eastl/vector.h"

namespace EA {
namespace Swarm {

struct cMaterialDescription : public cDescription {
  // One shader parameter, 0x18 bytes (retail: SP::cEffectsResources::AddMaterial, 0x006f2710, steps mParams by 0x18 and
  // reads +0x00 as a 64-bit id, +0x08 as a float, a float pointer or a 64-bit resource id, +0x10 as a signed 16-bit
  // count and +0x12 as a byte).  Member names are made up.
  struct cParam {
    uint64_t mParamID;             // +0x00
    union {
      uint64_t mResourceID;        // +0x08
      float mFloat;
      const float* mpFloats;
    };
    int16_t mCount;                // +0x10
    uint8_t mType;                 // +0x12
  };

  uint64_t mMaterialID;                                        // +0x08
  uint64_t mShaderID;                                          // +0x10?
  eastl::vector<cParam, eastl::sp_vector_allocator> mParams;   // +0x18?
};

}  // namespace Swarm
}  // namespace EA

#endif
