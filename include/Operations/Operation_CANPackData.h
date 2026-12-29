#pragma once

#include "Operations/Binding.h"
#include "ICANService.h"

namespace EmbeddedIOOperations
{
    struct Operation_CANPackDataConfig
    {
        struct Field
        {
            float Multiplier;
            float Adder;
            uint8_t BitLocation;
            uint8_t BitLength;
            bool CastToBool : 1;
            uint8_t Reserved;
        };

        EmbeddedIOServices::CANData_t Base;
        uint8_t Count;
        uint8_t Reserved[3];

        const Field *Fields() const { return reinterpret_cast<const Field *>(this + 1); }
    };

    struct Operation_CANPackData : OperationArchitecture::ConfiguredOperation<Operation_CANPackDataConfig>
    {
        using Field = Config::Field;

        static constexpr size_t Slots = 0; // dynamic arity
        static int Check(const void *data, size_t bytes)
        {
            if (bytes < sizeof(Config)) return -1;
            const auto &c = *static_cast<const Config *>(data);
            if (bytes != sizeof(Config) + c.Count * sizeof(Field)) return -1;
            for (size_t i = 0; i < c.Count; ++i)
            {
                const auto &field = c.Fields()[i];
                if (!field.BitLength || field.BitLocation + field.BitLength > 64) return -1;
                if (!field.CastToBool && field.Multiplier == 0) return -1;
            }
            return c.Count + 1;
        }
        void ExecuteFrame(OperationArchitecture::Variable **variables);
    };
}
