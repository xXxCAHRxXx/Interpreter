#include "ToBoolOperation.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

bool ToBoolOperation::Apply(const Value& value) const {
    return std::visit(Rules(), value);
}

bool ToBoolOperation::Rules::operator()(const Int& value) const {
    return value != Int(0);
}

template <typename Operand>
bool ToBoolOperation::Rules::operator()(const Operand&) const {
    throw TypeMismatch("integer value expected");
}
