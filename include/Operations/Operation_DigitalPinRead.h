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
        static void Initialize(const void *data)
        {
            DigitalService->InitPin(static_cast<const Config *>(data)->Pin, EmbeddedIOServices::In);
        }

        bool Execute()
        {
            const auto &pin = Configuration();
            return DigitalService->Read(pin.Pin) != bool(pin.Flags);
        }
    };
}
