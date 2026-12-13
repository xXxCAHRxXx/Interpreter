#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include "backend/runtime/io/StreamInput.hpp"
#include "backend/runtime/io/StreamOutput.hpp"
#include "error/DivisionByZero.hpp"
#include "error/IndexOutOfBounds.hpp"
#include "error/InvalidCharCode.hpp"
#include "error/InvalidInput.hpp"
#include "error/SyntaxError.hpp"
#include "error/TypeMismatch.hpp"
#include "error/UndefinedVariable.hpp"
#include "frontend/parser/json/JsonParser.hpp"
#include "frontend/parser/json/expression_parser/factory/JsonExpressionParserRegistryFactory.hpp"
#include "frontend/parser/json/statement_parser/factory/JsonStatementParserRegistryFactory.hpp"
#include "interpreter/factory/BytecodeInterpreterFactory.hpp"
#include "interpreter/factory/TreeInterpreterFactory.hpp"
#include "operation/binary/registry/factory/BinaryOperatorRegistryFactory.hpp"

namespace node {

nlohmann::json Const(std::int32_t value) {
	return {{"const", value}};
}

nlohmann::json String(const std::string& text) {
	return {{"string", text}};
}

nlohmann::json Array(std::vector<nlohmann::json> elements) {
	return {{"array", std::move(elements)}};
}

nlohmann::json SExpr(const std::string& name, std::vector<nlohmann::json> fields = {}) {
	return {{"sexp", name}, {"args", std::move(fields)}};
}

nlohmann::json Var(const std::string& name) {
	return {{"var", name}};
}

nlohmann::json BinOp(const std::string& op, nlohmann::json lhs, nlohmann::json rhs) {
	return {{"binop", op}, {"left", std::move(lhs)}, {"right", std::move(rhs)}};
}

nlohmann::json Elem(nlohmann::json container, nlohmann::json index) {
	return {{"elem", std::move(container)}, {"index", std::move(index)}};
}

nlohmann::json Length(nlohmann::json container) {
	return {{"length", std::move(container)}};
}

nlohmann::json Skip() {
	return "skip";
}

nlohmann::json Assign(const std::string& name, nlohmann::json value) {
	return {{"assn", {{"dst", name}, {"src", std::move(value)}}}};
}

nlohmann::json Set(nlohmann::json container, nlohmann::json index, nlohmann::json value) {
	return {{"set", {{"dst", std::move(container)}, {"idx", std::move(index)}, {"value", std::move(value)}}}};
}

nlohmann::json Read(const std::string& name) {
	return {{"read", name}};
}

nlohmann::json Write(nlohmann::json value) {
	return {{"write", std::move(value)}};
}

nlohmann::json If(nlohmann::json cond, nlohmann::json then_branch, nlohmann::json else_branch) {
	return {{"if", {{"cond", std::move(cond)}, {"then", std::move(then_branch)}, {"else", std::move(else_branch)}}}};
}

nlohmann::json While(nlohmann::json cond, nlohmann::json body) {
	return {{"while", {{"cond", std::move(cond)}, {"body", std::move(body)}}}};
}

nlohmann::json DoWhile(nlohmann::json body, nlohmann::json cond) {
	return {{"do", {{"body", std::move(body)}, {"cond", std::move(cond)}}}};
}

nlohmann::json Seq(std::vector<nlohmann::json> statements) {
	nlohmann::json result = std::move(statements.back());
	statements.pop_back();

	while (!statements.empty()) {
		result = {{"seq", {{"left", std::move(statements.back())}, {"right", std::move(result)}}}};
		statements.pop_back();
	}

	return result;
}

}

using InterpreterFactoryCreator = IInterpreterFactoryPtr (*)(IParserPtr, IInputPtr, IOutputPtr);

IInterpreterFactoryPtr CreateTreeInterpreterFactory(IParserPtr parser, IInputPtr input, IOutputPtr output) {
	return std::make_shared<TreeInterpreterFactory>(std::move(parser), std::move(input), std::move(output));
}

IInterpreterFactoryPtr CreateBytecodeInterpreterFactory(IParserPtr parser, IInputPtr input, IOutputPtr output) {
	return std::make_shared<BytecodeInterpreterFactory>(std::move(parser), std::move(input), std::move(output));
}

