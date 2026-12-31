#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_DigitalPinInterruptRecord.h"
#include "MockDigitalService.h"
#include "MockTimerService.h"
#include <memory>
using namespace testing;
using namespace EmbeddedIOServices;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
	class Operation_DigitalPinInterruptRecordTests : public Test
	{
		protected:
		MockDigitalService _digitalService;
		MockTimerService _timerService;
		inline static IDigitalService *digitalService;
		inline static ITimerService *timerService;
		using Recorder = Operation_DigitalPinInterruptRecord<digitalService, timerService>;
		Operation_DigitalPinInterruptRecordConfig _config{1, 0, 0, 8, 0};
		digital_interrupt_callback_t _callBack;
		Frame<bool> frames[8];
		std::unique_ptr<Recorder> _operation;

		void SetUp() override
		{
			digitalService = &_digitalService;
			timerService = &_timerService;
			EXPECT_CALL(_timerService, GetTicksPerSecond()).WillOnce(Return(1000));
			EXPECT_CALL(_digitalService, AttachInterrupt(1, Ref(*timerService), _)).WillOnce(SaveArg<2>(&_callBack));
			EXPECT_CALL(_digitalService, DetachInterrupt(1));
			_operation = std::make_unique<Recorder>(_config, frames);
			ASSERT_TRUE(_config.Validate());
			ASSERT_TRUE(_operation->Initialize());
		}
	};

	TEST_F(Operation_DigitalPinInterruptRecordTests, ConfigsAreCorrect)
	{
		static_assert(sizeof(Operation_DigitalPinInterruptRecordConfig) == 8);
		const auto record = _operation->Execute();
		EXPECT_EQ(8, record.Length);
		EXPECT_EQ(1000u, record.TicksPerSecond);
	}

	TEST_F(Operation_DigitalPinInterruptRecordTests, ReadsInversionFromTheBoundConfig)
	{
		_config.Inverted = 1;
		EXPECT_CALL(_timerService, GetTick()).WillOnce(Return(10));
		EXPECT_CALL(_digitalService, Read(1)).WillOnce(Return(false));
		_callBack(7);
		const auto record = _operation->Execute();
		EXPECT_TRUE(record.Frames[record.Last].State);
		EXPECT_EQ(7u, record.Frames[record.Last].Tick);
	}

	TEST_F(Operation_DigitalPinInterruptRecordTests, UsesSuppliedTicksAcrossTimerWrap)
	{
		EXPECT_CALL(_digitalService, Read(1)).WillOnce(Return(false)).WillOnce(Return(true));
		EXPECT_CALL(_timerService, GetTick()).WillOnce(Return(3));
		_callBack(UINT32_MAX);
		_callBack(0);
		const auto record = _operation->Execute();
		ASSERT_EQ(2, record.Last);
		EXPECT_TRUE(record.Frames[1].Valid);
		EXPECT_EQ(UINT32_MAX, record.Frames[1].Tick);
		EXPECT_TRUE(record.Frames[2].Valid);
		EXPECT_EQ(0u, record.Frames[2].Tick);
	}

	TEST_F(Operation_DigitalPinInterruptRecordTests, WhenRecordingThenNonToggleStatesDoNotTriggerAFrame)
	{
        Record<bool> record = _operation->Execute();
		ASSERT_EQ(0, record.Last);

		EXPECT_CALL(_timerService, GetTick()).WillOnce(Return(10));
		EXPECT_CALL(_digitalService, Read(1)).Times(1).WillOnce(Return(false));
		_callBack(10);
        record = _operation->Execute();
		ASSERT_EQ(1, record.Last);
		ASSERT_EQ(true, record.Frames[record.Last].Valid);
		ASSERT_EQ(false, record.Frames[record.Last].State);
		ASSERT_EQ(10, record.Frames[record.Last].Tick);

		EXPECT_CALL(_timerService, GetTick()).WillOnce(Return(11));
		EXPECT_CALL(_digitalService, Read(1)).Times(1).WillOnce(Return(false));
		_callBack(11);
        record = _operation->Execute();
		ASSERT_EQ(1, record.Last);
		ASSERT_EQ(true, record.Frames[record.Last].Valid);
		ASSERT_EQ(false, record.Frames[record.Last].State);
		ASSERT_EQ(10, record.Frames[record.Last].Tick);

		EXPECT_CALL(_timerService, GetTick()).WillOnce(Return(12));
		EXPECT_CALL(_digitalService, Read(1)).Times(1).WillOnce(Return(true));
		_callBack(12);
        record = _operation->Execute();
		ASSERT_EQ(2, record.Last);
		ASSERT_EQ(true, record.Frames[record.Last].Valid);
		ASSERT_EQ(true, record.Frames[record.Last].State);
		ASSERT_EQ(12, record.Frames[record.Last].Tick);
	}
}
