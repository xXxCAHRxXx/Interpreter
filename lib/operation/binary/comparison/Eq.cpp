#include "Eq.hpp"

Value Eq::Apply(const Value& lhs, const Value& rhs) const {
    return Int(lhs == rhs);
}
