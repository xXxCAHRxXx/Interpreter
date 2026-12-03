#include "SetInstruction.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

void SetInstruction::Execute(IExecutionContext& context) const {
    Value value = context.PopFromStack();
    Value index = context.PopFromStack();
    Value container = context.PopFromStack();

    std::visit(Rules(), container, index, value);
}

void SetInstruction::Rules::operator()(const String& container, const Int& index, const Int& value) const {
    container[index] = value;
}

template <typename Element>
void SetInstruction::Rules::operator()(const String&, const Int&, const Element&) const {
    throw TypeMismatch("string element must be an integer");
}

template <typename Element>
void SetInstruction::Rules::operator()(const Array& container, const Int& index, const Element& value) const {
    container[index] = value;
}

template <typename Container, typename Index, typename Element>
void SetInstruction::Rules::operator()(const Container&, const Index&, const Element&) const {
    throw TypeMismatch("element assignment is applied to incompatible operand types");
}
