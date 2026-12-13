#pragma once

#include <variant>

#include "Array.hpp"
#include "Int.hpp"
#include "SExpr.hpp"
#include "String.hpp"

class Value final : public std::variant<Int, String, Array, SExpr> {
public:
	using variant::variant;
};
