#ifndef OPERATION_HBRIDGEWRITE_H
#define OPERATION_HBRIDGEWRITE_H

#include "Operations/Operation.h"
#include "ServiceRegistry.h"
#include "IDigitalService.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    // A logic-level H-bridge driver with one PWM and two direction inputs.
    // Execute inputs: signed duty [-1, 1], enable. Positive selects DIR1;
    // negative selects DIR2. Invalid duty commands use the disabled state.
    // Construction initializes PWM at 0% duty. Direction pins are initialized
    // to the requested state on the first Execute. The driver is responsible
    // for transistor switching/dead time.
    //
    // Serialized config: UINT16 pwmPin, UINT16 direction1Pin,
    // UINT16 direction2Pin, FLOAT frequencyHz (Hz), UINT8 stateFlags.
    // Low/high nibbles specify raw zero-duty/disabled output levels. A PWM
    // high bit means steady 100% duty; clear means 0%. Bits 3 and 7 are reserved.
    // Brake/coast interpretations depend on the external driver's truth table.
    class Operation_HBridgeWrite : public OperationArchitecture::Operation<void, float, bool>
    {
    public:
        enum StateFlags : uint8_t
        {
            ZeroDirection1High = 0x01,
            ZeroDirection2High = 0x02,
            ZeroPwmHigh = 0x04,
            DisabledDirection1High = 0x10,
            DisabledDirection2High = 0x20,
            DisabledPwmHigh = 0x40
        };

        Operation_HBridgeWrite(EmbeddedIOServices::IDigitalService* digitalService,
            EmbeddedIOServices::IPwmService* pwmService, uint16_t pwmPin,
            uint16_t direction1Pin, uint16_t direction2Pin, float frequencyHz, uint8_t stateFlags);

        void Execute(float signedDuty, bool enable) override;
        static OperationArchitecture::AbstractOperation* Create(
            const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry);

    private:
        EmbeddedIOServices::IDigitalService* const _digitalService;
        EmbeddedIOServices::IPwmService* const _pwmService;
        const uint16_t _pwmPin;
        const uint16_t _direction1Pin;
        const uint16_t _direction2Pin;
        const uint8_t _zeroState;
        const uint8_t _disabledState;
        bool _pinsInitialized = false;
        uint8_t _directionState = 0;
        float _duty = 0.0f;

        void Apply(uint8_t directions, float duty);
        void ApplyState(uint8_t state);
    };
}
#endif
