#ifndef PROJECT_GAME_LOOT_BAG_H
#define PROJECT_GAME_LOOT_BAG_H

#include <cstdint>
#include <vector>

#include "AvaCore/Math/Matrix.h"
#include "Base/Misc/Event.h"
#include "GameSystem/GameObject/GameObject.h"
#include "GameSystem/SaveSystem/SaveContext.h"

class CLootBag : public CGameObject, public NEvent::CEventHandler {
    public:
    CMatrix4f m_WorldMatrix;                                                  // 0x0D8
    CSaveInfo m_SaveInfo;                                                     // 0x118
    NEvent::CReceiveEvent<void,void,void,void,void> m_CheckLootEvent;         // 0x128
    NEvent::CReceiveEvent<void,void,void,void,void> m_CollectLootEvent;
    NEvent::CReceiveEvent<void,void,void,void,void> m_EnableEvent;
    NEvent::CReceiveEvent<void,void,void,void,void> m_DisableEvent;
    NEvent::CSendEvent<void,void,void,void,void> m_HasLootEvent;              // 0x148
    NEvent::CSendEvent<void,void,void,void,void> m_HasZeroLootEvent;
    NEvent::CSendEvent<void,void,void,void,void> m_IsEmptyEvent;
    NEvent::CSendEvent<void,void,void,void,void> m_ExtraItemCollectedEvent;
    uint32_t m_TotalItemCount;                                                // 0x168
    uint32_t m_DefaultLootItems[4];                                           // 0x16C
    float m_SlotMultiplier[4];                                                // 0x17C
    bool m_Enabled;                                                           // 0x18C
    bool m_DynamicContent;
    bool m_HasBeenGenerated;
    bool m_HasScrap;
    bool m_BonusCollected;
    SObjectID m_EconomyResourceId;                                            // offset unconfirmed

    static float m_BonusPointsAccumulated;

    CLootBag();
    virtual ~CLootBag();
    virtual CSaveInfo* GetSaveInfo();
    virtual bool HasLocalTransform();
    virtual CGameObject::EUpdateType GetRequiredUpdates();
    virtual bool CheckHasLoot() const;
    virtual const CMatrix4f& GetLocalTransform();
    virtual bool GetTransform(CMatrix4f* outMatrix);
    virtual void SetTransform(const CMatrix4f& inMatrix);
    virtual static_string GetKlassName() const;
    virtual void SetLocalTransform(const CMatrix4f& mat);
    virtual void Save(CSaveContext& ctx);
    virtual void Load(const CSaveContext& ctx);
    virtual void PostInit();
    virtual int GetTotalDefaultQuantity() const;
    virtual void CalculateBonusLootPoints(float f);
    virtual bool GenerateLootUsingDefaultValues(std::vector<unsigned int>& items);
    virtual void GetQuantityValues(CHashString const& hash, unsigned int& a, unsigned int& b);
    virtual void CalculateWeightValuesForAmmoTypes(std::vector<float>& a, std::vector<float>& b);
    virtual void AddToPlayerInventory(CHashString const& hash, int count);
    virtual void CollectBonusItemsIfAny();
    virtual void CollectLoot(std::vector<unsigned int> const& items);
    virtual bool GenerateLootDynamically(std::vector<unsigned int>& items);
    virtual bool GenerateLoot(std::vector<unsigned int>& items);
    virtual void HandleEvent(NEvent::CEventImpl const*, NEvent::CEventData const&);
    virtual void SetProperties(CRuntimeContainer const&, SGameObjectSetPropertiesContext*);

    protected:
    bool CheckHasInventorySpace();
};

#endif
