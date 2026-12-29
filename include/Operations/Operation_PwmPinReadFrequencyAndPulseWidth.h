#pragma once

#include "Operations/PwmPinRead.h"
#include <tuple>

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_PwmPinReadFrequencyAndPulseWidth : PwmPinRead<PwmService>
    {
        std::tuple<float, float> Execute()
        {
            float frequency;
            float pulseWidth;
            PwmService->ReadFrequencyAndPulseWidth(this->Configuration().Pin, frequency, pulseWidth);
            return {frequency, pulseWidth};
        }
    };
}
