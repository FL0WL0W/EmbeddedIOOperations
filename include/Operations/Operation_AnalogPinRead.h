#pragma once

#include "Operations/Binding.h"
#include "IAnalogService.h"

namespace EmbeddedIOOperations
{
    struct Operation_AnalogPinReadConfig
    {
        uint16_t Pin;
        uint8_t Flags;
        uint8_t Reserved;
    };

    template<EmbeddedIOServices::IAnalogService *const &AnalogService>
    struct Operation_AnalogPinRead
    {
        const Operation_AnalogPinReadConfig &_config;

        void Initialize()
        {
            AnalogService->InitPin(_config.Pin);
        }

        float Execute()
        {
            return AnalogService->Read(_config.Pin);
        }
    };
}
