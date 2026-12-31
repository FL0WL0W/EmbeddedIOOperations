#pragma once

#include "Operations/Binding.h"
#include "IDigitalService.h"

namespace EmbeddedIOOperations
{
    struct Operation_DigitalPinWriteConfig
    {
        uint16_t Pin;
        uint8_t Flags;
        uint8_t Reserved;
    };

    template<EmbeddedIOServices::IDigitalService *const &DigitalService>
    struct Operation_DigitalPinWrite
    {
        const Operation_DigitalPinWriteConfig &_config;

        static constexpr uint32_t Id = 20007;

        void Initialize()
        {
            const bool normalOn = _config.Flags & 1;
            const bool highZ = _config.Flags & 2;
            if (highZ && normalOn)
                DigitalService->InitPin(_config.Pin, EmbeddedIOServices::In);
            else
            {
                DigitalService->InitPin(_config.Pin, EmbeddedIOServices::Out);
                DigitalService->Write(_config.Pin, normalOn);
            }
        }

        void Execute(bool value)
        {
            const bool level = bool(_config.Flags & 1) != value;
            const bool highZ = _config.Flags & 2;
            if (highZ)
                DigitalService->InitPin(_config.Pin, level ? EmbeddedIOServices::In : EmbeddedIOServices::Out);
            if (!highZ || !level)
                DigitalService->Write(_config.Pin, level);
        }
    };
}