class InterpreterTest : public ::testing::TestWithParam<InterpreterFactoryCreator> {
protected:
	void Run(const std::string& program) {
		std::istringstream source(program);
		IInterpreterFactoryPtr factory =
		    GetParam()(CreateParser(), std::make_shared<StreamInput>(input), std::make_shared<StreamOutput>(output));

		factory->Create()->Run(source);
	}

	void Run(const nlohmann::json& program) {
		Run(program.dump());
	}

	static IParserPtr CreateParser() {
		JsonExpressionParserRegistryFactory expressions(std::make_shared<BinaryOperatorRegistryFactory>());

		return std::make_shared<JsonParser>(JsonStatementParserRegistryFactory().Create(), expressions.Create());
	}

	std::istringstream input;
	std::ostringstream output;
};

TEST_P(InterpreterTest, Run_WriteConstant_WritesConstant) {
	nlohmann::json program = node::Write(node::Const(42));

	Run(program);

	EXPECT_EQ(output.str(), "42\n");
}

TEST_P(InterpreterTest, Run_ReadThenWrite_EchoesInput) {
	input.str("17");
	nlohmann::json program = node::Seq({node::Read("x"), node::Write(node::Var("x"))});

	Run(program);

	EXPECT_EQ(output.str(), "17\n");
}

TEST_P(InterpreterTest, Run_SeveralReads_ReadsInputInOrder) {
	input.str("10 3");
	nlohmann::json program =
	    node::Seq({node::Read("a"), node::Read("b"), node::Write(node::BinOp("-", node::Var("a"), node::Var("b")))});

	Run(program);

	EXPECT_EQ(output.str(), "7\n");
}

TEST_P(InterpreterTest, Run_ArithmeticExpression_WritesResult) {
	nlohmann::json program =
	    node::Write(node::BinOp("-",
	                            node::BinOp("*", node::BinOp("+", node::Const(2), node::Const(3)), node::Const(4)),
	                            node::BinOp("/", node::Const(6), node::Const(2))));

	Run(program);

	EXPECT_EQ(output.str(), "17\n");
}

TEST_P(InterpreterTest, Run_Comparisons_WriteOneOrZero) {
	nlohmann::json program = node::Seq({node::Write(node::BinOp("<", node::Const(1), node::Const(2))),
	                                    node::Write(node::BinOp("<=", node::Const(2), node::Const(2))),
	                                    node::Write(node::BinOp(">", node::Const(3), node::Const(4))),
	                                    node::Write(node::BinOp(">=", node::Const(4), node::Const(5))),
	                                    node::Write(node::BinOp("==", node::Const(5), node::Const(5))),
	                                    node::Write(node::BinOp("!=", node::Const(5), node::Const(5)))});

	Run(program);

	EXPECT_EQ(output.str(), "1\n1\n0\n0\n1\n0\n");
}

TEST_P(InterpreterTest, Run_LogicalOperators_WriteOneOrZero) {
	nlohmann::json program = node::Seq({node::Write(node::BinOp("&&", node::Const(1), node::Const(0))),
	                                    node::Write(node::BinOp("&&", node::Const(2), node::Const(3))),
	                                    node::Write(node::BinOp("!!", node::Const(0), node::Const(0))),
	                                    node::Write(node::BinOp("!!", node::Const(0), node::Const(5)))});

	Run(program);

	EXPECT_EQ(output.str(), "0\n1\n0\n1\n");
}

