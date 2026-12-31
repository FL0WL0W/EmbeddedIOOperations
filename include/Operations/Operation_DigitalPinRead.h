#pragma once

#include "Operations/Binding.h"
#include "IDigitalService.h"

namespace EmbeddedIOOperations
{
    struct Operation_DigitalPinReadConfig
    {
        uint16_t Pin;
        uint8_t Flags;
        uint8_t Reserved;
    };

    template<EmbeddedIOServices::IDigitalService *const &DigitalService>
    struct Operation_DigitalPinRead
    {
        const Operation_DigitalPinReadConfig &_config;

        void Initialize()
        {
            DigitalService->InitPin(_config.Pin, EmbeddedIOServices::In);
        }

        bool Execute()
        {
            return DigitalService->Read(_config.Pin) != bool(_config.Flags);
        }
    };
}
