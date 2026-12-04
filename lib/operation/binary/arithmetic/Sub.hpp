#pragma once

#include "operation/binary/IBinaryOperator.hpp"

class Sub final : public IBinaryOperator {
public:
    Value Apply(const Value& lhs, const Value& rhs) const override;
};
