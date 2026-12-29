#include "CommunicationHandlers/CommunicationHandler_GetVariable.h"

using namespace EmbeddedIOServices;
using namespace OperationArchitecture;

#ifdef COMMUNICATIONHANDLER_GETVARIABLE_H
namespace EmbeddedIOOperations
{	
	CommunicationHandler_GetVariable::CommunicationHandler_GetVariable(VariableMap *variableMap) :
		_variableMap(variableMap)
	{
	}

	size_t CommunicationHandler_GetVariable::Receive(ICommunicationService *sendService, const void *data, size_t length)
	{
		if(length < sizeof(uint32_t))//make sure there are enough bytes to process a request
			return 0;

		uint32_t variableID;
		std::memcpy(&variableID, data, sizeof(variableID));
		const Variable *variable = _variableMap->Get(variableID);
		const size_t size = variable ? variable->Size() : 0;
		if (sendService->Ready())
		{
			uint8_t variableBuff[sizeof(VariableType) + size];
			variableBuff[0] = size ? variable->Type : VOID;
			if (size)
			{
				const void *value = variable->Type == POINTER || variable->Type == BIGOTHER
					? variable->POINTERValue : variable->ValueArray;
				std::memcpy(variableBuff + sizeof(VariableType), value, size);
			}
			sendService->Send(variableBuff, sizeof(variableBuff));
		}

		return sizeof(uint32_t);//return number of bytes handled
	}
}
#endif