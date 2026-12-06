#ifndef OPERATION_PWMPINWRITEPULSEWIDTH_H
#define OPERATION_PWMPINWRITEPULSEWIDTH_H

#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    class Operation_PwmPinWritePulseWidth : public OperationArchitecture::Operation<void, float>
    {
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pin;
        const float _frequency;
        bool _initialized = false;
    public:
        Operation_PwmPinWritePulseWidth(EmbeddedIOServices::IPwmService* pwmService, uint16_t pin, float frequency);
        void Execute(float pulseWidth) override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);
    };
}
#endif
