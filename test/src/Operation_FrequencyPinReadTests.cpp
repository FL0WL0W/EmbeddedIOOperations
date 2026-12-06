#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "Operations/Operation_FrequencyPinRead.h"
#include "MockPwmService.h"
#include "Config.h"
using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
	class Operation_FrequencyPinReadTests : public Test
	{
		protected:
		MockPwmService _pwmService;
		ServiceRegistry _serviceRegistry;
		AbstractOperation *_operation;
        size_t _size = 0;
        size_t _buildSize = 0;
        size_t _expectedSize = 0;

		Operation_FrequencyPinReadTests() 
		{
			_serviceRegistry.Register<IPwmService>(&_pwmService);

			_expectedSize = sizeof(uint16_t);
			Config::AlignAndAddSize<uint16_t>(_expectedSize);
			void *config = malloc(_expectedSize);
			void *buildConfig = config;

			//pin 3
			Config::AssignAndOffset<uint16_t>(buildConfig, _buildSize, 1);
			//minFrequency 2
			Config::AssignAndOffset<uint16_t>(buildConfig, _buildSize, 2);

			EXPECT_CALL(_pwmService, InitInput(1, 2)).Times(1);
			_operation = Operation_FrequencyPinRead::Create(config, _size, &_serviceRegistry);
		}
	};

	TEST_F(Operation_FrequencyPinReadTests, ConfigsAreCorrect)
	{
		ASSERT_EQ(_expectedSize, _buildSize);
		ASSERT_EQ(_expectedSize, _size);
	}

	TEST_F(Operation_FrequencyPinReadTests, WhenGettingValue_ThenCorrectValueIsReturned)
	{
		float period = 0.1f, pulseWidth = 0.05f;
		EXPECT_CALL(_pwmService, ReadFrequencyAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(1.0f / period), SetArgReferee<2>(pulseWidth)));
		ASSERT_FLOAT_EQ(10, _operation->Execute<float>());

		period = 0.025f; pulseWidth = 0.004f;
		EXPECT_CALL(_pwmService, ReadFrequencyAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(1.0f / period), SetArgReferee<2>(pulseWidth)));
		ASSERT_FLOAT_EQ(40, _operation->Execute<float>());

		period = 0.05f; pulseWidth = 0.04f;
		EXPECT_CALL(_pwmService, ReadFrequencyAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(1.0f / period), SetArgReferee<2>(pulseWidth)));
		ASSERT_NEAR(20, _operation->Execute<float>(), 0.001f);

		period = 0.05333333333333f; pulseWidth = 0.04f;
		EXPECT_CALL(_pwmService, ReadFrequencyAndPulseWidth(1, _, _)).Times(1).WillOnce(DoAll(SetArgReferee<1>(1.0f / period), SetArgReferee<2>(pulseWidth)));
		ASSERT_NEAR(18.75f, _operation->Execute<float>(), 0.001f);
	}
}
