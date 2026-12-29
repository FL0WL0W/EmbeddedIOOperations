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
    struct Operation_AnalogPinRead : OperationArchitecture::ConfiguredOperation<Operation_AnalogPinReadConfig>
    {
        void Initialize()
        {
            AnalogService->InitPin(Configuration().Pin);
        }

        float Execute()
        {
            return AnalogService->Read(Configuration().Pin);
        }
    };
}
