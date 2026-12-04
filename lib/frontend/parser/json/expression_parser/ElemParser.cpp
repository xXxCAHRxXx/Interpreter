#include "ElemParser.hpp"

#include "frontend/ast/expression/Elem.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IExprPtr ElemParser::Parse(const JsonParser& parser, const nlohmann::json& node) const {
	return std::make_shared<Elem>(parser.ParseExpression(GetField(node, "elem")),
	                              parser.ParseExpression(GetField(node, "index")));
}
