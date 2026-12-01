#include "Add.hpp"

#include <string>
#include <variant>

#include "error/TypeMismatch.hpp"

Value Add::Apply(const Value& lhs, const Value& rhs) const {
    return std::visit(Rules(), lhs, rhs);
}

Value Add::Rules::operator()(const Int& lhs, const Int& rhs) const {
    return lhs + rhs;
}

Value Add::Rules::operator()(const String& lhs, const String& rhs) const {
    return lhs + rhs;
}

Value Add::Rules::operator()(const Int& lhs, const String& rhs) const {
    return String(std::to_string(lhs.GetValue())) + rhs;
}

Value Add::Rules::operator()(const String& lhs, const Int& rhs) const {
    return lhs + String(std::to_string(rhs.GetValue()));
}

template <typename Left, typename Right>
Value Add::Rules::operator()(const Left&, const Right&) const {
    throw TypeMismatch("binary operation Add is applied to incompatible operand types");
}
