#pragma once

#include <cstdint>

#include "IExpr.hpp"

class IntLiteral final : public IExpr {
public:
    IntLiteral(std::int32_t value);

    std::int32_t GetValue() const noexcept;

    void Accept(IExprVisitor& visitor) const override;

private:
    std::int32_t value_;
};
