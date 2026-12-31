#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_AnalogPinRead.h"
#include "MockAnalogService.h"

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
    class Operation_AnalogPinReadTests : public Test
    {
    protected:
        MockAnalogService _analogService;
        inline static IAnalogService *analogService;
        using Op = Operation_AnalogPinRead<analogService>;
        const Operation_AnalogPinReadConfig config{1, 0, 0};
        Instance<Op> _operation{&config};

        void SetUp() override
        {
            analogService = &_analogService;
            EXPECT_CALL(_analogService, InitPin(1));
            _operation.Initialize();
        }
    };

    TEST_F(Operation_AnalogPinReadTests, ConfigsAreCorrect)
    {
        constexpr auto binding = Bind<Op>(1);
        EXPECT_FALSE(binding.Persistent);
        ASSERT_TRUE(binding.ValidateConfig({0, sizeof(Instruction) + 4}));
        EXPECT_EQ((OperationSignature{1, 0}), binding.OperationSignature({0, sizeof(Instruction) + 4}));
        EXPECT_FALSE(binding.ValidateConfig({0, sizeof(Instruction)}));
    }

    TEST_F(Operation_AnalogPinReadTests, WhenGettingValue_ThenCorrectValueIsReturned)
    {
        EXPECT_CALL(_analogService, Read(1)).Times(1).WillOnce(Return(0.0f));
        ASSERT_FLOAT_EQ(0.0f, _operation.Execute());

        EXPECT_CALL(_analogService, Read(1)).Times(1).WillOnce(Return(1.0f));
        ASSERT_FLOAT_EQ(1.0f, _operation.Execute());

        EXPECT_CALL(_analogService, Read(1)).Times(1).WillOnce(Return(0.5f));
        ASSERT_FLOAT_EQ(0.5f, _operation.Execute());
    }
}
