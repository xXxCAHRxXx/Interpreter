#include "Mul.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

Value Mul::Apply(const Value& lhs, const Value& rhs) const {
    if (!std::holds_alternative<Int>(lhs) || !std::holds_alternative<Int>(rhs)) {
        throw TypeMismatch("binary operation Mul is applied to incompatible operand types");
    }

    return std::get<Int>(lhs) * std::get<Int>(rhs);
}
