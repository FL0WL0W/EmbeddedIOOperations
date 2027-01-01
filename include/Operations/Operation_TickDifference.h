#pragma once

#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    struct Operation_TickDifference
    {
        EmbeddedIOServices::tick_t Execute(EmbeddedIOServices::tick_t end, EmbeddedIOServices::tick_t start) const
        {
            return end - start;
        }
    };
}
