#include "ExpressionEvaluator.hpp"

#include <utility>
#include <vector>

#include "frontend/ast/expression/ArrayLiteral.hpp"
#include "frontend/ast/expression/BinOp.hpp"
#include "frontend/ast/expression/Elem.hpp"
#include "frontend/ast/expression/IntLiteral.hpp"
#include "frontend/ast/expression/Length.hpp"
#include "frontend/ast/expression/SExprLiteral.hpp"
#include "frontend/ast/expression/StringLiteral.hpp"
#include "frontend/ast/expression/Var.hpp"

ExpressionEvaluator::ExpressionEvaluator(IValueReaderPtr values)
: values_(std::move(values)) { }

Value ExpressionEvaluator::Evaluate(IExprPtr expr) {
	expr->Accept(*this);

	return result_;
}

void ExpressionEvaluator::Visit(const Var& node) {
	result_ = values_->Get(node.GetName());
}

void ExpressionEvaluator::Visit(const Elem& node) {
	Value container = Evaluate(node.GetContainer());
	Value index = Evaluate(node.GetIndex());
	result_ = elem_operation_.Apply(container, index);
}

void ExpressionEvaluator::Visit(const IntLiteral& node) {
	result_ = Int(node.GetValue());
}

void ExpressionEvaluator::Visit(const StringLiteral& node) {
	result_ = String(node.GetValue());
}

void ExpressionEvaluator::Visit(const ArrayLiteral& node) {
	std::vector<Value> elements;
	for (const auto& element : node.GetElements()) {
		elements.push_back(Evaluate(element));
	}

	result_ = Array(std::move(elements));
}

void ExpressionEvaluator::Visit(const SExprLiteral& node) {
	std::vector<Value> fields;
	fields.reserve(node.GetFields().size());
	for (const auto& field : node.GetFields()) {
		fields.push_back(Evaluate(field));
	}

	result_ = SExpr(node.GetName(), Array(std::move(fields)));
}

void ExpressionEvaluator::Visit(const BinOp& node) {
	Value lhs = Evaluate(node.GetLhs());
	Value rhs = Evaluate(node.GetRhs());
	result_ = node.GetOperator()->Apply(lhs, rhs);
}

void ExpressionEvaluator::Visit(const Length& node) {
	result_ = length_operation_.Apply(Evaluate(node.GetExpr()));
}
