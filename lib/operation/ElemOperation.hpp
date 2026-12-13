#pragma once

#include "value/Value.hpp"

class ElemOperation final {
public:
	Value Apply(const Value& container, const Value& index) const;

private:
	struct Rules final {
		Value operator()(const String& container, const Int& index) const;
		Value operator()(const Array& container, const Int& index) const;
		Value operator()(const SExpr& container, const Int& index) const;

		template <typename Container, typename Index>
		Value operator()(const Container& container, const Index& index) const;
	};
};
