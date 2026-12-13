#include "Lt.hpp"

#include <ranges>
#include <variant>

#include "error/TypeMismatch.hpp"

Value Lt::Apply(const Value& lhs, const Value& rhs) const {
	return Int(std::visit(Rules(), lhs, rhs));
}

bool Lt::Rules::operator()(const Int& lhs, const Int& rhs) const {
	return lhs < rhs;
}

bool Lt::Rules::operator()(const String& lhs, const String& rhs) const {
	return lhs < rhs;
}

bool Lt::Rules::operator()(const Array& lhs, const Array& rhs) const {
	if (lhs.Size() != rhs.Size()) {
		return lhs.Size() < rhs.Size();
	}

	for (auto [left, right] : std::views::zip(lhs, rhs)) {
		if (left != right) {
			return std::visit(*this, left, right);
		}
	}

	return false;
}

bool Lt::Rules::operator()(const SExpr& lhs, const SExpr& rhs) const {
	if (lhs.GetName() != rhs.GetName()) {
		return lhs.GetName() < rhs.GetName();
	}

	return (*this)(lhs.GetFields(), rhs.GetFields());
}

template <typename Left, typename Right>
bool Lt::Rules::operator()(const Left&, const Right&) const {
	throw TypeMismatch("binary operation Lt is applied to incompatible operand types");
}
