#include "ElemInstruction.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

void ElemInstruction::Execute(IExecutionContext& context) const {
    Value index = context.PopFromStack();
    Value container = context.PopFromStack();

    context.PushToStack(std::visit(Rules(), container, index));
}

Value ElemInstruction::Rules::operator()(const String& container, const Int& index) const {
    return Int(container[index]);
}

Value ElemInstruction::Rules::operator()(const Array& container, const Int& index) const {
    return container[index];
}

template <typename Container, typename Index>
Value ElemInstruction::Rules::operator()(const Container&, const Index&) const {
    throw TypeMismatch("element access is applied to incompatible operand types");
}
