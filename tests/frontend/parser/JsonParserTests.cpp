#include <memory>
#include <sstream>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include "error/SyntaxError.hpp"
#include "frontend/ast/expression/ArrayLiteral.hpp"
#include "frontend/ast/expression/BinOp.hpp"
#include "frontend/ast/expression/Elem.hpp"
#include "frontend/ast/expression/IntLiteral.hpp"
#include "frontend/ast/expression/Length.hpp"
#include "frontend/ast/expression/StringLiteral.hpp"
#include "frontend/ast/expression/Var.hpp"
#include "frontend/ast/statement/Block.hpp"
#include "frontend/ast/statement/DoWhile.hpp"
#include "frontend/ast/statement/ElemAssign.hpp"
#include "frontend/ast/statement/If.hpp"
#include "frontend/ast/statement/Read.hpp"
#include "frontend/ast/statement/Skip.hpp"
#include "frontend/ast/statement/VarAssign.hpp"
#include "frontend/ast/statement/While.hpp"
#include "frontend/ast/statement/Write.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/expression_parser/factory/JsonExpressionParserRegistryFactory.hpp"
#include "frontend/parser/json/statement_parser/factory/JsonStatementParserRegistryFactory.hpp"
#include "operation/binary/registry/factory/BinaryOperatorRegistryFactory.hpp"
#include "value/Value.hpp"

class JsonParserTest : public ::testing::Test {
protected:
	JsonParserTest()
	: parser(JsonStatementParserRegistryFactory().Create(),
	         JsonExpressionParserRegistryFactory(std::make_shared<BinaryOperatorRegistryFactory>()).Create()) { }

	JsonParser parser;
};

TEST_F(JsonParserTest, Parse_SkipString_ReturnsSkip) {
	std::istringstream program(R"("skip")");

	IStmtPtr statement = parser.Parse(program);

	EXPECT_NE(std::dynamic_pointer_cast<Skip>(statement.get()), nullptr);
}

TEST_F(JsonParserTest, Parse_WriteObject_ReturnsWrite) {
	std::istringstream program(R"({"write": {"const": 1}})");

	IStmtPtr statement = parser.Parse(program);

	EXPECT_NE(std::dynamic_pointer_cast<Write>(statement.get()), nullptr);
}

TEST_F(JsonParserTest, Parse_InvalidJson_ThrowsSyntaxError) {
	std::istringstream program("{not-json}");

	EXPECT_THROW(parser.Parse(program), SyntaxError);
}

TEST_F(JsonParserTest, Parse_EmptyInput_ThrowsSyntaxError) {
	std::istringstream program("");

	EXPECT_THROW(parser.Parse(program), SyntaxError);
}

