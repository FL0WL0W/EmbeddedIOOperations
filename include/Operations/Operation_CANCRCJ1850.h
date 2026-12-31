#pragma once

#include "Operations/Binding.h"

namespace EmbeddedIOOperations
{
    struct Operation_CANCRCJ1850Config
    {
        uint8_t Start;
        uint8_t Length;
        uint8_t Offset;

        bool Validate(size_t size) const
        {
            return size == 4 && Offset <= 56 && Start + ((Length + 7) & ~7) <= 64;
        }
    };

    struct Operation_CANCRCJ1850
    {
        const Operation_CANCRCJ1850Config &_config;

        // The frame is both the input and the output.
        static constexpr OperationArchitecture::OperationSignature Signature{0, 1};
        void Execute(OperationArchitecture::Variable **variables);
    };
}
