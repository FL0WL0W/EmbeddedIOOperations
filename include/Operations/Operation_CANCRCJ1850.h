#pragma once

#include "Operations/Binding.h"

namespace EmbeddedIOOperations
{
    struct Operation_CANCRCJ1850Config
    {
        uint8_t Start;
        uint8_t Length;
        uint8_t Offset;

        bool Valid(size_t bytes) const
        {
            return bytes == 4 && Offset <= 56 && Start + ((Length + 7) & ~7) <= 64;
        }
    };

    struct Operation_CANCRCJ1850 : OperationArchitecture::ConfiguredOperation<Operation_CANCRCJ1850Config>
    {
        // The frame is both the input and the output.
        static constexpr OperationArchitecture::OperationSignature Signature{0, 1};
        void Execute(OperationArchitecture::Variable **variables);
    };
}
