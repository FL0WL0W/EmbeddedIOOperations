#pragma once

#include "ICANService.h"
#include "Operations/Binding.h"
#include "ServiceRegistry.h"

namespace EmbeddedIOOperations
{
    struct Operation_CreateISOTPServiceConfig
    {
        uint32_t ServiceId;
        EmbeddedIOServices::CANIdentifier_t ListenId;
        EmbeddedIOServices::CANIdentifier_t TransmitId;
    };

    template<EmbeddedIOServices::ICANService *const &CANService,
             EmbeddedIOServices::ITimerService *const &TimerService,
             ServiceRegistry *const &Registry>
    struct Operation_CreateISOTPService : OperationArchitecture::ConfiguredOperation<Operation_CreateISOTPServiceConfig>
    {
        bool Initialize() const
        {
            using EmbeddedIOServices::ICommunicationService;
            const auto &config = Configuration();
            if (Registry->TryGet<ICommunicationService>(config.ServiceId)) return false;
            auto *service = CANService->GetISOTPService(config.ListenId, config.TransmitId, TimerService);
            return Registry->Register<ICommunicationService>(config.ServiceId, service);
        }
    };
}
