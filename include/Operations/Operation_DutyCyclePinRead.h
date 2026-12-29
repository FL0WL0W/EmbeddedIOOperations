#pragma once

#include "Operations/PwmPinRead.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_DutyCyclePinRead : PwmPinRead<PwmService>
    {
        float Execute()
        {
            return PwmService->ReadDuty(this->Configuration().Pin);
        }
    };
}
