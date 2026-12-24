#ifdef BATCH_GAME_826130353_15_50

#include <cstdint>

#include "ALib/Hash.h"
#include "Game/GameObject/LootBag.h"
#include "Game/Upgrades/UpgradeableValuesManager.h"

CSaveInfo* CLootBag::GetSaveInfo()
{
    return &this->m_SaveInfo;
}


bool CLootBag::HasLocalTransform()
{
    return false;
}

CGameObject::EUpdateType CLootBag::GetRequiredUpdates()
{
    return UpdateTypeNone;
}

bool CLootBag::CheckHasLoot() const
{
    return this->m_TotalItemCount != 0;
}

const CMatrix4f& CLootBag::GetLocalTransform()
{
    return CMatrix4f::IDENTITY;
}

bool CLootBag::GetTransform(CMatrix4f* outMatrix) 
{
    *outMatrix = this->m_WorldMatrix;
    return true;
};

void CLootBag::SetTransform(const CMatrix4f& inMatrix)
{
    this->m_WorldMatrix = inMatrix;
    return;
}

static_string CLootBag::GetKlassName() const
{
    return "CLootBag";
}

void CLootBag::SetLocalTransform(const CMatrix4f& mat)
{
    return;
}

void CLootBag::Save(CSaveContext& ctx)
{
    unsigned long long objectID = CGameObject::GetObjectID();
    void* buff = ctx.m_DataHandler.AllocateRAWData(objectID, sizeof(std::uint32_t));

    *static_cast<std::uint32_t*>(buff) = this->m_TotalItemCount;
}

void CLootBag::Load(const CSaveContext& ctx)
{
    unsigned long long objectID = CGameObject::GetObjectID();
    const std::uint32_t* buff = static_cast<const std::uint32_t*>(ctx.m_DataHandler.GetAllocatedRAWDataPtr(objectID));

    if(buff) {
        this->m_TotalItemCount = *buff;
    }
}

void CLootBag::PostInit()
{
    CGameObject::PostInit();

    if(this->m_TotalItemCount == 0) {
        this->m_HasZeroLootEvent.Send();
    } else {
        this->m_HasLootEvent.Send();
    }
}


CLootBag::CLootBag() : CGameObject(), NEvent::CEventHandler()
{
    this->m_TotalItemCount = 0;

    this->m_DefaultLootItems[0] = 0;
    this->m_DefaultLootItems[1] = 0;
    this->m_DefaultLootItems[2] = 0;
    this->m_DefaultLootItems[3] = 0;

    this->m_Enabled = true;
    this->m_DynamicContent = false;
    this->m_HasBeenGenerated = false;
    this->m_HasScrap = false;
    this->m_BonusCollected = false;
}

CLootBag::~CLootBag()
{
    
}

int CLootBag::GetTotalDefaultQuantity() const
{
    // The per-element casts keep the game's load order under GCC 4.8
    return (int)this->m_DefaultLootItems[0] + (int)this->m_DefaultLootItems[1] +
        (int)this->m_DefaultLootItems[2] + (int)this->m_DefaultLootItems[3];
}

void CLootBag::CalculateBonusLootPoints(float f)
{

}

bool CLootBag::GenerateLootUsingDefaultValues(std::vector<unsigned int>& dummy)
{

}

bool CLootBag::CheckHasInventorySpace() 
{
    // int totalSpace = 0;
    // CHashString* pHash = item_name_hash;

    // do
    // {
    //     unsigned int max_quantity;
    //     unsigned int cur_quantity;
    //     GetQuantityValues(*pHash, max_quantity, cur_quantity);
    //     int num = 0;

    //     if(cur_quantity < max_quantity)
    //     {
    //         num = max_quantity - cur_quantity;
    //     }
    //     totalSpace += num;
    //     pHash++;
    // } while (pHash != (CHashString*)OBJECT_IDS_KEY);

    // return totalSpace != 0;
}

void CLootBag::CalculateWeightValuesForAmmoTypes(std::vector<float>& a, std::vector<float>& b)
{
    if(this->m_BonusCollected != false)
    {
        return;
    }

    CHashString ammo_hash(HashString("ammo_collector"));

    float f = CAvaSingle<CUpgradeableValuesManager>::Instance->GetFloat(ammo_hash);
    this->m_BonusPointsAccumulated = (f - 1.0) * b[0] + m_BonusPointsAccumulated;

    return;
}

void CLootBag::CollectBonusItemsIfAny()
{

}

void CLootBag::CollectLoot(std::vector<unsigned int> const& a)
{

}

bool CLootBag::GenerateLootDynamically(std::vector<unsigned int>& a)
{
    return false;
}

bool CLootBag::GenerateLoot(std::vector<unsigned int>& loot)
{
    bool hasLoot = false;
    uint32_t* pData = loot.data();

    if(this->m_DynamicContent)
    {
        hasLoot = GenerateLootDynamically(loot);
    } 
    else 
    {
        pData[0] = this->m_DefaultLootItems[0];
        pData[1] = this->m_DefaultLootItems[1];
        pData[2] = this->m_DefaultLootItems[2];
        pData[3] = this->m_DefaultLootItems[3];

        if (pData[0] != 0 || pData[1] != 0 || pData[2] != 0 || pData[3] != 0)
        {
            hasLoot = true;
        }
    }

    if(hasLoot)
    {
        if(!this->m_BonusCollected)
        {
            uint32_t itemCount = this->m_TotalItemCount;

            CHashString ammo_hash(HashString("ammo_collector"));

            CUpgradeableValuesManager* pMgr = CAvaSingle<CUpgradeableValuesManager>::Instance;
            float f = pMgr->GetFloat(ammo_hash);

            float total = static_cast<float>(itemCount) * (f - 1.0f);

            this->m_BonusPointsAccumulated = total;
        }
    }
    
    this->m_HasBeenGenerated = true;
    return hasLoot;
}

void CLootBag::HandleEvent(NEvent::CEventImpl const*, NEvent::CEventData const&)
{

}

void CLootBag::SetProperties(CRuntimeContainer const&, SGameObjectSetPropertiesContext*)
{

}

#endif
