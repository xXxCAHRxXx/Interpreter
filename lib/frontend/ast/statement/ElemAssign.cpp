#include "ElemAssign.hpp"

#include <utility>

#include "frontend/ast/statement/visitor/IStmtVisitor.hpp"

ElemAssign::ElemAssign(IExprPtr container, IExprPtr index, IExprPtr value)
: container_(std::move(container))
, index_(std::move(index))
, value_(std::move(value)) { }

IExprPtr ElemAssign::GetContainer() const noexcept {
    return container_;
}

IExprPtr ElemAssign::GetIndex() const noexcept {
    return index_;
}

IExprPtr ElemAssign::GetValue() const noexcept {
    return value_;
}

void ElemAssign::Accept(IStmtVisitor& visitor) const {
    visitor.Visit(*this);
}
