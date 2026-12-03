#include "ConstantInstruction.hpp"

#include "value/Int.hpp"

ConstantInstruction::ConstantInstruction(std::int32_t value)
: value_(value) { }

void ConstantInstruction::Execute(IExecutionContext& context) const {
    context.PushToStack(Int(value_));
}
