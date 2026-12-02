#pragma once

#include <gsl/pointers>

#include "IExpressionEvaluator.hpp"
#include "backend/runtime/environment/IValueReader.hpp"
#include "frontend/ast/expression/IExpr.hpp"
#include "frontend/ast/expression/visitor/IExprVisitor.hpp"
#include "value/Value.hpp"

class ExpressionEvaluator final : public IExprVisitor, public IExpressionEvaluator {
public:
    ExpressionEvaluator(IValueReaderPtr values);

    Value Evaluate(IExprPtr expr) override;

    void Visit(const Var& node) override;
    void Visit(const IntLiteral& node) override;
    void Visit(const StringLiteral& node) override;
    void Visit(const ArrayLiteral& node) override;
    void Visit(const BinOp& node) override;
    void Visit(const Elem& node) override;
    void Visit(const Length& node) override;

private:
    struct ElemRules final {
        Value operator()(const String& container, const Int& index) const;
        Value operator()(const Array& container, const Int& index) const;

        template <typename Container, typename Index>
        Value operator()(const Container& container, const Index& index) const;
    };

    struct LengthRules final {
        Value operator()(const String& container) const;
        Value operator()(const Array& container) const;

        template <typename Container>
        Value operator()(const Container& container) const;
    };

    IValueReaderPtr values_;
    Value result_;
};
