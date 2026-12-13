#pragma once

#include "operation/binary/IBinaryOperator.hpp"

class Lt final : public IBinaryOperator {
public:
	Value Apply(const Value& lhs, const Value& rhs) const override;

private:
	struct Rules final {
		bool operator()(const Int& lhs, const Int& rhs) const;
		bool operator()(const String& lhs, const String& rhs) const;
		bool operator()(const Array& lhs, const Array& rhs) const;
		bool operator()(const SExpr& lhs, const SExpr& rhs) const;

		template <typename Left, typename Right>
		bool operator()(const Left& lhs, const Right& rhs) const;
	};
};
