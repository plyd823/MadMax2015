#ifndef COMPONENT_ONLINE_MANAGER_H
#define COMPONENT_ONLINE_MANAGER_H

#include "Base/Misc/Event.h"
#include "AvaCore/Misc/Singleton.h"
#include "GameSystem/Online/IEventData.h"

namespace NNetwork {
    class COnlineManager : public CAvaSingle<NNetwork::COnlineManager>, public NEvent::CEventHandler {
        public:
        void AddMetricData(NMetricsEvent::IEventData*);
    };
};

#endif