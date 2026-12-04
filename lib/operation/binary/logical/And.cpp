#include "And.hpp"

Value And::Apply(const Value& lhs, const Value& rhs) const {
    bool left = to_bool_operation_.Apply(lhs);
    bool right = to_bool_operation_.Apply(rhs);

    return Int(left && right);
}
