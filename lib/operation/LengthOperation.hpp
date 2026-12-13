#pragma once

#include "value/Value.hpp"

class LengthOperation final {
public:
	Int Apply(const Value& container) const;

private:
	struct Rules final {
		Int operator()(const String& container) const;
		Int operator()(const Array& container) const;
		Int operator()(const SExpr& container) const;

		template <typename Container>
		Int operator()(const Container& container) const;
	};
};
