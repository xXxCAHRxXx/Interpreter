#include "ElemAssignParser.hpp"

#include "frontend/ast/statement/ElemAssign.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IStmtPtr ElemAssignParser::Parse(const JsonParser& parser, const nlohmann::json& node) const {
	const nlohmann::json& body = GetField(node, "set");

	return std::make_shared<ElemAssign>(parser.ParseExpression(GetField(body, "dst")),
	                                    parser.ParseExpression(GetField(body, "idx")),
	                                    parser.ParseExpression(GetField(body, "value")));
}