TEST_P(InterpreterTest, Run_Reassignment_WritesLatestValue) {
	nlohmann::json program = node::Seq({node::Assign("x", node::Const(1)),
	                                    node::Assign("x", node::BinOp("+", node::Var("x"), node::Const(1))),
	                                    node::Write(node::Var("x"))});

	Run(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_P(InterpreterTest, Run_IfWithTrueCondition_ExecutesThenBranch) {
	nlohmann::json program = node::If(node::Const(1), node::Write(node::Const(1)), node::Write(node::Const(2)));

	Run(program);

	EXPECT_EQ(output.str(), "1\n");
}

TEST_P(InterpreterTest, Run_IfWithFalseCondition_ExecutesElseBranch) {
	nlohmann::json program = node::If(node::Const(0), node::Write(node::Const(1)), node::Write(node::Const(2)));

	Run(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_P(InterpreterTest, Run_ElifChain_ExecutesMatchingBranch) {
	input.str("7");
	nlohmann::json program = node::Seq({node::Read("x"),
	                                    node::If(node::BinOp("<", node::Var("x"), node::Const(3)),
	                                             node::Write(node::Const(1)),
	                                             node::If(node::BinOp("==", node::Var("x"), node::Const(7)),
	                                                      node::Write(node::Const(2)),
	                                                      node::Write(node::Const(3))))});

	Run(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_P(InterpreterTest, Run_FactorialProgram_WritesFactorial) {
	input.str("5");
	nlohmann::json program =
	    node::Seq({node::Read("n"),
	               node::Assign("f", node::Const(1)),
	               node::While(node::BinOp(">", node::Var("n"), node::Const(0)),
	                           node::Seq({node::Assign("f", node::BinOp("*", node::Var("f"), node::Var("n"))),
	                                      node::Assign("n", node::BinOp("-", node::Var("n"), node::Const(1)))})),
	               node::Write(node::Var("f"))});

	Run(program);

	EXPECT_EQ(output.str(), "120\n");
}

TEST_P(InterpreterTest, Run_GcdProgram_WritesGreatestCommonDivisor) {
	input.str("48 18");
	nlohmann::json program =
	    node::Seq({node::Read("a"),
	               node::Read("b"),
	               node::While(node::BinOp("!=", node::Var("b"), node::Const(0)),
	                           node::Seq({node::Assign("t", node::BinOp("%", node::Var("a"), node::Var("b"))),
	                                      node::Assign("a", node::Var("b")),
	                                      node::Assign("b", node::Var("t"))})),
	               node::Write(node::Var("a"))});

	Run(program);

	EXPECT_EQ(output.str(), "6\n");
}

TEST_P(InterpreterTest, Run_FibonacciProgram_WritesSequence) {
	input.str("10");
	nlohmann::json program =
	    node::Seq({node::Read("n"),
	               node::Assign("a", node::Const(0)),
	               node::Assign("b", node::Const(1)),
	               node::Assign("i", node::Const(0)),
	               node::While(node::BinOp("<", node::Var("i"), node::Var("n")),
	                           node::Seq({node::Write(node::Var("a")),
	                                      node::Assign("t", node::BinOp("+", node::Var("a"), node::Var("b"))),
	                                      node::Assign("a", node::Var("b")),
	                                      node::Assign("b", node::Var("t")),
	                                      node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1)))}))});

	Run(program);

	EXPECT_EQ(output.str(), "0\n1\n1\n2\n3\n5\n8\n13\n21\n34\n");
}

TEST_P(InterpreterTest, Run_SumOfDigitsProgram_WritesSum) {
	input.str("12345");
	nlohmann::json program = node::Seq(
	    {node::Read("n"),
	     node::Assign("s", node::Const(0)),
	     node::While(
	         node::Var("n"),
	         node::Seq(
	             {node::Assign("s",
	                           node::BinOp("+", node::Var("s"), node::BinOp("%", node::Var("n"), node::Const(10)))),
	              node::Assign("n", node::BinOp("/", node::Var("n"), node::Const(10)))})),
	     node::Write(node::Var("s"))});

	Run(program);

	EXPECT_EQ(output.str(), "15\n");
}

TEST_P(InterpreterTest, Run_DoWhileCountdown_WritesEveryIteration) {
	input.str("3");
	nlohmann::json program =
	    node::Seq({node::Read("n"),
	               node::DoWhile(node::Seq({node::Write(node::Var("n")),
	                                        node::Assign("n", node::BinOp("-", node::Var("n"), node::Const(1)))}),
	                             node::BinOp(">", node::Var("n"), node::Const(0)))});

	Run(program);

	EXPECT_EQ(output.str(), "3\n2\n1\n");
}

TEST_P(InterpreterTest, Run_NestedLoops_WritesMultiplicationTable) {
	nlohmann::json program = node::Seq(
	    {node::Assign("i", node::Const(1)),
	     node::While(
	         node::BinOp("<=", node::Var("i"), node::Const(3)),
	         node::Seq({node::Assign("j", node::Const(1)),
	                    node::While(node::BinOp("<=", node::Var("j"), node::Const(3)),
	                                node::Seq({node::Write(node::BinOp("*", node::Var("i"), node::Var("j"))),
	                                           node::Assign("j", node::BinOp("+", node::Var("j"), node::Const(1)))})),
	                    node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1)))}))});

	Run(program);

	EXPECT_EQ(output.str(), "1\n2\n3\n2\n4\n6\n3\n6\n9\n");
}

