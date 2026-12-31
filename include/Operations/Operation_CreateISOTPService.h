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
    struct Operation_CreateISOTPService
    {
        const Operation_CreateISOTPServiceConfig &_config;

        bool Initialize() const
        {
            using EmbeddedIOServices::ICommunicationService;
            if (Registry->TryGet<ICommunicationService>(_config.ServiceId)) return false;
            auto *service = CANService->GetISOTPService(_config.ListenId, _config.TransmitId, TimerService);
            return Registry->Register<ICommunicationService>(_config.ServiceId, service);
        }
    };
}
