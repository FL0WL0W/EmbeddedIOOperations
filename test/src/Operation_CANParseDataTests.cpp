#include "gtest/gtest.h"
#include "Operations/Operation_CANParseData.h"

using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
	class Operation_CANParseDataTests : public ::testing::Test
	{
	protected:
		struct Image
		{
			Operation_CANParseDataConfig config;
			Operation_CANParseData::Field fields[15];
		};
		static_assert(sizeof(Image) == 184);

		const Image _image{
			{15, {}},
			{
				{1, 0, 0, 3, false, true, 0}, // Engine Torque Reduction Failure Status
				{1, 0, 3, 1, true, false, 0}, // Engine Torque Actual Extended Range Invalid
				{0.5, -848, 4, 12, false, false, 0}, // Engine Torque Actual Extended Range
				{1, 0, 17, 1, true, false, 0}, // Powertrain Regulated Generator Control Active
				{1, 0, 18, 1, true, false, 0}, // Accelerator Effective Position Invalid
				{1, 0, 19, 1, true, false, 0}, // Engine Torque Driver Requested Extended Range Invalid
				{0.5, -848, 20, 12, false, false, 0}, // Engine Torque Driver Requested Extended Range
				{100.0f / 255, 0, 32, 8, false, false, 0}, // Fuel Filter Remaining Life
				{1, 0, 40, 1, true, false, 0}, // Generator Current Invalid
				{1, 0, 41, 7, false, true, 0}, // Generator Current
				{100.0f / 255, 0, 48, 8, false, false, 0}, // Accelerator Effective Position
				{1, 0, 56, 1, true, false, 0}, // Engine Driver Preference Mode Switch 1 Enabled
				{1, 0, 57, 1, true, false, 0}, // Engine Driver Preference Mode Switch 1 Active
				{1, 0, 58, 1, true, false, 0}, // Economy Mode Active Indication On
				{1, 0, 59, 1, true, false, 0}, // Economy Mode Request Denied Indication On
			}
		};
		Instance<Operation_CANParseData> _operation{&_image.config};
	};

	TEST_F(Operation_CANParseDataTests, ConfigsAreCorrect)
	{
		ASSERT_EQ(&_image.fields[0], _image.config.Fields());
		ASSERT_TRUE(_image.config.Validate(sizeof(_image)));
		ASSERT_EQ((OperationSignature{15, 1}), _operation.OperationSignature());
		ASSERT_FALSE(_image.config.Validate(sizeof(_image) - sizeof(_image.fields[0])));
	}

	TEST_F(Operation_CANParseDataTests, ExecutingOperationParsesCANDataCorrectly)
	{
		CANData_t data;
		data.Data[0] = 0x31;
		data.Data[1] = 0x23;
		data.Data[2] = 0xD2;
		data.Data[3] = 0x34;
		data.Data[4] = 0x55;
		data.Data[5] = 0x11;
		data.Data[6] = 0x44;
		data.Data[7] = 0x1F;

		const uint8_t arrayLength = 16;
		Variable variables[arrayLength];
		Variable *variablePtrs[arrayLength];
		for(uint8_t i = 0; i < arrayLength; i++) variablePtrs[i] = &variables[i];
		variables[15] = data;
		_operation.Execute(variablePtrs);

		ASSERT_FLOAT_EQ(float(variables[0]), 1);
		ASSERT_EQ(bool(variables[1]), true);
		ASSERT_FLOAT_EQ(float(variables[2]), -702.5);
		ASSERT_EQ(bool(variables[3]), true);
		ASSERT_EQ(bool(variables[4]), false);
		ASSERT_EQ(bool(variables[5]), true);
		ASSERT_FLOAT_EQ(float(variables[6]), -566);
		ASSERT_FLOAT_EQ(variables[7], 33.333332);
		ASSERT_EQ(bool(variables[8]), false);
		ASSERT_FLOAT_EQ(float(variables[9]), 17);
		ASSERT_FLOAT_EQ(variables[10], 26.666668);
		ASSERT_EQ(bool(variables[11]), false);
		ASSERT_EQ(bool(variables[12]), false);
		ASSERT_EQ(bool(variables[13]), false);
		ASSERT_EQ(bool(variables[14]), true);
	}
}
