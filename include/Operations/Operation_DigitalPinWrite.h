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
        : OperationArchitecture::ConfiguredOperation<Operation_DigitalPinWriteConfig>
    {
        static constexpr uint32_t Id = 20007;

        void Initialize()
        {
            const auto &pin = Configuration();
            const bool normalOn = pin.Flags & 1;
            const bool highZ = pin.Flags & 2;
            if (highZ && normalOn)
                DigitalService->InitPin(pin.Pin, EmbeddedIOServices::In);
            else
            {
                DigitalService->InitPin(pin.Pin, EmbeddedIOServices::Out);
                DigitalService->Write(pin.Pin, normalOn);
            }
        }

        void Execute(bool value)
        {
            const auto &pin = Configuration();
            const bool level = bool(pin.Flags & 1) != value;
            const bool highZ = pin.Flags & 2;
            if (highZ)
                DigitalService->InitPin(pin.Pin, level ? EmbeddedIOServices::In : EmbeddedIOServices::Out);
            if (!highZ || !level)
                DigitalService->Write(pin.Pin, level);
        }
    };
}
