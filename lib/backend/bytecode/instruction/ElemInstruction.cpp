#include "ElemInstruction.hpp"

void ElemInstruction::Execute(IExecutionContext& context) const {
    Value index = context.PopFromStack();
    Value container = context.PopFromStack();
    context.PushToStack(operation_.Apply(container, index));
}
