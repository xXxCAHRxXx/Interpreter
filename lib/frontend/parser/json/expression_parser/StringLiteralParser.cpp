#include "StringLiteralParser.hpp"

#include <string>

#include "error/SyntaxError.hpp"
#include "frontend/ast/expression/StringLiteral.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IExprPtr StringLiteralParser::Parse(const JsonParser&, const nlohmann::json& node) const {
	const nlohmann::json& literal = GetField(node, "string");
	if (!literal.is_string()) {
		throw SyntaxError("string literal must be a string");
	}

	return std::make_shared<StringLiteral>(literal.get<std::string>());
}
