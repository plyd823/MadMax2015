#ifndef PROJECT_GAME_UPGRADEABLE_VALUES_MANAGER_H
#define PROJECT_GAME_UPGRADEABLE_VALUES_MANAGER_H

#include "AvaCore/Misc/Singleton.h"
#include "AvaCore/Types/HashString.h"

// Only what callers need; the full layout is not reconstructed yet
class CUpgradeableValuesManager : public CAvaSingle<CUpgradeableValuesManager> {
    public:
    float GetFloat(CHashString name);
};

#endif
