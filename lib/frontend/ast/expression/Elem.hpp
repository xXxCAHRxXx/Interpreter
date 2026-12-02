#pragma once

#include "IExpr.hpp"

class Elem final : public IExpr {
public:
    Elem(IExprPtr container, IExprPtr index);

    IExprPtr GetContainer() const noexcept;
    IExprPtr GetIndex() const noexcept;

    void Accept(IExprVisitor& visitor) const override;

private:
    IExprPtr container_;
    IExprPtr index_;
};
