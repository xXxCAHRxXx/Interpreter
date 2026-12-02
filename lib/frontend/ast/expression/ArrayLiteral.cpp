#include "ArrayLiteral.hpp"

#include <utility>

#include "visitor/IExprVisitor.hpp"

ArrayLiteral::ArrayLiteral(std::vector<IExprPtr> elements)
: elements_(std::move(elements)) { }

const std::vector<IExprPtr>& ArrayLiteral::GetElements() const noexcept {
    return elements_;
}

void ArrayLiteral::Accept(IExprVisitor& visitor) const {
    visitor.Visit(*this);
}