TEST_P(InterpreterTest, Run_LoopInsideIf_ExecutesLoopOnlyInTakenBranch) {
	input.str("1");
	nlohmann::json program = node::Seq(
	    {node::Read("flag"),
	     node::Assign("i", node::Const(0)),
	     node::If(node::Var("flag"),
	              node::While(node::BinOp("<", node::Var("i"), node::Const(2)),
	                          node::Seq({node::Write(node::Var("i")),
	                                     node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1)))})),
	              node::Write(node::Const(-1)))});

	Run(program);

	EXPECT_EQ(output.str(), "0\n1\n");
}

TEST_P(InterpreterTest, Run_NegativeInput_HandlesNegativeNumbers) {
	input.str("-5");
	nlohmann::json program = node::Seq({node::Read("x"),
	                                    node::Write(node::BinOp("*", node::Var("x"), node::Var("x"))),
	                                    node::Write(node::BinOp("-", node::Const(0), node::Var("x")))});

	Run(program);

	EXPECT_EQ(output.str(), "25\n5\n");
}

TEST_P(InterpreterTest, Run_NegativeDivisionAndModulo_TruncateTowardZero) {
	nlohmann::json program = node::Seq({node::Write(node::BinOp("/", node::Const(-7), node::Const(2))),
	                                    node::Write(node::BinOp("%", node::Const(-7), node::Const(2)))});

	Run(program);

	EXPECT_EQ(output.str(), "-3\n-1\n");
}

TEST_P(InterpreterTest, Run_SkipOnly_WritesNothing) {
	nlohmann::json program = node::Skip();

	Run(program);

	EXPECT_EQ(output.str(), "");
}

TEST_P(InterpreterTest, Run_WhileWithFalseCondition_SkipsBody) {
	nlohmann::json program =
	    node::Seq({node::While(node::Const(0), node::Write(node::Const(1))), node::Write(node::Const(2))});

	Run(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_P(InterpreterTest, Run_DoWhileWithFalseCondition_ExecutesBodyOnce) {
	nlohmann::json program = node::DoWhile(node::Write(node::Const(7)), node::Const(0));

	Run(program);

	EXPECT_EQ(output.str(), "7\n");
}

TEST_P(InterpreterTest, Run_NegativeCondition_IsTreatedAsTrue) {
	nlohmann::json program = node::If(node::Const(-1), node::Write(node::Const(1)), node::Write(node::Const(0)));

	Run(program);

	EXPECT_EQ(output.str(), "1\n");
}

TEST_P(InterpreterTest, Run_LongLoop_CompletesAllIterations) {
	nlohmann::json program =
	    node::Seq({node::Assign("i", node::Const(1)),
	               node::Assign("s", node::Const(0)),
	               node::While(node::BinOp("<=", node::Var("i"), node::Const(10000)),
	                           node::Seq({node::Assign("s", node::BinOp("+", node::Var("s"), node::Var("i"))),
	                                      node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1)))})),
	               node::Write(node::Var("s"))});

	Run(program);

	EXPECT_EQ(output.str(), "50005000\n");
}

TEST_P(InterpreterTest, Run_WriteString_WritesQuotedText) {
	nlohmann::json program = node::Write(node::String("a b"));

	Run(program);

	EXPECT_EQ(output.str(), "\"a b\"\n");
}

TEST_P(InterpreterTest, Run_WriteArray_WritesElements) {
	nlohmann::json program =
	    node::Write(node::Array({node::Const(1), node::String("ab"), node::Array({node::Const(2)}), node::Array({})}));

	Run(program);

	EXPECT_EQ(output.str(), "[1, \"ab\", [2], []]\n");
}

TEST_P(InterpreterTest, Run_ReadStringThenWrite_EchoesString) {
	input.str("\"a b\"");
	nlohmann::json program = node::Seq({node::Read("s"), node::Write(node::Var("s"))});

	Run(program);

	EXPECT_EQ(output.str(), "\"a b\"\n");
}

TEST_P(InterpreterTest, Run_ReadArrayThenWrite_EchoesArray) {
	input.str("[1,\"ab\",[ 'c' ]]");
	nlohmann::json program = node::Seq({node::Read("a"), node::Write(node::Var("a"))});

	Run(program);

	EXPECT_EQ(output.str(), "[1, \"ab\", [99]]\n");
}

