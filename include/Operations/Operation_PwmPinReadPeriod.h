#ifndef OPERATION_PWMPINREADPERIOD_H
#define OPERATION_PWMPINREADPERIOD_H
#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    // Period/pulse width are in seconds. Tuple outputs are period first.
    class Operation_PwmPinReadPeriod : public OperationArchitecture::Operation<float>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
    public:
        Operation_PwmPinReadPeriod(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin, uint16_t minFrequency);
        float Execute() override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
