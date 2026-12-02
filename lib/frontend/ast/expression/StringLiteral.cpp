#include "StringLiteral.hpp"

#include <utility>

#include "visitor/IExprVisitor.hpp"

StringLiteral::StringLiteral(std::string value)
: value_(std::move(value)) { }

const std::string& StringLiteral::GetValue() const noexcept {
    return value_;
}

void StringLiteral::Accept(IExprVisitor& visitor) const {
    visitor.Visit(*this);
}