TEST_P(InterpreterTest, Run_StringConcatenation_WritesJoinedText) {
	nlohmann::json program = node::Seq({node::Write(node::BinOp("+", node::String("x="), node::Const(5))),
	                                    node::Write(node::BinOp("+", node::Const(5), node::String("!"))),
	                                    node::Write(node::BinOp("+", node::String("a"), node::String("b")))});

	Run(program);

	EXPECT_EQ(output.str(), "\"x=5\"\n\"5!\"\n\"ab\"\n");
}

TEST_P(InterpreterTest, Run_StringComparisons_WriteOneOrZero) {
	nlohmann::json program = node::Seq({node::Write(node::BinOp("<", node::String("ab"), node::String("b"))),
	                                    node::Write(node::BinOp("==", node::String("ab"), node::String("ab"))),
	                                    node::Write(node::BinOp("!=", node::String("a"), node::String("a")))});

	Run(program);

	EXPECT_EQ(output.str(), "1\n1\n0\n");
}

TEST_P(InterpreterTest, Run_ArrayComparisons_WriteOneOrZero) {
	nlohmann::json program = node::Seq(
	    {node::Write(node::BinOp("<",
	                             node::Array({node::Const(1), node::Const(2)}),
	                             node::Array({node::Const(1), node::Const(3)}))),
	     node::Write(node::BinOp("==",
	                             node::Array({node::Const(1), node::String("a")}),
	                             node::Array({node::Const(1), node::String("a")}))),
	     node::Write(node::BinOp("<", node::Array({node::Const(9)}), node::Array({node::Const(1), node::Const(1)}))),
	     node::Write(node::BinOp("<=",
	                             node::Array({node::Const(1), node::Const(3)}),
	                             node::Array({node::Const(1), node::Const(2)})))});

	Run(program);

	EXPECT_EQ(output.str(), "1\n1\n1\n0\n");
}

TEST_P(InterpreterTest, Run_ElemOfString_WritesCharacterCode) {
	nlohmann::json program = node::Write(node::Elem(node::String("abc"), node::Const(1)));

	Run(program);

	EXPECT_EQ(output.str(), "98\n");
}

