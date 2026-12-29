#pragma once

#include "Operations/Binding.h"
#include "ICANService.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::ICANService *const &CANService>
    struct Operation_CANWriteData
        : OperationArchitecture::ConfiguredOperation<EmbeddedIOServices::CANIdentifier_t>
    {
        void Execute(EmbeddedIOServices::CANData_t data)
        {
            CANService->Send(Configuration(), data, 8);
        }
    };
}
