#pragma once

#include <string>

#include "IExpr.hpp"

class StringLiteral final : public IExpr {
public:
    StringLiteral(std::string value);

    const std::string& GetValue() const noexcept;

    void Accept(IExprVisitor& visitor) const override;

private:
    std::string value_;
};
