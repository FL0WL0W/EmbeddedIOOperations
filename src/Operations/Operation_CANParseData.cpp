#include "Operations/Operation_CANParseData.h"

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
	void Operation_CANParseData::ExecuteFrame(Variable **variables)
	{
		const auto &config = Configuration();
		const auto *fields = config.Fields();
		const CANData_t data = *variables[config.Count];
		uint64_t dataAsInt = data.Data[0];
		for(int i = 1; i < 8; i++)
		{
			dataAsInt <<= 8;
			dataAsInt |= data.Data[i];
		}
		for(uint8_t i = 0; i < config.Count; i++)
		{
			const uint64_t rawValue = (dataAsInt >> (64 - (fields[i].BitLocation + fields[i].BitLength))) & (0xFFFFFFFFFFFFFFFF >> (64 - fields[i].BitLength));
			if(fields[i].CastToBool)
			{
				*variables[i] = static_cast<bool>(rawValue);
			}
			else if(fields[i].CastToInt)
			{
				*variables[i] = Variable::Int64ToVariable(rawValue * fields[i].Multiplier + fields[i].Adder, UINT8);
			}
			else
			{
				*variables[i] = rawValue * fields[i].Multiplier + fields[i].Adder;
			}
		}
	}
}
