#include "StringInstruction.hpp"

#include <utility>

#include "value/String.hpp"

StringInstruction::StringInstruction(std::string value)
: value_(std::move(value)) { }

void StringInstruction::Execute(IExecutionContext& context) const {
	context.PushToStack(String(value_));
}
