#pragma once

#include <vector>

#include "IExpr.hpp"

class ArrayLiteral final : public IExpr {
public:
    ArrayLiteral(std::vector<IExprPtr> elements);

    const std::vector<IExprPtr>& GetElements() const noexcept;

    void Accept(IExprVisitor& visitor) const override;

private:
    std::vector<IExprPtr> elements_;
};
