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
    struct PwmPinRead
    {
        const PwmPinReadConfig &_config;

        void Initialize()
        {
            PwmService->InitInput(_config.Pin, _config.MinFrequency);
        }
    };
}
