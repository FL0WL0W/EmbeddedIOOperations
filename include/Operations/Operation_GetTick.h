#pragma once

#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::ITimerService *const &TimerService>
    struct Operation_GetTick
    {
        EmbeddedIOServices::tick_t Execute()
        {
            return TimerService->GetTick();
        }
    };
}
