#ifndef OPERATION_PWMPINWRITEFREQUENCYANDDUTYCYCLE_H
#define OPERATION_PWMPINWRITEFREQUENCYANDDUTYCYCLE_H

#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    class Operation_PwmPinWriteFrequencyAndDutyCycle : public OperationArchitecture::Operation<void, float, float>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
        bool _initialized = false;
    public:
        Operation_PwmPinWriteFrequencyAndDutyCycle(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin);
        void Execute(float frequency, float dutyCycle) override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
