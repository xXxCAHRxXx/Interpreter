#pragma once

#include "IExpr.hpp"
#include "value/Int.hpp"

class IntLiteral final : public IExpr {
public:
    IntLiteral(Int value);

    Int GetValue() const noexcept;

    void Accept(IExprVisitor& visitor) const override;

private:
    Int value_;
};
