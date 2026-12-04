#include "SetInstruction.hpp"

void SetInstruction::Execute(IExecutionContext& context) const {
    Value value = context.PopFromStack();
    Value index = context.PopFromStack();
    Value container = context.PopFromStack();
    operation_.Apply(container, index, value);
}
