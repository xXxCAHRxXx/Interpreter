#include "SExprLiteral.hpp"

#include <utility>

#include "visitor/IExprVisitor.hpp"

SExprLiteral::SExprLiteral(std::string name, std::vector<IExprPtr> fields)
: name_(std::move(name))
, fields_(std::move(fields)) { }

const std::string& SExprLiteral::GetName() const noexcept {
	return name_;
}

const std::vector<IExprPtr>& SExprLiteral::GetFields() const noexcept {
	return fields_;
}

void SExprLiteral::Accept(IExprVisitor& visitor) const {
	visitor.Visit(*this);
}
