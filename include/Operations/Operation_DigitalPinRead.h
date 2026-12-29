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
        : OperationArchitecture::ConfiguredOperation<Operation_DigitalPinReadConfig>
    {
        void Initialize()
        {
            DigitalService->InitPin(Configuration().Pin, EmbeddedIOServices::In);
        }

        bool Execute()
        {
            const auto &pin = Configuration();
            return DigitalService->Read(pin.Pin) != bool(pin.Flags);
        }
    };
}
