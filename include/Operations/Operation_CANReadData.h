#pragma once

#include <cstring>
#include "Operations/Binding.h"
#include <new>
#include "ICANService.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::ICANService *const &CANService>
    class Operation_CANReadData
        : public OperationArchitecture::ConfiguredOperation<EmbeddedIOServices::CANIdentifier_t>
    {
    protected:
        OperationArchitecture::OperationReference _operation;
        const EmbeddedIOServices::can_receive_callback_id_t _canReceiveCallbackId;
        EmbeddedIOServices::CANData_t _data{};
        bool _received = false;
        volatile bool _dataChanged = false;

    public:
        static constexpr int ChildSlots = 1;

        static void *Create(const void *data, OperationArchitecture::OperationReference child)
        {
            return new (std::nothrow) Operation_CANReadData(child, static_cast<const Config *>(data));
        }

        Operation_CANReadData(OperationArchitecture::OperationReference operation, const Config *config) :
            ConfiguredOperation(config),
            _operation(operation),
            _canReceiveCallbackId(CANService->RegisterReceiveCallBack(Configuration(),
                [this](EmbeddedIOServices::can_send_callback_t, const EmbeddedIOServices::CANData_t data, uint8_t) {
                    Sample(data);
                }))
        { }

        ~Operation_CANReadData()
        {
            CANService->UnRegisterReceiveCallBack(_canReceiveCallbackId);
        }

        void Execute()
        {
            //if data hasn't changed, do nothing
            if(!_dataChanged)
                return;

            EmbeddedIOServices::CANData_t data;
            //put this in a while loop in case CAN sample comes in while we are copying data to temporary buffer
            while(_dataChanged)
            {
                _dataChanged = false;
                std::memcpy(&data, &_data, sizeof(EmbeddedIOServices::CANData_t));
            }

            //we have our data, feed it to our operation
            _operation.Send(data);
        }

        void Sample(const EmbeddedIOServices::CANData_t data)
        {
            if(_received && std::memcmp(&data, &_data, sizeof(EmbeddedIOServices::CANData_t)) == 0)
                return;
            std::memcpy(&_data, &data, sizeof(EmbeddedIOServices::CANData_t));
            _received = true;
            _dataChanged = true;
        }
    };
}
