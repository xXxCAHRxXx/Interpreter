#pragma once

#include "frontend/ast/expression/IExpr.hpp"
#include "frontend/ast/statement/IStmt.hpp"

class ElemAssign final : public IStmt {
public:
    ElemAssign(IExprPtr container, IExprPtr index, IExprPtr value);

    IExprPtr GetContainer() const noexcept;
    IExprPtr GetIndex() const noexcept;
    IExprPtr GetValue() const noexcept;

    void Accept(IStmtVisitor& visitor) const override;

private:
    IExprPtr container_;
    IExprPtr index_;
    IExprPtr value_;
};
