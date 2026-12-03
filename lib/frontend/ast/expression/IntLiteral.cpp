#include "IntLiteral.hpp"

#include "visitor/IExprVisitor.hpp"

IntLiteral::IntLiteral(std::int32_t value)
: value_(value) { }

std::int32_t IntLiteral::GetValue() const noexcept {
    return value_;
}

void IntLiteral::Accept(IExprVisitor& visitor) const {
    visitor.Visit(*this);
}
