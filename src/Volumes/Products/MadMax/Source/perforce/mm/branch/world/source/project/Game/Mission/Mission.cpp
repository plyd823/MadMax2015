#include "Mission.h"
#include "GameSystem/Online/OnlineManager.h"

#ifdef BATCH_GAME_826130353_18_50

// Sends a mission or objective event that carries no arguments
static inline __attribute__((always_inline)) void SendMissionEvent(uint32_t eventHash) {
    SEventID eventId(eventHash, 0);
    NEvent::CEventData eventData(0xffffffffff, nullptr, nullptr, nullptr, nullptr, nullptr);
    CAvaSingle<CEventSystem>::Instance->SendEvent(&eventId, 1, eventData);
}

void NMissionSystem::CMission::UnlockMsg() {
    SendMissionEvent(this->m_Data->m_MissionEvents[EVENT_TYPE_UNLOCK]);
}

void NMissionSystem::CMission::SetCompleted(bool completed) {
    this->m_Data->m_Completed = completed;
}

void NMissionSystem::CMission::SetActivated(bool activated) {
    this->m_Data->m_Activated = activated;
}

NMissionSystem::CMission::~CMission() {

}

const char* NMissionSystem::CMission::GetActiveObjectiveIdString() const {
    const SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;

    for(; objective != this->m_Data->m_Objectives.m_Data + this->m_Data->m_Objectives.m_Count; ++objective) {
        if(objective->m_Activated && !objective->m_Completed) {
            return objective->m_IDString;
        }
    }

    return nullptr;
}

uint32_t NMissionSystem::CMission::GetActiveObjectiveId() const {
    const SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;

    for(; objective != this->m_Data->m_Objectives.m_Data + this->m_Data->m_Objectives.m_Count; ++objective) {
        if(objective->m_Activated && !objective->m_Completed) {
            return objective->m_ID;
        }
    }

    return 0;
}

bool NMissionSystem::CMission::LoadResource() {
    if(this->m_Data->m_ResourceStatusFlags == 0) {
        if(this->m_Data->m_MissionLocationEvents.m_Count) {
            SendMissionEvent(this->m_Data->m_MissionLocationEvents.m_Data[EVENT_TYPE_LOCATION_LOAD]);
            this->m_Data->m_ResourceStatusFlags = 1;
            return true;
        }

        this->m_Data->m_ResourceStatusFlags = 2;
    }

    return false;
}

void NMissionSystem::CMission::UnloadResource() {
    if(this->m_Data->m_ResourceStatusFlags != 0) {
        if(this->m_Data->m_MissionLocationEvents.m_Count) {
            SendMissionEvent(this->m_Data->m_MissionLocationEvents.m_Data[EVENT_TYPE_LOCATION_UNLOAD]);
        }

        this->m_Data->m_ResourceStatusFlags = 0;
    }
}

void NMissionSystem::CMission::CreateAndSendEvent(NMissionSystem::EMissionEventType type) const {
    const uint32_t missionEvent = this->m_Data->m_MissionEvents[type];
    uint32_t globalEvent;

    switch(type) {
    case EVENT_TYPE_UNLOCKED:
    case EVENT_TYPE_ABORTED:
    case EVENT_TYPE_LOCKED:
        globalEvent = 0;
        break;
    case EVENT_TYPE_ACTIVATED:
        if(this->m_Data->m_MissionType == 0) {
            CAvaSingle<NMissionSystem::CMissionManager>::Instance->SetActiveMission(const_cast<CMission*>(this));
        }
        globalEvent = 0xc210d5f9;
        break;
    case EVENT_TYPE_COMPLETED:
        globalEvent = 0x12663de3;
        break;
    case EVENT_TYPE_FAILED:
        globalEvent = 0x3778a964;
        break;
    default:
        return;
    }

    if(missionEvent) {
        SendMissionEvent(missionEvent);
    }

    if(globalEvent) {
        SendMissionEvent(globalEvent);
    }

    if(this->m_Data->m_MissionType != 0 && type == EVENT_TYPE_COMPLETED) {
        SendMissionEvent(0xcf390317);
    }
}

