#pragma once

#include "value/Value.hpp"

class ToBoolOperation final {
public:
    bool Apply(const Value& value) const;

private:
    struct Rules final {
        bool operator()(const Int& value) const;

        template <typename Operand>
        bool operator()(const Operand& value) const;
    };
};
