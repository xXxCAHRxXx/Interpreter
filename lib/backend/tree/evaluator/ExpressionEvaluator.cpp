#include "ExpressionEvaluator.hpp"

#include <utility>
#include <variant>
#include <vector>

#include "error/TypeMismatch.hpp"
#include "frontend/ast/expression/ArrayLiteral.hpp"
#include "frontend/ast/expression/BinOp.hpp"
#include "frontend/ast/expression/Elem.hpp"
#include "frontend/ast/expression/IntLiteral.hpp"
#include "frontend/ast/expression/Length.hpp"
#include "frontend/ast/expression/StringLiteral.hpp"
#include "frontend/ast/expression/Var.hpp"

ExpressionEvaluator::ExpressionEvaluator(IValueStorePtr values)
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
    result_ = std::visit(ElemRules(), container, index);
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

void ExpressionEvaluator::Visit(const BinOp& node) {
    Value lhs = Evaluate(node.GetLhs());
    Value rhs = Evaluate(node.GetRhs());
    result_ = node.GetOperator()->Apply(lhs, rhs);
}

void ExpressionEvaluator::Visit(const Length& node) {
    Value container = Evaluate(node.GetExpr());
    result_ = std::visit(LengthRules(), container);
}

Value ExpressionEvaluator::ElemRules::operator()(const String& container, const Int& index) const {
    return Int(container[index]);
}

Value ExpressionEvaluator::ElemRules::operator()(const Array& container, const Int& index) const {
    return container[index];
}

template <typename Container, typename Index>
Value ExpressionEvaluator::ElemRules::operator()(const Container&, const Index&) const {
    throw TypeMismatch("element access is applied to incompatible operand types");
}

Value ExpressionEvaluator::LengthRules::operator()(const String& container) const {
    return Int(container.Size());
}

Value ExpressionEvaluator::LengthRules::operator()(const Array& container) const {
    return Int(container.Size());
}

template <typename Container>
Value ExpressionEvaluator::LengthRules::operator()(const Container&) const {
    throw TypeMismatch("length is applied to incompatible operand type");
}
