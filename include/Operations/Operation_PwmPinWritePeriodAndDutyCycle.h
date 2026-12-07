#ifndef OPERATION_PWMPINWRITEPERIODANDDUTYCYCLE_H
#define OPERATION_PWMPINWRITEPERIODANDDUTYCYCLE_H
#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    class Operation_PwmPinWritePeriodAndDutyCycle : public OperationArchitecture::Operation<void, float, float>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
        bool _initialized = false;
    public:
        Operation_PwmPinWritePeriodAndDutyCycle(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin);
        void Execute(float period, float dutyCycle) override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