TEST_F(JsonParserTest, Parse_UnknownStatement_ThrowsSyntaxError) {
	std::istringstream program(R"({"jump": "start"})");

	EXPECT_THROW(parser.Parse(program), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_Assign_ReturnsVarAssignWithNameAndValue) {
	nlohmann::json node = nlohmann::json::parse(R"({"assn": {"dst": "x", "src": {"const": 5}}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto assign = std::dynamic_pointer_cast<VarAssign>(statement.get());
	ASSERT_NE(assign, nullptr);
	EXPECT_EQ(assign->GetName(), "x");
	EXPECT_NE(std::dynamic_pointer_cast<IntLiteral>(assign->GetValue().get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_AssignWithNumericName_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"assn": {"dst": 1, "src": {"const": 5}}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_AssignWithoutSource_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"assn": {"dst": "x"}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_Set_ReturnsElemAssignWithContainerIndexAndValue) {
	nlohmann::json node =
	    nlohmann::json::parse(R"({"set": {"dst": {"var": "a"}, "idx": {"const": 0}, "value": {"string": "x"}}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto assign = std::dynamic_pointer_cast<ElemAssign>(statement.get());
	ASSERT_NE(assign, nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(assign->GetContainer().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<IntLiteral>(assign->GetIndex().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<StringLiteral>(assign->GetValue().get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_SetWithNameAsContainer_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"set": {"dst": "a", "idx": {"const": 0}, "value": {"const": 1}}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_SetWithoutValue_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"set": {"dst": {"var": "a"}, "idx": {"const": 0}}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_Read_ReturnsReadWithName) {
	nlohmann::json node = nlohmann::json::parse(R"({"read": "n"})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto read = std::dynamic_pointer_cast<Read>(statement.get());
	ASSERT_NE(read, nullptr);
	EXPECT_EQ(read->GetName(), "n");
}

TEST_F(JsonParserTest, ParseStatement_ReadWithVariableNode_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"read": {"var": "n"}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_Write_ReturnsWriteWithExpression) {
	nlohmann::json node = nlohmann::json::parse(R"({"write": {"var": "x"}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto write = std::dynamic_pointer_cast<Write>(statement.get());
	ASSERT_NE(write, nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(write->GetExpr().get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_WriteWithStatement_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"write": "skip"})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_If_ReturnsIfWithConditionAndBothBranches) {
	nlohmann::json node =
	    nlohmann::json::parse(R"({"if": {"cond": {"var": "x"}, "then": {"write": {"const": 1}}, "else": "skip"}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto branch = std::dynamic_pointer_cast<If>(statement.get());
	ASSERT_NE(branch, nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(branch->GetCond().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Write>(branch->GetThenBranch().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Skip>(branch->GetElseBranch().get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_IfWithoutElse_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"if": {"cond": {"var": "x"}, "then": "skip"}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_While_ReturnsWhileWithConditionAndBody) {
	nlohmann::json node = nlohmann::json::parse(R"({"while": {"cond": {"var": "x"}, "body": "skip"}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto loop = std::dynamic_pointer_cast<While>(statement.get());
	ASSERT_NE(loop, nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(loop->GetCond().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Skip>(loop->GetBody().get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_WhileWithoutBody_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"while": {"cond": {"var": "x"}}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_DoWhile_ReturnsDoWhileWithBodyAndCondition) {
	nlohmann::json node = nlohmann::json::parse(R"({"do": {"body": "skip", "cond": {"var": "x"}}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto loop = std::dynamic_pointer_cast<DoWhile>(statement.get());
	ASSERT_NE(loop, nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Skip>(loop->GetBody().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(loop->GetCond().get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_DoWhileWithoutCondition_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"do": {"body": "skip"}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_Sequence_ReturnsBlockWithBothStatements) {
	nlohmann::json node = nlohmann::json::parse(R"({"seq": {"left": {"read": "x"}, "right": "skip"}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto block = std::dynamic_pointer_cast<Block>(statement.get());
	ASSERT_NE(block, nullptr);
	ASSERT_EQ(block->GetStatements().size(), 2u);
	EXPECT_NE(std::dynamic_pointer_cast<Read>(block->GetStatements()[0].get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Skip>(block->GetStatements()[1].get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_RightNestedSequences_FlattensIntoBlockInOrder) {
	nlohmann::json node = nlohmann::json::parse(R"({"seq": {
		"left": {"read": "x"},
		"right": {"seq": {"left": {"write": {"var": "x"}}, "right": "skip"}}
	}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto block = std::dynamic_pointer_cast<Block>(statement.get());
	ASSERT_NE(block, nullptr);
	ASSERT_EQ(block->GetStatements().size(), 3u);
	EXPECT_NE(std::dynamic_pointer_cast<Read>(block->GetStatements()[0].get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Write>(block->GetStatements()[1].get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Skip>(block->GetStatements()[2].get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_LeftNestedSequences_FlattensIntoBlockInOrder) {
	nlohmann::json node = nlohmann::json::parse(R"({"seq": {
		"left": {"seq": {"left": {"read": "x"}, "right": {"write": {"var": "x"}}}},
		"right": "skip"
	}})");

	IStmtPtr statement = parser.ParseStatement(node);

	auto block = std::dynamic_pointer_cast<Block>(statement.get());
	ASSERT_NE(block, nullptr);
	ASSERT_EQ(block->GetStatements().size(), 3u);
	EXPECT_NE(std::dynamic_pointer_cast<Read>(block->GetStatements()[0].get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Write>(block->GetStatements()[1].get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Skip>(block->GetStatements()[2].get()), nullptr);
}

TEST_F(JsonParserTest, ParseStatement_SequenceWithoutRight_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"seq": {"left": "skip"}})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_EmptyObject_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::object();

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_UnknownString_ThrowsSyntaxError) {
	nlohmann::json node = "jump";

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseStatement_ExpressionNode_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"const": 1})");

	EXPECT_THROW(parser.ParseStatement(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_Var_ReturnsVarWithName) {
	nlohmann::json node = nlohmann::json::parse(R"({"var": "x"})");

	IExprPtr expression = parser.ParseExpression(node);

	auto variable = std::dynamic_pointer_cast<Var>(expression.get());
	ASSERT_NE(variable, nullptr);
	EXPECT_EQ(variable->GetName(), "x");
}

TEST_F(JsonParserTest, ParseExpression_VarWithNumericName_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"var": 1})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_Const_ReturnsIntLiteralWithValue) {
	nlohmann::json node = nlohmann::json::parse(R"({"const": 5})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<IntLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	EXPECT_EQ(literal->GetValue(), 5);
}

TEST_F(JsonParserTest, ParseExpression_NegativeConst_ReturnsNegativeValue) {
	nlohmann::json node = nlohmann::json::parse(R"({"const": -5})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<IntLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	EXPECT_EQ(literal->GetValue(), -5);
}

TEST_F(JsonParserTest, ParseExpression_FractionalConst_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"const": 1.5})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_StringConst_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"const": "5"})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_String_ReturnsStringLiteralWithText) {
	nlohmann::json node = nlohmann::json::parse(R"({"string": "ab"})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<StringLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	EXPECT_EQ(literal->GetValue(), "ab");
}

TEST_F(JsonParserTest, ParseExpression_EmptyString_ReturnsEmptyText) {
	nlohmann::json node = nlohmann::json::parse(R"({"string": ""})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<StringLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	EXPECT_EQ(literal->GetValue(), "");
}

TEST_F(JsonParserTest, ParseExpression_StringWithJsonEscapes_DecodesEscapes) {
	nlohmann::json node = nlohmann::json::parse(R"({"string": "a\"b\n"})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<StringLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	EXPECT_EQ(literal->GetValue(), "a\"b\n");
}

TEST_F(JsonParserTest, ParseExpression_NumericString_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"string": 5})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_Array_ReturnsElementsInOrder) {
	nlohmann::json node = nlohmann::json::parse(R"({"array": [{"const": 1}, {"string": "ab"}, {"var": "x"}]})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<ArrayLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	ASSERT_EQ(literal->GetElements().size(), 3u);
	EXPECT_NE(std::dynamic_pointer_cast<IntLiteral>(literal->GetElements()[0].get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<StringLiteral>(literal->GetElements()[1].get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(literal->GetElements()[2].get()), nullptr);
}

TEST_F(JsonParserTest, ParseExpression_EmptyArray_ReturnsNoElements) {
	nlohmann::json node = nlohmann::json::parse(R"({"array": []})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<ArrayLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	EXPECT_TRUE(literal->GetElements().empty());
}

TEST_F(JsonParserTest, ParseExpression_NestedArray_ReturnsNestedArrayLiteral) {
	nlohmann::json node = nlohmann::json::parse(R"({"array": [{"array": [{"const": 1}]}]})");

	IExprPtr expression = parser.ParseExpression(node);

	auto literal = std::dynamic_pointer_cast<ArrayLiteral>(expression.get());
	ASSERT_NE(literal, nullptr);
	ASSERT_EQ(literal->GetElements().size(), 1u);
	EXPECT_NE(std::dynamic_pointer_cast<ArrayLiteral>(literal->GetElements()[0].get()), nullptr);
}

TEST_F(JsonParserTest, ParseExpression_ArrayOfNumber_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"array": 5})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_ArrayWithRawNumber_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"array": [1]})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_BinOp_ReturnsBinOpWithOperatorAndOperands) {
	nlohmann::json node = nlohmann::json::parse(R"({"binop": "-", "left": {"const": 7}, "right": {"var": "x"}})");

	IExprPtr expression = parser.ParseExpression(node);

	auto binary = std::dynamic_pointer_cast<BinOp>(expression.get());
	ASSERT_NE(binary, nullptr);
	EXPECT_EQ(binary->GetOperator()->Apply(Int(7), Int(3)), Value(Int(4)));
	EXPECT_NE(std::dynamic_pointer_cast<IntLiteral>(binary->GetLhs().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(binary->GetRhs().get()), nullptr);
}

TEST_F(JsonParserTest, ParseExpression_UnknownOperator_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"binop": "^", "left": {"const": 2}, "right": {"const": 3}})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_BinOpWithoutRight_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"binop": "+", "left": {"const": 2}})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_Elem_ReturnsElemWithContainerAndIndex) {
	nlohmann::json node = nlohmann::json::parse(R"({"elem": {"var": "a"}, "index": {"const": 0}})");

	IExprPtr expression = parser.ParseExpression(node);

	auto element = std::dynamic_pointer_cast<Elem>(expression.get());
	ASSERT_NE(element, nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(element->GetContainer().get()), nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<IntLiteral>(element->GetIndex().get()), nullptr);
}

TEST_F(JsonParserTest, ParseExpression_ElemWithoutIndex_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"elem": {"var": "a"}})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_Length_ReturnsLengthWithExpression) {
	nlohmann::json node = nlohmann::json::parse(R"({"length": {"var": "a"}})");

	IExprPtr expression = parser.ParseExpression(node);

	auto length = std::dynamic_pointer_cast<Length>(expression.get());
	ASSERT_NE(length, nullptr);
	EXPECT_NE(std::dynamic_pointer_cast<Var>(length->GetExpr().get()), nullptr);
}

TEST_F(JsonParserTest, ParseExpression_LengthOfName_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"length": "a"})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_BareString_ThrowsSyntaxError) {
	nlohmann::json node = "x";

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_UnknownNode_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"unknown": 1})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}

TEST_F(JsonParserTest, ParseExpression_StatementNode_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"read": "x"})");

	EXPECT_THROW(parser.ParseExpression(node), SyntaxError);
}
