#include "SExprLiteralParser.hpp"

#include <string>
#include <utility>
#include <vector>

#include "error/SyntaxError.hpp"
#include "frontend/ast/expression/SExprLiteral.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IExprPtr SExprLiteralParser::Parse(const JsonParser& parser, const nlohmann::json& node) const {
	std::string name = GetName(GetField(node, "sexp"));
	const nlohmann::json& args = GetField(node, "args");
	if (!args.is_array()) {
		throw SyntaxError("S-expression arguments must be an array");
	}

	std::vector<IExprPtr> fields;
	fields.reserve(args.size());
	for (const auto& arg : args) {
		fields.push_back(parser.ParseExpression(arg));
	}

	return std::make_shared<SExprLiteral>(std::move(name), std::move(fields));
}
