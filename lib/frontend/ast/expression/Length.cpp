#include "Length.hpp"

#include <utility>

#include "visitor/IExprVisitor.hpp"

Length::Length(IExprPtr expr)
: expr_(std::move(expr)) { }

IExprPtr Length::GetExpr() const noexcept {
    return expr_;
}

void Length::Accept(IExprVisitor& visitor) const {
    visitor.Visit(*this);
}
