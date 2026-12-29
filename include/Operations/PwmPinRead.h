#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    struct PwmPinReadConfig
    {
        uint16_t Pin;
        uint16_t MinFrequency;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct PwmPinRead : OperationArchitecture::ConfiguredOperation<PwmPinReadConfig>
    {
        void Initialize()
        {
            const auto &config = Configuration();
            PwmService->InitInput(config.Pin, config.MinFrequency);
        }
    };
}
