#include "ElemAssignOperation.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

void ElemAssignOperation::Apply(const Value& container, const Value& index, const Value& value) const {
	std::visit(Rules(), container, index, value);
}

void ElemAssignOperation::Rules::operator()(const String& container, const Int& index, const Int& value) const {
	container[index] = value;
}

template <typename Element>
void ElemAssignOperation::Rules::operator()(const String&, const Int&, const Element&) const {
	throw TypeMismatch("string element must be an integer");
}

template <typename Element>
void ElemAssignOperation::Rules::operator()(const Array& container, const Int& index, const Element& value) const {
	container[index] = value;
}

template <typename Element>
void ElemAssignOperation::Rules::operator()(const SExpr& container, const Int& index, const Element& value) const {
	(*this)(container.GetFields(), index, value);
}

template <typename Container, typename Index, typename Element>
void ElemAssignOperation::Rules::operator()(const Container&, const Index&, const Element&) const {
	throw TypeMismatch("element assignment is applied to incompatible operand types");
}
