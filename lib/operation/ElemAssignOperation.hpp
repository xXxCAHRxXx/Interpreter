#pragma once

#include "value/Value.hpp"

class ElemAssignOperation final {
public:
	void Apply(const Value& container, const Value& index, const Value& value) const;

private:
	struct Rules final {
		void operator()(const String& container, const Int& index, const Int& value) const;

		template <typename Element>
		void operator()(const String& container, const Int& index, const Element& value) const;

		template <typename Element>
		void operator()(const Array& container, const Int& index, const Element& value) const;
		template <typename Element>
		void operator()(const SExpr& container, const Int& index, const Element& value) const;

		template <typename Container, typename Index, typename Element>
		void operator()(const Container& container, const Index& index, const Element& value) const;
	};
};
