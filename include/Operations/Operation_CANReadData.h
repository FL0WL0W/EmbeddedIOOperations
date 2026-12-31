#pragma once

#include <cstring>
#include "Operations/Binding.h"
#include "ICANService.h"

namespace EmbeddedIOOperations
{
    template<const OperationArchitecture::Interpreter *Owner>
    struct Operation_CANReadDataConfig
    {
        EmbeddedIOServices::CANIdentifier_t Identifier;

        OperationArchitecture::Operation<Owner> OnReceive() const
        {
            return {OperationArchitecture::Data<OperationArchitecture::Instruction>(this)};
        }

        bool Validate(size_t size) const
        {
            const auto child = OnReceive();
            return child.Validate({0, 1}) && sizeof(*this) + child.Address->Size() == size;
        }
    };

    template<EmbeddedIOServices::ICANService *const &CANService,
             OperationArchitecture::Interpreter *const &Owner>
    class Operation_CANReadData
    {
    public:
        const Operation_CANReadDataConfig<Owner> &_config;

    protected:
        EmbeddedIOServices::can_receive_callback_id_t _canReceiveCallbackId = 0;
        EmbeddedIOServices::CANData_t _data{};
        bool _registered = false;
        bool _received = false;
        volatile bool _dataChanged = false;

    public:
        explicit Operation_CANReadData(const Operation_CANReadDataConfig<Owner> &config) : _config(config) { }

        bool Initialize()
        {
            if (!_config.OnReceive().Initialize()) return false;
            _canReceiveCallbackId = CANService->RegisterReceiveCallBack(_config.Identifier,
                [this](EmbeddedIOServices::can_send_callback_t, const EmbeddedIOServices::CANData_t data, uint8_t) {
                    Sample(data);
                });
            _registered = true;
            return true;
        }

        ~Operation_CANReadData()
        {
            if (_registered) CANService->UnRegisterReceiveCallBack(_canReceiveCallbackId);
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
            _config.OnReceive().Execute(data);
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
