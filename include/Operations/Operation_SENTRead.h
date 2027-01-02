#pragma once

#include "ISENTService.h"
#include <tuple>

namespace EmbeddedIOOperations
{
    struct Operation_SENTReadConfig
    {
        uint16_t Pin;
        uint16_t TickNanoseconds;
        uint8_t DataNibbles;
        uint8_t LegacyCRC;

        bool Validate() const
        {
            return TickNanoseconds >= 3000 && DataNibbles >= 1 && DataNibbles <= 6 && LegacyCRC <= 1;
        }
    };

    template<EmbeddedIOServices::ISENTService *const &SENTService>
    struct Operation_SENTRead
    {
        const Operation_SENTReadConfig &_config;

        bool Initialize()
        {
            return SENTService->InitSENT(_config.Pin, _config.TickNanoseconds, _config.DataNibbles, _config.LegacyCRC);
        }

        std::tuple<uint32_t, uint8_t, bool> Execute()
        {
            const auto value = SENTService->ReadSENT(_config.Pin);
            return {value.Data, value.Status, value.Valid};
        }
    };
}
