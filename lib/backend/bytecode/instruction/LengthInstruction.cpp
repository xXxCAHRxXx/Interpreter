#include "LengthInstruction.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

void LengthInstruction::Execute(IExecutionContext& context) const {
    Value container = context.PopFromStack();

    context.PushToStack(std::visit(Rules(), container));
}

Value LengthInstruction::Rules::operator()(const String& container) const {
    return Int(container.Size());
}

Value LengthInstruction::Rules::operator()(const Array& container) const {
    return Int(container.Size());
}

template <typename Container>
Value LengthInstruction::Rules::operator()(const Container&) const {
    throw TypeMismatch("length is applied to incompatible operand type");
}
