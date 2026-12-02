#include "Elem.hpp"

#include <utility>

#include "visitor/IExprVisitor.hpp"

Elem::Elem(IExprPtr container, IExprPtr index)
: container_(std::move(container))
, index_(std::move(index)) { }

IExprPtr Elem::GetContainer() const noexcept {
    return container_;
}

IExprPtr Elem::GetIndex() const noexcept {
    return index_;
}

void Elem::Accept(IExprVisitor& visitor) const {
    visitor.Visit(*this);
}
