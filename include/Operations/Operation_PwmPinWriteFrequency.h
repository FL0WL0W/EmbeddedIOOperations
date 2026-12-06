#ifndef OPERATION_PWMPINWRITEFREQUENCY_H
#define OPERATION_PWMPINWRITEFREQUENCY_H

#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    class Operation_PwmPinWriteFrequency : public OperationArchitecture::Operation<void, float>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
        const float _dutyCycle;
        bool _initialized = false;
    public:
        Operation_PwmPinWriteFrequency(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin, float dutyCycle);
        void Execute(float frequency) override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
