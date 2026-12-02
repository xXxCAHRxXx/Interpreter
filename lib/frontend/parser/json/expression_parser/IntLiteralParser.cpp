#include "IntLiteralParser.hpp"

#include <cstdint>

#include "error/SyntaxError.hpp"
#include "frontend/ast/expression/IntLiteral.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

IExprPtr IntLiteralParser::Parse(const JsonParser&, const nlohmann::json& node) const {
    const nlohmann::json& literal = GetField(node, "const");
    if (!literal.is_number_integer()) {
        throw SyntaxError("constant must be an integer");
    }

    return std::make_shared<IntLiteral>(Int(literal.get<std::int32_t>()));
}