TEST_P(InterpreterTest, Run_ElemOfNestedArray_WritesInnerElement) {
	nlohmann::json program = node::Seq(
	    {node::Assign("a", node::Array({node::Array({node::Const(1), node::Const(2)}), node::Array({node::Const(3)})})),
	     node::Write(node::Elem(node::Elem(node::Var("a"), node::Const(0)), node::Const(1)))});

	Run(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_P(InterpreterTest, Run_LengthOfStringAndArray_WritesSizes) {
	nlohmann::json program = node::Seq(
	    {node::Write(node::Length(node::String("abc"))),
	     node::Write(node::Length(node::Array({node::Const(1), node::Array({node::Const(2), node::Const(3)})})))});

	Run(program);

	EXPECT_EQ(output.str(), "3\n2\n");
}

TEST_P(InterpreterTest, Run_SetArrayElement_WritesChangedArray) {
	nlohmann::json program =
	    node::Seq({node::Assign("a", node::Array({node::Const(1), node::Const(2), node::Const(3)})),
	               node::Set(node::Var("a"), node::Const(1), node::String("x")),
	               node::Write(node::Var("a"))});

	Run(program);

	EXPECT_EQ(output.str(), "[1, \"x\", 3]\n");
}

TEST_P(InterpreterTest, Run_SetStringCharacter_WritesChangedString) {
	nlohmann::json program = node::Seq({node::Assign("s", node::String("abc")),
	                                    node::Set(node::Var("s"), node::Const(0), node::Const(120)),
	                                    node::Write(node::Var("s"))});

	Run(program);

	EXPECT_EQ(output.str(), "\"xbc\"\n");
}

TEST_P(InterpreterTest, Run_SetNestedArrayElement_ChangesInnerArray) {
	nlohmann::json program = node::Seq(
	    {node::Assign("a", node::Array({node::Array({node::Const(1), node::Const(2)}), node::Array({node::Const(3)})})),
	     node::Set(node::Elem(node::Var("a"), node::Const(0)), node::Const(1), node::Const(5)),
	     node::Write(node::Var("a"))});

	Run(program);

	EXPECT_EQ(output.str(), "[[1, 5], [3]]\n");
}

TEST_P(InterpreterTest, Run_ChangeArrayThroughAssignedVariable_ChangesOriginal) {
	nlohmann::json program = node::Seq({node::Assign("a", node::Array({node::Const(1), node::Const(2)})),
	                                    node::Assign("b", node::Var("a")),
	                                    node::Set(node::Var("b"), node::Const(0), node::Const(5)),
	                                    node::Write(node::Var("a"))});

	Run(program);

	EXPECT_EQ(output.str(), "[5, 2]\n");
}

TEST_P(InterpreterTest, Run_NestedSExpr_WritesFieldsInOrder) {
	nlohmann::json program = node::Write(node::SExpr(
	    "Pair", {node::BinOp("+", node::Const(2), node::Const(3)), node::SExpr("Box", {node::SExpr("Empty")})}));

	Run(program);

	EXPECT_EQ(output.str(), "Pair (5, Box (Empty))\n");
}

TEST_P(InterpreterTest, Run_SExprFieldsCanBeIndexedAndChangedThroughAnAlias) {
	nlohmann::json program = node::Seq(
	    {node::Assign("a", node::SExpr("Pair", {node::Const(10), node::SExpr("Box", {node::Const(20)})})),
	     node::Assign("b", node::Var("a")),
	     node::Set(node::Elem(node::Var("b"), node::Const(1)), node::Const(0), node::Const(50)),
	     node::Write(node::Elem(node::Elem(node::Var("a"), node::Const(1)), node::Const(0))),
	     node::Write(node::Length(node::Var("a"))),
	     node::Write(node::Length(node::SExpr("Empty")))});

	Run(program);

	EXPECT_EQ(output.str(), "50\n2\n0\n");
}

TEST_P(InterpreterTest, Run_SExprComparisons_UseNameAndFields) {
	nlohmann::json pair = node::SExpr("Pair", {node::Const(1), node::Const(2)});
	nlohmann::json program = node::Seq(
	    {node::Write(node::BinOp("==", pair, pair)),
	     node::Write(node::BinOp("==", pair, node::SExpr("Point", {node::Const(1), node::Const(2)}))),
	     node::Write(node::BinOp("!=", pair, node::SExpr("Point", {node::Const(1), node::Const(2)}))),
	     node::Write(node::BinOp("==", pair, node::Array({node::Const(1), node::Const(2)}))),
	     node::Write(node::BinOp("<", pair, node::SExpr("Point"))),
	     node::Write(node::BinOp("<", node::SExpr("Pair", {node::Const(9)}), pair)),
	     node::Write(node::BinOp("<", pair, node::SExpr("Pair", {node::Const(1), node::Const(3)})))});

	Run(program);

	EXPECT_EQ(output.str(), "1\n0\n1\n0\n1\n1\n1\n");
}

TEST_P(InterpreterTest, Run_SExprInequalityWithDifferentFieldKinds_WritesOne) {
	nlohmann::json program = node::Write(node::BinOp("!=",
	    node::SExpr("Box", {node::Const(7)}), node::SExpr("Box", {node::Array({node::Const(7)})})));

	Run(program);

	EXPECT_EQ(output.str(), "1\n");
}

TEST_P(InterpreterTest, Run_ConsAndNilLiterals_WriteList) {
	nlohmann::json tail = node::SExpr("cons", {node::Const(2), node::SExpr("nil")});
	nlohmann::json program = node::Write(node::SExpr("cons", {node::Const(1), std::move(tail)}));

	Run(program);

	EXPECT_EQ(output.str(), "{1, 2}\n");
}

TEST_P(InterpreterTest, Run_ReadSExpr_WritesReferenceFormat) {
	input.str("Pair({1, 2}, Nil), {}");
	nlohmann::json program = node::Seq(
	    {node::Read("a"), node::Write(node::Var("a")), node::Read("b"), node::Write(node::Var("b"))});

	Run(program);

	EXPECT_EQ(output.str(), "Pair ({1, 2}, Nil)\n{}\n");
}

TEST_P(InterpreterTest, Run_ReadSExprWithEmptyParentheses_ThrowsInvalidInput) {
	input.str("Box()");

	EXPECT_THROW(Run(node::Read("a")), InvalidInput);
}

TEST_P(InterpreterTest, Run_SExprFieldOutsideBounds_ThrowsIndexOutOfBounds) {
	nlohmann::json program = node::Write(node::Elem(node::SExpr("Box", {node::Const(7)}), node::Const(1)));

	EXPECT_THROW(Run(program), IndexOutOfBounds);
}

TEST_P(InterpreterTest, Run_SExprWithInvalidJson_ThrowsSyntaxError) {
	nlohmann::json missing_args = node::Write({{"sexp", "Pair"}});
	nlohmann::json non_array_args = node::Write({{"sexp", "Pair"}, {"args", 1}});

	EXPECT_THROW(Run(missing_args), SyntaxError);
	EXPECT_THROW(Run(non_array_args), SyntaxError);
}

TEST_P(InterpreterTest, Run_StringLiteralInLoop_StartsFreshEachIteration) {
	nlohmann::json program =
	    node::Seq({node::Assign("i", node::Const(0)),
	               node::While(node::BinOp("<", node::Var("i"), node::Const(2)),
	                           node::Seq({node::Assign("s", node::String("ab")),
	                                      node::Write(node::Var("s")),
	                                      node::Set(node::Var("s"), node::Const(0), node::Const(120)),
	                                      node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1)))}))});

	Run(program);

	EXPECT_EQ(output.str(), "\"ab\"\n\"ab\"\n");
}

