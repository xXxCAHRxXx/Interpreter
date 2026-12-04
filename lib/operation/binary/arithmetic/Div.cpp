#include "Div.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

Value Div::Apply(const Value& lhs, const Value& rhs) const {
    if (!std::holds_alternative<Int>(lhs) || !std::holds_alternative<Int>(rhs)) {
        throw TypeMismatch("binary operation Div is applied to incompatible operand types");
    }

    return std::get<Int>(lhs) / std::get<Int>(rhs);
}
