#include "And.hpp"

Value And::Apply(const Value& lhs, const Value& rhs) const {
	bool left = static_cast<bool>(lhs);
	bool right = static_cast<bool>(rhs);

	return Int(left && right);
}