TEST_P(InterpreterTest, Run_SumOfArrayProgram_WritesSum) {
	input.str("[3, 4, 5]");
	nlohmann::json program = node::Seq(
	    {node::Read("a"),
	     node::Assign("s", node::Const(0)),
	     node::Assign("i", node::Const(0)),
	     node::While(
	         node::BinOp("<", node::Var("i"), node::Length(node::Var("a"))),
	         node::Seq({node::Assign("s", node::BinOp("+", node::Var("s"), node::Elem(node::Var("a"), node::Var("i")))),
	                    node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1)))})),
	     node::Write(node::Var("s"))});

	Run(program);

	EXPECT_EQ(output.str(), "12\n");
}

TEST_P(InterpreterTest, Run_ReverseStringProgram_WritesReversedString) {
	input.str("\"abcd\"");
	nlohmann::json program = node::Seq(
	    {node::Read("s"),
	     node::Assign("i", node::Const(0)),
	     node::Assign("j", node::BinOp("-", node::Length(node::Var("s")), node::Const(1))),
	     node::While(node::BinOp("<", node::Var("i"), node::Var("j")),
	                 node::Seq({node::Assign("t", node::Elem(node::Var("s"), node::Var("i"))),
	                            node::Set(node::Var("s"), node::Var("i"), node::Elem(node::Var("s"), node::Var("j"))),
	                            node::Set(node::Var("s"), node::Var("j"), node::Var("t")),
	                            node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1))),
	                            node::Assign("j", node::BinOp("-", node::Var("j"), node::Const(1)))})),
	     node::Write(node::Var("s"))});

	Run(program);

	EXPECT_EQ(output.str(), "\"dcba\"\n");
}

TEST_P(InterpreterTest, Run_SortArrayProgram_WritesSortedArray) {
	input.str("[3, 1, 2]");
	nlohmann::json next = node::BinOp("+", node::Var("j"), node::Const(1));
	nlohmann::json swap = node::Seq({node::Assign("t", node::Elem(node::Var("a"), node::Var("j"))),
	                                 node::Set(node::Var("a"), node::Var("j"), node::Elem(node::Var("a"), next)),
	                                 node::Set(node::Var("a"), next, node::Var("t"))});
	nlohmann::json pass = node::While(
	    node::BinOp("<", node::Var("j"), node::BinOp("-", node::Var("n"), node::Const(1))),
	    node::Seq(
	        {node::If(node::BinOp(">", node::Elem(node::Var("a"), node::Var("j")), node::Elem(node::Var("a"), next)),
	                  swap,
	                  node::Skip()),
	         node::Assign("j", next)}));
	nlohmann::json program =
	    node::Seq({node::Read("a"),
	               node::Assign("n", node::Length(node::Var("a"))),
	               node::Assign("i", node::Const(0)),
	               node::While(node::BinOp("<", node::Var("i"), node::Var("n")),
	                           node::Seq({node::Assign("j", node::Const(0)),
	                                      pass,
	                                      node::Assign("i", node::BinOp("+", node::Var("i"), node::Const(1)))})),
	               node::Write(node::Var("a"))});

	Run(program);

	EXPECT_EQ(output.str(), "[1, 2, 3]\n");
}

TEST_P(InterpreterTest, Run_UndefinedVariableInUntakenBranch_DoesNotThrow) {
	nlohmann::json program = node::If(node::Const(0), node::Write(node::Var("missing")), node::Write(node::Const(1)));

	Run(program);

	EXPECT_EQ(output.str(), "1\n");
}

