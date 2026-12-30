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

        bool Valid(size_t bytes) const
        {
            if (bytes != sizeof(*this) + Count * sizeof(Field)) return false;
            for (size_t i = 0; i < Count; ++i)
            {
                const auto &field = Fields()[i];
                if (!field.BitLength || field.BitLocation + field.BitLength > 64) return false;
                if (!field.CastToBool && field.Multiplier == 0) return false;
            }
            return true;
        }
    };

    struct Operation_CANPackData : OperationArchitecture::ConfiguredOperation<Operation_CANPackDataConfig>
    {
        using Field = Config::Field;

        OperationArchitecture::OperationSignature Signature() const { return {1, Configuration().Count}; }
        void Execute(OperationArchitecture::Variable **variables);
    };
}