bool NMissionSystem::CMission::Unlock() {

}

void NMissionSystem::CMission::Restart() {

}

void NMissionSystem::CMission::Reset() {

}

void NMissionSystem::CMission::DebugComplete() {

}

bool NMissionSystem::CMission::IsResourceLoaded() const {
    return this->m_Data->m_ResourceStatusFlags & 2;
}

void NMissionSystem::CMission::ForceSendObjectiveEvents() const {
    SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;

    for(; objective != this->m_Data->m_Objectives.m_Data + this->m_Data->m_Objectives.m_Count; ++objective) {
        if(objective->m_Activated && !objective->m_Completed) {
            objective->m_Activated = true;
            objective->m_Completed = false;
            SendMissionEvent(objective->m_EventHash[5]);
            SendMissionEvent(objective->m_EventHash[2]);
            return;
        }
    }
}

SMissionObjective* NMissionSystem::CMission::GetMissionObjective(const uint32_t id) const {
    SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;

    for(; objective != this->m_Data->m_Objectives.m_Data + this->m_Data->m_Objectives.m_Count; ++objective) {
        if(objective->m_ID == id) {
            return objective;
        }
    }

    return nullptr;
}

void NMissionSystem::CMission::SetLocked(bool locked) {
    this->m_Data->m_Locked = locked;
}

void NMissionSystem::CMission::CompleteActiveObjective() {
    SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;
    SMissionObjective* end = objective + this->m_Data->m_Objectives.m_Count;

    for(; objective != end; ++objective) {
        if(objective->m_Activated && !objective->m_Completed) {
            objective->m_Completed = true;
            objective->m_Activated = false;

            // Index 4 of the objective's event hashes
            SendMissionEvent(objective->m_EventHash[4]);
            return;
        }
    }
}

unsigned char NMissionSystem::CMission::GetStateFlags() const {
    return (this->m_Data->m_Locked != 0)
        | (this->m_Data->m_Activated ? 2 : 0)
        | (this->m_Data->m_Completed ? 4 : 0)
        | (this->m_Data->m_ParentEventReceived ? 8 : 0);
}

void NMissionSystem::CMission::SetStateFlags(const unsigned char flags) {
    this->m_Data->m_Activated = flags & 2;
    this->m_Data->m_Completed = flags & 4;
    this->m_Data->m_Locked = flags & 1;
    this->m_Data->m_ParentEventReceived = (flags & 8) != 0;
}

void NMissionSystem::CMission::Save(CSaveContainer&, int&) const {

}

void NMissionSystem::CMission::SendQuestData(Quest::QUEST_TYPE type, SMissionData* data) {
    Quest quest;
    quest.quest_name = data->m_IDString;
    quest.quest_id = data->m_ID;
    quest.quest_event_type = type;
    quest.quest_critical_path = data->m_MissionType == 0;

    SetupProgressionBaseData(&quest);
    CAvaSingle<NNetwork::COnlineManager>::Instance->AddMetricData(&quest);
}

bool NMissionSystem::CMission::Activate() {
    if(this->m_Data->m_Completed || this->m_Data->m_Locked) {
        return false;
    }

    // Only one main mission can be active
    if(this->m_Data->m_MissionType == 0 && CAvaSingle<NMissionSystem::CMissionManager>::Instance->m_ActiveMission) {
        return false;
    }

    bool activated = false;

    if(!this->m_Data->m_Activated) {
        this->m_Data->m_Activated = true;

        if(this->m_Data->m_Objectives.m_Count) {
            this->m_Data->m_Objectives.m_Data[0].m_Activated = true;
        }

        this->SendQuestData(static_cast<Quest::QUEST_TYPE>(0), this->m_Data);
        activated = true;
    }

    // Wait for the location to stream in before announcing the mission
    if(this->LoadResource()) {
        return activated;
    }

    if(this->m_Data->m_MissionType == 0) {
        CAvaSingle<NMissionSystem::CMissionManager>::Instance->SetActiveMission(this);
    }

    if(this->m_Data->m_MissionEvents[EVENT_TYPE_ACTIVATED]) {
        SendMissionEvent(this->m_Data->m_MissionEvents[EVENT_TYPE_ACTIVATED]);
    }

    SendMissionEvent(0xc210d5f9);
    this->ForceSendObjectiveEvents();
    return activated;
}

