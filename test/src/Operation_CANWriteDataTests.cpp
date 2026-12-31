#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_CANWriteData.h"
#include "MockCANService.h"

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
    class Operation_CANWriteDataTests : public Test
    {
    protected:
        MockCANService _canService;
        inline static ICANService *canService;
        using Op = Operation_CANWriteData<canService>;
        const CANIdentifier_t config{1, 0};
        Instance<Op> _operation{&config};

        void SetUp() override
        {
            canService = &_canService;
        }
    };

    TEST_F(Operation_CANWriteDataTests, ConfigsAreCorrect)
    {
        constexpr auto binding = Bind<Op>(1);
        EXPECT_FALSE(binding.Persistent);
        ASSERT_TRUE(binding.ValidateConfig({0, sizeof(Instruction) + 4}));
        EXPECT_EQ((OperationSignature{0, 1}), binding.OperationSignature({0, sizeof(Instruction) + 4}));
        EXPECT_FALSE(binding.ValidateConfig({0, sizeof(Instruction)}));
    }

    TEST_F(Operation_CANWriteDataTests, ExecutingOperationSendsDataToCANService)
    {
        CANData_t data;
        EXPECT_CALL(_canService, Send(CANIdentifier_t({1, 0}), _, 8, nullptr))
            .Times(1)
            .WillOnce(SaveArg<1>(&data));

        _operation.Execute(CANData_t({0, 1, 2, 3, 4, 5, 6, 7}));
        for (uint8_t i = 0; i < 8; ++i) EXPECT_EQ(i, data.Data[i]);
    }
}
