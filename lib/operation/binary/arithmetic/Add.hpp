#pragma once

#include "operation/binary/IBinaryOperator.hpp"

class Add final : public IBinaryOperator {
public:
    Value Apply(const Value& lhs, const Value& rhs) const override;

private:
    struct Rules final {
        Value operator()(const Int& lhs, const Int& rhs) const;
        Value operator()(const String& lhs, const String& rhs) const;
        Value operator()(const Int& lhs, const String& rhs) const;
        Value operator()(const String& lhs, const Int& rhs) const;

        template <typename Left, typename Right>
        Value operator()(const Left& lhs, const Right& rhs) const;
    };
};
