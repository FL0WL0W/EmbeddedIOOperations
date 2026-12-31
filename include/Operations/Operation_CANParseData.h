#pragma once

#include "Operations/Binding.h"
#include "ICANService.h"

namespace EmbeddedIOOperations
{
    struct Operation_CANParseDataConfig
    {
        struct Field
        {
            float Multiplier;
            float Adder;
            uint8_t BitLocation;
            uint8_t BitLength;
            bool CastToBool : 1;
            bool CastToInt : 1;
            uint8_t Reserved;
        };

        uint8_t Count;
        uint8_t Reserved[3];

        const Field *Fields() const { return OperationArchitecture::Data<Field>(this); }

        bool Validate(size_t size) const
        {
            if (size != sizeof(*this) + Count * sizeof(Field)) return false;
            for (size_t i = 0; i < Count; ++i)
            {
                const auto &field = Fields()[i];
                if (!field.BitLength || field.BitLocation + field.BitLength > 64) return false;
            }
            return true;
        }
    };

    struct Operation_CANParseData
    {
        const Operation_CANParseDataConfig &_config;

        using Field = Operation_CANParseDataConfig::Field;

        OperationArchitecture::OperationSignature OperationSignature() const
        {
            return {_config.Count, 1};
        }

        void Execute(OperationArchitecture::Variable **variables);
    };
}
