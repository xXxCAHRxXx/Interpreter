#pragma once

#include "operation/binary/IBinaryOperator.hpp"

template <class Operator>
class Swapped final : public IBinaryOperator {
public:
    Value Apply(const Value& lhs, const Value& rhs) const override;

private:
    Operator operator_;
};

template <class Operator>
Value Swapped<Operator>::Apply(const Value& lhs, const Value& rhs) const {
    return operator_.Apply(rhs, lhs);
}
