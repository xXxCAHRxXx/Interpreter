#include "VarAssign.hpp"

#include <utility>

#include "error/LogicError.hpp"
#include "frontend/ast/statement/visitor/IStmtVisitor.hpp"

VarAssign::VarAssign(std::string name, IExprPtr value)
: name_(std::move(name))
, value_(std::move(value)) { }

const std::string& VarAssign::GetName() const noexcept {
	return name_;
}

IExprPtr VarAssign::GetValue() const noexcept {
	return value_;
}

void VarAssign::Accept(IStmtVisitor& visitor) const {
	visitor.Visit(*this);
}
