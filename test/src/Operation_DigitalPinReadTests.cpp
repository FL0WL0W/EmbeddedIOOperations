#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_DigitalPinRead.h"
#include "MockDigitalService.h"

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
    class Operation_DigitalPinReadTests : public Test
    {
    protected:
        MockDigitalService _digitalService;
        inline static IDigitalService *digitalService;
        using Op = Operation_DigitalPinRead<digitalService>;
        const Operation_DigitalPinReadConfig configUninverted{1, 0, 0};
        Instance<Op> _operationUninverted{&configUninverted};
        const Operation_DigitalPinReadConfig configInverted{2, 1, 0};
        Instance<Op> _operationInverted{&configInverted};

        void SetUp() override
        {
            digitalService = &_digitalService;
            EXPECT_CALL(_digitalService, InitPin(1, In));
            _operationUninverted.Initialize();
            EXPECT_CALL(_digitalService, InitPin(2, In));
            _operationInverted.Initialize();
        }
    };

    TEST_F(Operation_DigitalPinReadTests, ConfigsAreCorrect)
    {
        constexpr auto binding = Bind<Op>(1);
        EXPECT_FALSE(binding.Persistent);
        ASSERT_TRUE(binding.ValidateConfig({0, sizeof(Instruction) + 4}));
        EXPECT_EQ((OperationSignature{1, 0}), binding.OperationSignature({0, sizeof(Instruction) + 4}));
        EXPECT_FALSE(binding.ValidateConfig({0, sizeof(Instruction)}));
    }

    TEST_F(Operation_DigitalPinReadTests, WhenGettingHighForUninverted_ThenTrueIsReturned)
    {
        EXPECT_CALL(_digitalService, Read(1)).Times(1).WillOnce(Return(true));
        ASSERT_EQ(true, _operationUninverted.Execute());
    }

    TEST_F(Operation_DigitalPinReadTests, WhenGettingLowForUninverted_ThenFalseIsReturned)
    {
        EXPECT_CALL(_digitalService, Read(1)).Times(1).WillOnce(Return(false));
        ASSERT_EQ(false, _operationUninverted.Execute());
    }

    TEST_F(Operation_DigitalPinReadTests, WhenGettingHighForInverted_ThenFalseIsReturned)
    {
        EXPECT_CALL(_digitalService, Read(2)).Times(1).WillOnce(Return(true));
        ASSERT_EQ(false, _operationInverted.Execute());
    }

    TEST_F(Operation_DigitalPinReadTests, WhenGettingLowForInverted_ThenTrueIsReturned)
    {
        EXPECT_CALL(_digitalService, Read(2)).Times(1).WillOnce(Return(false));
        ASSERT_EQ(true, _operationInverted.Execute());
    }
}
