#pragma once

#include "operation/binary/IBinaryOperator.hpp"

class Div final : public IBinaryOperator {
public:
    Value Apply(const Value& lhs, const Value& rhs) const override;
};
