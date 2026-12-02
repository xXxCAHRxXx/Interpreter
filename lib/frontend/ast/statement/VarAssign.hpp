#pragma once

#include <string>

#include "frontend/ast/expression/IExpr.hpp"
#include "frontend/ast/statement/IStmt.hpp"

class VarAssign final : public IStmt {
public:
    VarAssign(std::string name, IExprPtr value);

    const std::string& GetName() const noexcept;
    IExprPtr GetValue() const noexcept;

    void Accept(IStmtVisitor& visitor) const override;

private:
    std::string name_;
    IExprPtr value_;
};
