#include <memory>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include "error/LogicError.hpp"
#include "error/SyntaxError.hpp"
#include "frontend/ast/expression/Var.hpp"
#include "frontend/ast/statement/Read.hpp"
#include "frontend/ast/statement/Skip.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/expression_parser/IntLiteralParser.hpp"
#include "frontend/parser/json/expression_parser/JsonExpressionParserRegistry.hpp"
#include "frontend/parser/json/expression_parser/VarParser.hpp"
#include "frontend/parser/json/expression_parser/factory/JsonExpressionParserRegistryFactory.hpp"
#include "frontend/parser/json/statement_parser/JsonStatementParserRegistry.hpp"
#include "frontend/parser/json/statement_parser/ReadParser.hpp"
#include "frontend/parser/json/statement_parser/SkipParser.hpp"
#include "frontend/parser/json/statement_parser/factory/JsonStatementParserRegistryFactory.hpp"
#include "operation/binary/registry/factory/BinaryOperatorRegistryFactory.hpp"

class JsonParserRegistryTest : public ::testing::Test {
protected:
	JsonParserRegistryTest()
	: parser(JsonStatementParserRegistryFactory().Create(),
	         JsonExpressionParserRegistryFactory(std::make_shared<BinaryOperatorRegistryFactory>()).Create()) { }

	JsonParser parser;
};

using JsonStatementParserRegistryTest = JsonParserRegistryTest;
using JsonExpressionParserRegistryTest = JsonParserRegistryTest;

TEST_F(JsonStatementParserRegistryTest, Parse_RegisteredStringNode_UsesItsParser) {
	JsonStatementParserRegistry registry =
	    JsonStatementParserRegistry::Builder().Add("skip", std::make_shared<SkipParser>()).Build();
	nlohmann::json node = "skip";

	IStmtPtr statement = registry.Parse(parser, node);

	EXPECT_NE(std::dynamic_pointer_cast<Skip>(statement.get()), nullptr);
}

TEST_F(JsonStatementParserRegistryTest, Parse_RegisteredObjectNode_UsesItsParser) {
	JsonStatementParserRegistry registry =
	    JsonStatementParserRegistry::Builder().Add("read", std::make_shared<ReadParser>()).Build();
	nlohmann::json node = nlohmann::json::parse(R"({"read": "n"})");

	IStmtPtr statement = registry.Parse(parser, node);

	EXPECT_NE(std::dynamic_pointer_cast<Read>(statement.get()), nullptr);
}

TEST_F(JsonStatementParserRegistryTest, Parse_ObjectWithExtraKey_UsesRegisteredKey) {
	JsonStatementParserRegistry registry =
	    JsonStatementParserRegistry::Builder().Add("read", std::make_shared<ReadParser>()).Build();
	nlohmann::json node = nlohmann::json::parse(R"({"comment": "input", "read": "n"})");

	IStmtPtr statement = registry.Parse(parser, node);

	EXPECT_NE(std::dynamic_pointer_cast<Read>(statement.get()), nullptr);
}

TEST_F(JsonStatementParserRegistryTest, Parse_UnregisteredNode_ThrowsSyntaxError) {
	JsonStatementParserRegistry registry =
	    JsonStatementParserRegistry::Builder().Add("skip", std::make_shared<SkipParser>()).Build();
	nlohmann::json node = nlohmann::json::parse(R"({"read": "n"})");

	EXPECT_THROW(registry.Parse(parser, node), SyntaxError);
}

TEST_F(JsonStatementParserRegistryTest, Parse_NumberNode_ThrowsSyntaxError) {
	JsonStatementParserRegistry registry =
	    JsonStatementParserRegistry::Builder().Add("skip", std::make_shared<SkipParser>()).Build();
	nlohmann::json node = 5;

	EXPECT_THROW(registry.Parse(parser, node), SyntaxError);
}

TEST_F(JsonStatementParserRegistryTest, Parse_EmptyRegistry_ThrowsSyntaxError) {
	JsonStatementParserRegistry registry = JsonStatementParserRegistry::Builder().Build();
	nlohmann::json node = "skip";

	EXPECT_THROW(registry.Parse(parser, node), SyntaxError);
}

TEST_F(JsonStatementParserRegistryTest, Add_DuplicateKey_ThrowsLogicError) {
	JsonStatementParserRegistry::Builder builder;
	builder.Add("skip", std::make_shared<SkipParser>());

	EXPECT_THROW(builder.Add("skip", std::make_shared<SkipParser>()), LogicError);
}

TEST_F(JsonExpressionParserRegistryTest, Parse_RegisteredNode_UsesItsParser) {
	JsonExpressionParserRegistry registry =
	    JsonExpressionParserRegistry::Builder().Add("var", std::make_shared<VarParser>()).Build();
	nlohmann::json node = nlohmann::json::parse(R"({"var": "x"})");

	IExprPtr expression = registry.Parse(parser, node);

	EXPECT_NE(std::dynamic_pointer_cast<Var>(expression.get()), nullptr);
}

TEST_F(JsonExpressionParserRegistryTest, Parse_ObjectWithExtraKey_UsesRegisteredKey) {
	JsonExpressionParserRegistry registry =
	    JsonExpressionParserRegistry::Builder().Add("var", std::make_shared<VarParser>()).Build();
	nlohmann::json node = nlohmann::json::parse(R"({"comment": "counter", "var": "x"})");

	IExprPtr expression = registry.Parse(parser, node);

	EXPECT_NE(std::dynamic_pointer_cast<Var>(expression.get()), nullptr);
}

TEST_F(JsonExpressionParserRegistryTest, Parse_UnregisteredNode_ThrowsSyntaxError) {
	JsonExpressionParserRegistry registry =
	    JsonExpressionParserRegistry::Builder().Add("var", std::make_shared<VarParser>()).Build();
	nlohmann::json node = nlohmann::json::parse(R"({"const": 1})");

	EXPECT_THROW(registry.Parse(parser, node), SyntaxError);
}

TEST_F(JsonExpressionParserRegistryTest, Parse_StringNode_ThrowsSyntaxError) {
	JsonExpressionParserRegistry registry =
	    JsonExpressionParserRegistry::Builder().Add("var", std::make_shared<VarParser>()).Build();
	nlohmann::json node = "var";

	EXPECT_THROW(registry.Parse(parser, node), SyntaxError);
}

TEST_F(JsonExpressionParserRegistryTest, Parse_EmptyRegistry_ThrowsSyntaxError) {
	JsonExpressionParserRegistry registry = JsonExpressionParserRegistry::Builder().Build();
	nlohmann::json node = nlohmann::json::parse(R"({"var": "x"})");

	EXPECT_THROW(registry.Parse(parser, node), SyntaxError);
}

TEST_F(JsonExpressionParserRegistryTest, Add_DuplicateKey_ThrowsLogicError) {
	JsonExpressionParserRegistry::Builder builder;
	builder.Add("const", std::make_shared<IntLiteralParser>());

	EXPECT_THROW(builder.Add("const", std::make_shared<IntLiteralParser>()), LogicError);
}
