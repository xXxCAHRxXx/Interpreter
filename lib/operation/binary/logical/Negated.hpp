#pragma once

#include "operation/ToBoolOperation.hpp"
#include "operation/binary/IBinaryOperator.hpp"

template <class Operator>
class Negated final : public IBinaryOperator {
public:
    Value Apply(const Value& lhs, const Value& rhs) const override;

private:
    Operator operator_;
    ToBoolOperation to_bool_operation_;
};

template <class Operator>
Value Negated<Operator>::Apply(const Value& lhs, const Value& rhs) const {
    return Int(!to_bool_operation_.Apply(operator_.Apply(lhs, rhs)));
}
