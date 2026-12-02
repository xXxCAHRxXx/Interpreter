#pragma once

#include "IExpr.hpp"

class Length final : public IExpr {
public:
    Length(IExprPtr expr);

    IExprPtr GetExpr() const noexcept;

    void Accept(IExprVisitor& visitor) const override;

private:
    IExprPtr expr_;
};
