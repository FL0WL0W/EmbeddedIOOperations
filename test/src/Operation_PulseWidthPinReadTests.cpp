#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_PulseWidthPinRead.h"
#include "MockPwmService.h"

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
    class Operation_PulseWidthPinReadTests : public Test
    {
    protected:
        MockPwmService _pwmService;
        inline static IPwmService *pwmService;
        using Op = Operation_PulseWidthPinRead<pwmService>;
        const PwmPinReadConfig config{1, 2};
        Instance<Op> _operation{&config};

        void SetUp() override
        {
            pwmService = &_pwmService;
            EXPECT_CALL(_pwmService, InitInput(1, 2));
            _operation.Initialize();
        }
    };

    TEST_F(Operation_PulseWidthPinReadTests, ConfigsAreCorrect)
    {
        constexpr auto binding = Bind<Op>(1);
        EXPECT_FALSE(binding.Persistent);
        ASSERT_TRUE(binding.ValidateConfig({0, sizeof(Instruction) + 4}));
        EXPECT_EQ((OperationSignature{1, 0}), binding.OperationSignature({0, sizeof(Instruction) + 4}));
        EXPECT_FALSE(binding.ValidateConfig({0, sizeof(Instruction)}));
    }

    TEST_F(Operation_PulseWidthPinReadTests, WhenGettingValue_ThenCorrectValueIsReturned)
    {
        float period = 0.1f, pulseWidth = 0.05f;
        EXPECT_CALL(_pwmService, ReadPeriodAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(period), SetArgReferee<2>(pulseWidth)));
        ASSERT_NEAR(0.05f, _operation.Execute(), 0.001f);

        period = 0.025f; pulseWidth = 0.004f;
        EXPECT_CALL(_pwmService, ReadPeriodAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(period), SetArgReferee<2>(pulseWidth)));
        ASSERT_NEAR(0.004f, _operation.Execute(), 0.001f);

        period = 0.05f; pulseWidth = 0.04f;
        EXPECT_CALL(_pwmService, ReadPeriodAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(period), SetArgReferee<2>(pulseWidth)));
        ASSERT_NEAR(0.04f, _operation.Execute(), 0.001f);

        period = 0.05333333333333f; pulseWidth = 0.04f;
        EXPECT_CALL(_pwmService, ReadPeriodAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(period), SetArgReferee<2>(pulseWidth)));
        ASSERT_NEAR(0.04f, _operation.Execute(), 0.001f);
    }
}
