#pragma once

#include "Operations/PwmPinRead.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_FrequencyPinRead : PwmPinRead<PwmService>
    {
        float Execute()
        {
            return PwmService->ReadFrequency(this->Configuration().Pin);
        }
    };
}
