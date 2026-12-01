#pragma once

#include "binary_operator/IBinaryOperator.hpp"

template <class Operator>
class Negated final : public IBinaryOperator {
public:
    Value Apply(const Value& lhs, const Value& rhs) const override;

private:
    Operator operator_;
};

template <class Operator>
Value Negated<Operator>::Apply(const Value& lhs, const Value& rhs) const {
    return Int(!static_cast<bool>(operator_.Apply(lhs, rhs)));
}
