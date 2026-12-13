#include "ElemOperation.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

Value ElemOperation::Apply(const Value& container, const Value& index) const {
	return std::visit(Rules(), container, index);
}

Value ElemOperation::Rules::operator()(const String& container, const Int& index) const {
	return Int(container[index]);
}

Value ElemOperation::Rules::operator()(const Array& container, const Int& index) const {
	return container[index];
}

Value ElemOperation::Rules::operator()(const SExpr& container, const Int& index) const {
	return (*this)(container.GetFields(), index);
}

template <typename Container, typename Index>
Value ElemOperation::Rules::operator()(const Container&, const Index&) const {
	throw TypeMismatch("element access is applied to incompatible operand types");
}
