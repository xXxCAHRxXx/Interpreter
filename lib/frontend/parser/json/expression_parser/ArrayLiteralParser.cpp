#include "ArrayLiteralParser.hpp"

#include <utility>
#include <vector>

#include "error/SyntaxError.hpp"
#include "frontend/ast/expression/ArrayLiteral.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IExprPtr ArrayLiteralParser::Parse(const JsonParser& parser, const nlohmann::json& node) const {
	const nlohmann::json& literal = GetField(node, "array");
	if (!literal.is_array()) {
		throw SyntaxError("array literal must be an array");
	}

	std::vector<IExprPtr> elements;
	for (const auto& element : literal) {
		elements.push_back(parser.ParseExpression(element));
	}

	return std::make_shared<ArrayLiteral>(std::move(elements));
}
