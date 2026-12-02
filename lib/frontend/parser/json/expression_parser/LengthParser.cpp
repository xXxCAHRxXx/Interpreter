#include "LengthParser.hpp"

#include "frontend/ast/expression/Length.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IExprPtr LengthParser::Parse(const JsonParser& parser, const nlohmann::json& node) const {
	return std::make_shared<Length>(parser.ParseExpression(GetField(node, "length")));
}
