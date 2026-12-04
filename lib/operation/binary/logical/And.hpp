#pragma once

#include "operation/ToBoolOperation.hpp"
#include "operation/binary/IBinaryOperator.hpp"

class And final : public IBinaryOperator {
public:
    Value Apply(const Value& lhs, const Value& rhs) const override;

private:
    ToBoolOperation to_bool_operation_;
};
