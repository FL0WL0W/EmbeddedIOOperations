#pragma once

#include "Operations/PwmPinRead.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_PwmPinReadPeriod : PwmPinRead<PwmService>
    {
        float Execute()
        {
            return PwmService->ReadPeriod(this->Configuration().Pin);
        }
    };
}
