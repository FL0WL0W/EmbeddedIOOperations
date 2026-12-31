#pragma once

#include "Operations/Binding.h"
#include "ICANService.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::ICANService *const &CANService>
    struct Operation_CANWriteData
    {
        const EmbeddedIOServices::CANIdentifier_t &_config;

        void Execute(EmbeddedIOServices::CANData_t data)
        {
            CANService->Send(_config, data, 8);
        }
    };
}
