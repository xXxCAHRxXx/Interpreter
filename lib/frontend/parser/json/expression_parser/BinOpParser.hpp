#pragma once

#include "frontend/parser/json/expression_parser/IJsonExpressionParser.hpp"
#include "operation/binary/registry/BinaryOperatorRegistry.hpp"

class BinOpParser final : public IJsonExpressionParser {
public:
	BinOpParser(BinaryOperatorRegistry operators);

	IExprPtr Parse(const JsonParser& parser, const nlohmann::json& node) const override;

private:
	BinaryOperatorRegistry operators_;
};
