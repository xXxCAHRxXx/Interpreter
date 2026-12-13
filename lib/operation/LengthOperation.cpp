#include "LengthOperation.hpp"

#include <variant>

#include "error/TypeMismatch.hpp"

Int LengthOperation::Apply(const Value& container) const {
	return std::visit(Rules(), container);
}

Int LengthOperation::Rules::operator()(const String& container) const {
	return container.Size();
}

Int LengthOperation::Rules::operator()(const Array& container) const {
	return container.Size();
}

Int LengthOperation::Rules::operator()(const SExpr& container) const {
	return (*this)(container.GetFields());
}

template <typename Container>
Int LengthOperation::Rules::operator()(const Container&) const {
	throw TypeMismatch("length is applied to incompatible operand type");
}
