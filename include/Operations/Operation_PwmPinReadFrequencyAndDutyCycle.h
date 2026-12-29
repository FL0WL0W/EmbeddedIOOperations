#pragma once

#include "Operations/PwmPinRead.h"
#include <tuple>

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_PwmPinReadFrequencyAndDutyCycle : PwmPinRead<PwmService>
    {
        std::tuple<float, float> Execute()
        {
            float frequency;
            float dutyCycle;
            PwmService->ReadFrequencyAndDuty(this->Configuration().Pin, frequency, dutyCycle);
            return {frequency, dutyCycle};
        }
    };
}
