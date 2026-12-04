#include "LengthInstruction.hpp"

void LengthInstruction::Execute(IExecutionContext& context) const {
    context.PushToStack(operation_.Apply(context.PopFromStack()));
}