void NMissionSystem::CMission::Load(CSaveContainer const&, int&) {

}

bool NMissionSystem::CMission::Abort() {

}

void NMissionSystem::CMission::Fail() {

}

void NMissionSystem::CMission::SendQuestData(Quest::QUEST_TYPE type, SMissionObjective* objective, bool criticalPath) {
    Quest quest;
    quest.quest_name = objective->m_IDString;
    quest.quest_id = objective->m_ID;
    quest.quest_critical_path = criticalPath;
    quest.quest_event_type = type;

    SetupProgressionBaseData(&quest);
    CAvaSingle<NNetwork::COnlineManager>::Instance->AddMetricData(&quest);
}

bool NMissionSystem::CMission::DeactivateObjective(uint32_t index) {
    bool deactivated = false;

    // Walks backwards. With index 0 the unsigned condition never ends the loop;
    // the game's code has the same behaviour.
    for(uint32_t i = this->m_Data->m_Objectives.m_Count - 1; i >= index; --i) {
        SMissionObjective* objective = &this->m_Data->m_Objectives.m_Data[i];

        if(objective->m_Activated) {
            objective->m_Activated = false;
            objective->m_Completed = false;
            SendMissionEvent(objective->m_EventHash[3]);
            this->SendQuestData(static_cast<Quest::QUEST_TYPE>(3), &this->m_Data->m_Objectives.m_Data[i], this->m_Data->m_MissionType == 0);
            deactivated = true;
        }
    }

    if(index != 0) {
        --index;
    }

    if(deactivated) {
        SMissionObjective* previous = &this->m_Data->m_Objectives.m_Data[index];
        previous->m_Activated = true;
        previous->m_Completed = false;
        SendMissionEvent(previous->m_EventHash[5]);
        SendMissionEvent(previous->m_EventHash[2]);
        this->SendQuestData(static_cast<Quest::QUEST_TYPE>(0), &this->m_Data->m_Objectives.m_Data[index], this->m_Data->m_MissionType == 0);
        return this->m_Data->m_MissionType != 0;
    }

    return false;
}

void NMissionSystem::CMission::ActivateObjective(const uint32_t id) {
    SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;
    for(; objective != this->m_Data->m_Objectives.m_Data + this->m_Data->m_Objectives.m_Count; ++objective) {
        objective->m_Activated = true;
        // Objectives before the requested one count as done.
        // This if/else shape is what matches the game.
        if(objective->m_ID != id) {
            objective->m_Completed = true;
        } else {
            this->SendQuestData(static_cast<Quest::QUEST_TYPE>(0), objective, this->m_Data->m_MissionType == 0);
            break;
        }
    }
}

bool NMissionSystem::CMission::IsAchieved() const {
    if(this->m_Data->m_Completed) {
        return true;
    }

    const SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;

    for(; objective != this->m_Data->m_Objectives.m_Data + this->m_Data->m_Objectives.m_Count; ++objective) {
        if(objective->m_Completed && objective->m_GameProgression) {
            return true;
        }
    }

    return false;
}

void NMissionSystem::CMission::SendProgressionCompleteData() {
    CAvaSingle<NMissionSystem::CMissionManager>::Instance->UpdateStats(this->m_Data->m_MissionType);
}

