#ifndef OPERATION_PWMPINREADFREQUENCYANDDUTYCYCLE_H
#define OPERATION_PWMPINREADFREQUENCYANDDUTYCYCLE_H

#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    // Output order: frequency in Hz, then duty cycle from 0 to 1.
    class Operation_PwmPinReadFrequencyAndDutyCycle : public OperationArchitecture::Operation<std::tuple<float, float>>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
    public:
        Operation_PwmPinReadFrequencyAndDutyCycle(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin, uint16_t minFrequency);
        std::tuple<float, float> Execute() override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
