#include "JsonExpressionParserRegistryFactory.hpp"

#include <memory>
#include <utility>

#include "frontend/parser/json/expression_parser/ArrayLiteralParser.hpp"
#include "frontend/parser/json/expression_parser/BinOpParser.hpp"
#include "frontend/parser/json/expression_parser/ElemParser.hpp"
#include "frontend/parser/json/expression_parser/IntLiteralParser.hpp"
#include "frontend/parser/json/expression_parser/LengthParser.hpp"
#include "frontend/parser/json/expression_parser/SExprLiteralParser.hpp"
#include "frontend/parser/json/expression_parser/StringLiteralParser.hpp"
#include "frontend/parser/json/expression_parser/VarParser.hpp"

JsonExpressionParserRegistryFactory::JsonExpressionParserRegistryFactory(IBinaryOperatorRegistryFactoryPtr operators)
: operators_(std::move(operators)) { }

JsonExpressionParserRegistry JsonExpressionParserRegistryFactory::Create() const {
	JsonExpressionParserRegistry::Builder builder;

	builder.Add("var", std::make_shared<VarParser>())
	    .Add("const", std::make_shared<IntLiteralParser>())
	    .Add("string", std::make_shared<StringLiteralParser>())
	    .Add("array", std::make_shared<ArrayLiteralParser>())
	    .Add("sexp", std::make_shared<SExprLiteralParser>())
	    .Add("binop", std::make_shared<BinOpParser>(operators_->Create()))
	    .Add("elem", std::make_shared<ElemParser>())
	    .Add("length", std::make_shared<LengthParser>());

	return builder.Build();
}
