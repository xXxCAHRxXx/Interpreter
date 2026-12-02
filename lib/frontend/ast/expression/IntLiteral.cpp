#include "IntLiteral.hpp"

#include "visitor/IExprVisitor.hpp"

IntLiteral::IntLiteral(Int value)
: value_(value) { }

Int IntLiteral::GetValue() const noexcept {
    return value_;
}

void IntLiteral::Accept(IExprVisitor& visitor) const {
    visitor.Visit(*this);
}
