#pragma once

#include <cstring>
#include "Operations/Binding.h"
#include "ICANService.h"

namespace EmbeddedIOOperations
{
    struct Operation_CANReadDataConfig
    {
        EmbeddedIOServices::CANIdentifier_t Identifier;

        template<const OperationArchitecture::Interpreter *Owner>
        OperationArchitecture::Operation<Owner> OnReceive() const
        {
            return {reinterpret_cast<const OperationArchitecture::Instruction *>(this + 1)};
        }
    };

    template<EmbeddedIOServices::ICANService *const &CANService,
             OperationArchitecture::Interpreter *const &Interpreter>
    class Operation_CANReadData
        : public OperationArchitecture::ConfiguredOperation<Operation_CANReadDataConfig>
    {
    protected:
        EmbeddedIOServices::can_receive_callback_id_t _canReceiveCallbackId = 0;
        EmbeddedIOServices::CANData_t _data{};
        bool _registered = false;
        bool _received = false;
        volatile bool _dataChanged = false;

    public:
        static constexpr OperationArchitecture::OperationSignature ChildSignature{0, 1};

        explicit Operation_CANReadData(const Config *config) : ConfiguredOperation(config) { }

        void Initialize()
        {
            _canReceiveCallbackId = CANService->RegisterReceiveCallBack(Configuration().Identifier,
                [this](EmbeddedIOServices::can_send_callback_t, const EmbeddedIOServices::CANData_t data, uint8_t) {
                    Sample(data);
                });
            _registered = true;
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
            Configuration().template OnReceive<Interpreter>().Execute(data);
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
