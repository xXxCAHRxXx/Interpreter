#pragma once

#include "IExpressionEvaluator.hpp"
#include "backend/runtime/environment/IValueReader.hpp"
#include "frontend/ast/expression/IExpr.hpp"
#include "frontend/ast/expression/visitor/IExprVisitor.hpp"
#include "operation/ElemOperation.hpp"
#include "operation/LengthOperation.hpp"
#include "value/Value.hpp"

class ExpressionEvaluator final : public IExprVisitor, public IExpressionEvaluator {
public:
	ExpressionEvaluator(IValueReaderPtr values);

	Value Evaluate(IExprPtr expr) override;

	void Visit(const Var& node) override;
	void Visit(const Elem& node) override;
	void Visit(const IntLiteral& node) override;
	void Visit(const StringLiteral& node) override;
	void Visit(const ArrayLiteral& node) override;
	void Visit(const SExprLiteral& node) override;
	void Visit(const BinOp& node) override;
	void Visit(const Length& node) override;

private:
	IValueReaderPtr values_;
	ElemOperation elem_operation_;
	LengthOperation length_operation_;
	Value result_;
};