static inline uint64_t FindRestartPointID(const SRestartPointCollection* points, const uint32_t nameId) {
    if(points) {
        for(uint32_t i = 0; i < points->m_RestartPoints.m_Count; ++i) {
            if(points->m_RestartPoints.m_Data[i].m_NameId == nameId) {
                return points->m_RestartPoints.m_Data[i].m_ID;
            }
        }
    }

    return 0;
}

bool NMissionSystem::CMission::Complete() {
    if(!this->m_Data->m_Activated) {
        return false;
    }

    this->m_Data->m_Completed = true;
    this->m_Data->m_Activated = false;

    this->UnloadResource();

    SMissionObjective* objective = this->m_Data->m_Objectives.m_Data;

    for(; objective != this->m_Data->m_Objectives.m_Data + this->m_Data->m_Objectives.m_Count; ++objective) {
        objective->m_Activated = false;
        objective->m_Completed = false;
    }

    this->m_Data->m_ParentEventReceived = false;

    NMissionSystem::CMissionManager* manager = CAvaSingle<NMissionSystem::CMissionManager>::Instance;

    if(this == manager->m_ActiveMission) {
        manager->m_ActiveMission = nullptr;
        manager->m_MainMissionStateChanged = true;
    }

    manager->SetRestartPointEnable(FindRestartPointID(manager->m_RestartPointCollection, this->m_Data->m_RestartPointNameID), true);

    if(manager->m_MissionsToEvaluateCount < 64) {
        manager->m_MissionsToEvaluate[manager->m_MissionsToEvaluateCount++] = this;
    }

    if(this->m_Data->m_MissionEvents[EVENT_TYPE_COMPLETED]) {
        SendMissionEvent(this->m_Data->m_MissionEvents[EVENT_TYPE_COMPLETED]);
    }

    SendMissionEvent(0x12663de3);

    if(this->m_Data->m_MissionType != 0) {
        SendMissionEvent(0xcf390317);
    }

    this->SendQuestData(static_cast<Quest::QUEST_TYPE>(4), this->m_Data);
    CAvaSingle<NMissionSystem::CMissionManager>::Instance->UpdateStats(this->m_Data->m_MissionType);
    return true;
}

bool NMissionSystem::CMission::CompleteObjective(uint32_t index) {
    SMissionObjective* objective = &this->m_Data->m_Objectives.m_Data[index];

    if(objective->m_Completed) {
        return false;
    }

    // Every earlier objective is marked as reached and done
    for(uint32_t i = 0; i < index; ++i) {
        this->m_Data->m_Objectives.m_Data[i].m_Activated = true;
        this->m_Data->m_Objectives.m_Data[i].m_Completed = true;
    }

    objective->m_Completed = true;
    objective->m_Activated = false;
    SendMissionEvent(objective->m_EventHash[4]);
    this->SendQuestData(static_cast<Quest::QUEST_TYPE>(1), objective, this->m_Data->m_MissionType == 0);

    if(objective->m_GameProgression) {
        CAvaSingle<NMissionSystem::CMissionManager>::Instance->UpdateStats(this->m_Data->m_MissionType);
    }

    ++index;

    if(index < this->m_Data->m_Objectives.m_Count) {
        SMissionObjective* next = &this->m_Data->m_Objectives.m_Data[index];
        next->m_Activated = true;
        next->m_Completed = false;
        SendMissionEvent(next->m_EventHash[5]);
        SendMissionEvent(next->m_EventHash[2]);
        return this->m_Data->m_MissionType != 0;
    }

    this->Complete();
    return false;
}

bool NMissionSystem::CMission::HandleObjectiveEvent(NEvent::CEventImpl const*, NEvent::CEventData const&) {

}

void NMissionSystem::CMission::HandleEvent(NEvent::CEventImpl const*, NEvent::CEventData const&) {

}

void NMissionSystem::CMission::CreateObjectives() {

}

void NMissionSystem::CMission::RegisterEvents() {

}

NMissionSystem::CMission::CMission(SMissionData*) {

}

#endif
