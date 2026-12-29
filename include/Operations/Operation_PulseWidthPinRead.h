#pragma once

#include "Operations/PwmPinRead.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_PulseWidthPinRead : PwmPinRead<PwmService>
    {
        float Execute()
        {
            return PwmService->ReadPulseWidth(this->Configuration().Pin);
        }
    };
}
