#ifndef OPERATION_PWMPINREADFREQUENCYANDPULSEWIDTH_H
#define OPERATION_PWMPINREADFREQUENCYANDPULSEWIDTH_H

#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    // Output order: frequency in Hz, then pulse width in seconds.
    class Operation_PwmPinReadFrequencyAndPulseWidth : public OperationArchitecture::Operation<std::tuple<float, float>>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
    public:
        Operation_PwmPinReadFrequencyAndPulseWidth(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin, uint16_t minFrequency);
        std::tuple<float, float> Execute() override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
