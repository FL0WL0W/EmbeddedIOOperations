#include "Variable.h"
#include "VariableMap.h"
#include "ICommunicationService.h"

#ifndef COMMUNICATIONHANDLER_GETVARIABLE_H
#define COMMUNICATIONHANDLER_GETVARIABLE_H
#define METADATA_VARIABLEID 4294967295
namespace EmbeddedIOOperations
{	
	class CommunicationHandler_GetVariable
	{
	protected:
		OperationArchitecture::VariableMap *_variableMap;
	public:
		CommunicationHandler_GetVariable(OperationArchitecture::VariableMap *variableMap);
		size_t Receive(EmbeddedIOServices::ICommunicationService *sendService, const void* buf, size_t length);
	};
}
#endif