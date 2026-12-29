#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_GetTick.h"
#include "Operations/Operation_SecondsToTicks.h"
#include "Operations/Operation_TicksToSeconds.h"
#include "MockTimerService.h"

using namespace testing;
using namespace EmbeddedIOServices;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
	TEST(TimerOperationsTests, GetTick)
	{
		MockTimerService _timerService;
		static ITimerService *timerService;
		timerService = &_timerService;
		Operation_GetTick<timerService> operation;
		EXPECT_CALL(_timerService, GetTick()).Times(1).WillOnce(Return(0));
		ASSERT_EQ(0, operation.Execute());

		EXPECT_CALL(_timerService, GetTick()).Times(1).WillOnce(Return(500));
		ASSERT_EQ(500, operation.Execute());
	}

	TEST(TimerOperationsTests, SecondsToTicks)
	{
		MockTimerService _timerService;
		static ITimerService *timerService;
		timerService = &_timerService;
		Operation_SecondsToTicks<timerService> operation;
		EXPECT_CALL(_timerService, GetTicksPerSecond()).WillRepeatedly(Return(5000));
		ASSERT_EQ(0, operation.Execute(0.0f));

		ASSERT_EQ(500, operation.Execute(0.1f));
	}

	TEST(TimerOperationsTests, TicksToSeconds)
	{
		MockTimerService _timerService;
		static ITimerService *timerService;
		timerService = &_timerService;
		Operation_TicksToSeconds<timerService> operation;
		EXPECT_CALL(_timerService, GetTicksPerSecond()).WillRepeatedly(Return(5000));
		ASSERT_FLOAT_EQ(0.0F, operation.Execute(0));

		ASSERT_FLOAT_EQ(0.1f, operation.Execute(500));
	}

}
