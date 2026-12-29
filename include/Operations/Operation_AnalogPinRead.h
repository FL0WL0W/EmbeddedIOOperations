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
        : OperationArchitecture::ConfiguredOperation<Operation_AnalogPinReadConfig>
    {
        static void Initialize(const void *data)
        {
            AnalogService->InitPin(static_cast<const Config *>(data)->Pin);
        }

        float Execute()
        {
            return AnalogService->Read(Configuration().Pin);
        }
    };
}
