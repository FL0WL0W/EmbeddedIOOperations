#ifndef OPERATION_PWMPINWRITEPERIOD_H
#define OPERATION_PWMPINWRITEPERIOD_H
#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    class Operation_PwmPinWritePeriod : public OperationArchitecture::Operation<void, float>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
        const float _dutyCycle;
        bool _initialized = false;
    public:
        Operation_PwmPinWritePeriod(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin, float dutyCycle);
        void Execute(float period) override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
