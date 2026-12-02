#include "VarAssignParser.hpp"

#include "frontend/ast/statement/VarAssign.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IStmtPtr VarAssignParser::Parse(const JsonParser& parser, const nlohmann::json& node) const {
    const nlohmann::json& body = GetField(node, "assn");

    return std::make_shared<VarAssign>(GetName(GetField(body, "dst")), parser.ParseExpression(GetField(body, "src")));
}