TEST_P(InterpreterTest, Run_UndefinedVariable_ThrowsUndefinedVariable) {
	nlohmann::json program = node::Write(node::Var("missing"));

	EXPECT_THROW(Run(program), UndefinedVariable);
}

TEST_P(InterpreterTest, Run_DivisionByZero_ThrowsDivisionByZero) {
	nlohmann::json program = node::Write(node::BinOp("/", node::Const(1), node::Const(0)));

	EXPECT_THROW(Run(program), DivisionByZero);
}

TEST_P(InterpreterTest, Run_ModuloByZero_ThrowsDivisionByZero) {
	nlohmann::json program = node::Write(node::BinOp("%", node::Const(1), node::Const(0)));

	EXPECT_THROW(Run(program), DivisionByZero);
}

TEST_P(InterpreterTest, Run_IndexOutOfBounds_ThrowsIndexOutOfBounds) {
	nlohmann::json program = node::Seq(
	    {node::Assign("a", node::Array({node::Const(1)})), node::Write(node::Elem(node::Var("a"), node::Const(1)))});

	EXPECT_THROW(Run(program), IndexOutOfBounds);
}

TEST_P(InterpreterTest, Run_CharacterCodeAbove255_ThrowsInvalidCharCode) {
	nlohmann::json program =
	    node::Seq({node::Assign("s", node::String("a")), node::Set(node::Var("s"), node::Const(0), node::Const(256))});

	EXPECT_THROW(Run(program), InvalidCharCode);
}

TEST_P(InterpreterTest, Run_AddIntToArray_ThrowsTypeMismatch) {
	nlohmann::json program = node::Write(node::BinOp("+", node::Const(1), node::Array({node::Const(1)})));

	EXPECT_THROW(Run(program), TypeMismatch);
}

TEST_P(InterpreterTest, Run_StringCondition_ThrowsTypeMismatch) {
	nlohmann::json program = node::If(node::String("1"), node::Skip(), node::Skip());

	EXPECT_THROW(Run(program), TypeMismatch);
}

TEST_P(InterpreterTest, Run_MissingInput_ThrowsInvalidInput) {
	nlohmann::json program = node::Read("x");

	EXPECT_THROW(Run(program), InvalidInput);
}

TEST_P(InterpreterTest, Run_UnquotedWordInput_ThrowsInvalidInput) {
	input.str("abc");
	nlohmann::json program = node::Read("x");

	EXPECT_THROW(Run(program), InvalidInput);
}

TEST_P(InterpreterTest, Run_ErrorAfterOutput_KeepsOutputBeforeError) {
	nlohmann::json program = node::Seq({node::Write(node::Const(1)),
	                                    node::Write(node::BinOp("/", node::Const(1), node::Const(0))),
	                                    node::Write(node::Const(2))});

	EXPECT_THROW(Run(program), DivisionByZero);
	EXPECT_EQ(output.str(), "1\n");
}

TEST_P(InterpreterTest, Run_InvalidJson_ThrowsSyntaxError) {
	std::string program = "{not-json}";

	EXPECT_THROW(Run(program), SyntaxError);
}

TEST_P(InterpreterTest, Run_UnknownStatement_ThrowsSyntaxError) {
	std::string program = R"({"jump": "start"})";

	EXPECT_THROW(Run(program), SyntaxError);
}

TEST_P(InterpreterTest, Run_UnknownOperator_ThrowsSyntaxError) {
	nlohmann::json program = node::Write(node::BinOp("^", node::Const(2), node::Const(3)));

	EXPECT_THROW(Run(program), SyntaxError);
}

TEST_P(InterpreterTest, Run_SyntaxErrorAfterValidStatements_WritesNothing) {
	nlohmann::json program =
	    node::Seq({node::Write(node::Const(1)), node::Write(node::BinOp("^", node::Const(2), node::Const(3)))});

	EXPECT_THROW(Run(program), SyntaxError);
	EXPECT_EQ(output.str(), "");
}

INSTANTIATE_TEST_SUITE_P(Tree, InterpreterTest, ::testing::Values(&CreateTreeInterpreterFactory));
INSTANTIATE_TEST_SUITE_P(Bytecode, InterpreterTest, ::testing::Values(&CreateBytecodeInterpreterFactory));
