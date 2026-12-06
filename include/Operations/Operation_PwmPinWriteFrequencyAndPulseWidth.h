#ifndef OPERATION_PWMPINWRITEFREQUENCYANDPULSEWIDTH_H
#define OPERATION_PWMPINWRITEFREQUENCYANDPULSEWIDTH_H

#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    class Operation_PwmPinWriteFrequencyAndPulseWidth : public OperationArchitecture::Operation<void, float, float>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
        bool _initialized = false;
    public:
        Operation_PwmPinWriteFrequencyAndPulseWidth(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin);
        void Execute(float frequency, float pulseWidth) override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
