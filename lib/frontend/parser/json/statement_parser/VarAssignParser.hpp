#pragma once

#include "frontend/parser/json/statement_parser/IJsonStatementParser.hpp"

class VarAssignParser final : public IJsonStatementParser {
public:
    IStmtPtr Parse(const JsonParser& parser, const nlohmann::json& node) const override;
};
