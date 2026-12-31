#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_DigitalPinWrite.h"
#include "MockDigitalService.h"

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
    class Operation_DigitalPinWriteTests : public Test
    {
    protected:
        MockDigitalService _digitalService;
        inline static IDigitalService *digitalService;
        using Op = Operation_DigitalPinWrite<digitalService>;
        const Operation_DigitalPinWriteConfig configNormalOff{1, 0, 0};
        Instance<Op> _operationNormalOff{&configNormalOff};
        const Operation_DigitalPinWriteConfig configNormalOn{2, 1, 0};
        Instance<Op> _operationNormalOn{&configNormalOn};
        const Operation_DigitalPinWriteConfig configNormalOffHighZ{3, 2, 0};
        Instance<Op> _operationNormalOffHighZ{&configNormalOffHighZ};
        const Operation_DigitalPinWriteConfig configNormalOnHighZ{4, 3, 0};
        Instance<Op> _operationNormalOnHighZ{&configNormalOnHighZ};

        void SetUp() override
        {
            digitalService = &_digitalService;
            EXPECT_CALL(_digitalService, InitPin(1, Out));
            EXPECT_CALL(_digitalService, Write(1, false));
            _operationNormalOff.Initialize();
            EXPECT_CALL(_digitalService, InitPin(2, Out));
            EXPECT_CALL(_digitalService, Write(2, true));
            _operationNormalOn.Initialize();
            EXPECT_CALL(_digitalService, InitPin(3, Out));
            EXPECT_CALL(_digitalService, Write(3, false));
            _operationNormalOffHighZ.Initialize();
            EXPECT_CALL(_digitalService, InitPin(4, In));
            _operationNormalOnHighZ.Initialize();
        }
    };

    TEST_F(Operation_DigitalPinWriteTests, ConfigsAreCorrect)
    {
        constexpr auto binding = Bind<Op>(1);
        EXPECT_FALSE(binding.Persistent);
        ASSERT_TRUE(binding.ValidateConfig({0, sizeof(Instruction) + 4}));
        EXPECT_EQ((OperationSignature{0, 1}), binding.OperationSignature({0, sizeof(Instruction) + 4}));
        EXPECT_FALSE(binding.ValidateConfig({0, sizeof(Instruction)}));
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingTrueForNormalOff_ThenPinWrittenTrue)
    {
        EXPECT_CALL(_digitalService, Write(1, true)).Times(1);
        _operationNormalOff.Execute(true);
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingFalseForNormalOff_ThenPinWrittenFalse)
    {
        EXPECT_CALL(_digitalService, Write(1, false)).Times(1);
        _operationNormalOff.Execute(false);
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingTrueForNormalOn_ThenPinWrittenFalse)
    {
        EXPECT_CALL(_digitalService, Write(2, false)).Times(1);
        _operationNormalOn.Execute(true);
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingFalseForNormalOn_ThenPinWrittenTrue)
    {
        EXPECT_CALL(_digitalService, Write(2, true)).Times(1);
        _operationNormalOn.Execute(false);
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingTrueForNormalOffHighZ_ThenPinConfiguredAsInput)
    {
        EXPECT_CALL(_digitalService, InitPin(3, In)).Times(1);
        _operationNormalOffHighZ.Execute(true);
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingFalseForNormalOffHighZ_ThenPinWrittenFalse)
    {
        EXPECT_CALL(_digitalService, InitPin(3, Out)).Times(1);
        EXPECT_CALL(_digitalService, Write(3, false)).Times(1);
        _operationNormalOffHighZ.Execute(false);
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingTrueForNormalOnHighZ_ThenPinWrittenFalse)
    {
        EXPECT_CALL(_digitalService, InitPin(4, Out)).Times(1);
        EXPECT_CALL(_digitalService, Write(4, false)).Times(1);
        _operationNormalOnHighZ.Execute(true);
    }

    TEST_F(Operation_DigitalPinWriteTests, WhenWritingFalseForNormalOnHighZ_ThenPinConfiguredAsInput)
    {
        EXPECT_CALL(_digitalService, InitPin(4, In)).Times(1);
        _operationNormalOnHighZ.Execute(false);
    }
}
