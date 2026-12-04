#include <memory>
#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "backend/runtime/environment/Environment.hpp"
#include "backend/runtime/io/StreamInput.hpp"
#include "backend/runtime/io/StreamOutput.hpp"
#include "backend/tree/evaluator/factory/ExpressionEvaluatorFactory.hpp"
#include "backend/tree/statement/StatementExecutor.hpp"
#include "error/IndexOutOfBounds.hpp"
#include "error/InvalidCharCode.hpp"
#include "error/InvalidInput.hpp"
#include "error/TypeMismatch.hpp"
#include "error/UndefinedVariable.hpp"
#include "frontend/ast/expression/ArrayLiteral.hpp"
#include "frontend/ast/expression/BinOp.hpp"
#include "frontend/ast/expression/Elem.hpp"
#include "frontend/ast/expression/IntLiteral.hpp"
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
#include "operation/binary/arithmetic/Add.hpp"
#include "operation/binary/arithmetic/Sub.hpp"
#include "operation/binary/comparison/Lt.hpp"
#include "value/Value.hpp"

class StatementExecutorTest : public ::testing::Test {
protected:
	StatementExecutorTest()
	: values(std::make_shared<Environment>())
	, executor(values,
	           std::make_shared<ExpressionEvaluatorFactory>(),
	           std::make_shared<StreamInput>(input),
	           std::make_shared<StreamOutput>(output)) { }

	std::istringstream input;
	std::ostringstream output;
	IValueStorePtr values;
	StatementExecutor executor;
};

TEST_F(StatementExecutorTest, Execute_Skip_ChangesNothing) {
	auto statement = std::make_shared<Skip>();

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "");
	EXPECT_THROW(values->Get("x"), UndefinedVariable);
}

TEST_F(StatementExecutorTest, Execute_VarAssignConstant_StoresVariable) {
	auto statement = std::make_shared<VarAssign>("x", std::make_shared<IntLiteral>(5));

	executor.Execute(statement);

	EXPECT_EQ(values->Get("x"), Value(Int(5)));
}

TEST_F(StatementExecutorTest, Execute_VarAssignUsingSameVariable_UpdatesVariable) {
	values->Set("x", Int(5));
	auto sum =
	    std::make_shared<BinOp>(std::make_shared<Add>(), std::make_shared<Var>("x"), std::make_shared<IntLiteral>(1));
	auto statement = std::make_shared<VarAssign>("x", sum);

	executor.Execute(statement);

	EXPECT_EQ(values->Get("x"), Value(Int(6)));
}

TEST_F(StatementExecutorTest, Execute_VarAssignUndefinedVariable_ThrowsUndefinedVariable) {
	auto statement = std::make_shared<VarAssign>("x", std::make_shared<Var>("y"));

	EXPECT_THROW(executor.Execute(statement), UndefinedVariable);
}

TEST_F(StatementExecutorTest, Execute_ChangeArrayThroughAssignedVariable_ChangesOriginal) {
	values->Set("a", Array(std::vector<Value>{Int(1), Int(2)}));
	auto copy = std::make_shared<VarAssign>("b", std::make_shared<Var>("a"));
	auto change = std::make_shared<ElemAssign>(std::make_shared<Var>("b"),
	                                           std::make_shared<IntLiteral>(0),
	                                           std::make_shared<IntLiteral>(5));
	auto statement = std::make_shared<Block>(std::vector<IStmtPtr>{copy, change});

	executor.Execute(statement);

	EXPECT_EQ(values->Get("a"), Value(Array(std::vector<Value>{Int(5), Int(2)})));
}

TEST_F(StatementExecutorTest, Execute_ElemAssignArrayElement_ChangesVariable) {
	values->Set("a", Array(std::vector<Value>{Int(1), Int(2)}));
	auto statement = std::make_shared<ElemAssign>(std::make_shared<Var>("a"),
	                                              std::make_shared<IntLiteral>(1),
	                                              std::make_shared<StringLiteral>("ab"));

	executor.Execute(statement);

	EXPECT_EQ(values->Get("a"), Value(Array(std::vector<Value>{Int(1), String("ab")})));
}

TEST_F(StatementExecutorTest, Execute_ElemAssignStringCharacter_ChangesVariable) {
	values->Set("s", String("abc"));
	auto statement = std::make_shared<ElemAssign>(std::make_shared<Var>("s"),
	                                              std::make_shared<IntLiteral>(0),
	                                              std::make_shared<IntLiteral>(120));

	executor.Execute(statement);

	EXPECT_EQ(values->Get("s"), Value(String("xbc")));
}

TEST_F(StatementExecutorTest, Execute_ElemAssignNestedArray_ChangesInnerArray) {
	values->Set("a", Array(std::vector<Value>{Array(std::vector<Value>{Int(1), Int(2)})}));
	auto row = std::make_shared<Elem>(std::make_shared<Var>("a"), std::make_shared<IntLiteral>(0));
	auto statement =
	    std::make_shared<ElemAssign>(row, std::make_shared<IntLiteral>(1), std::make_shared<IntLiteral>(5));

	executor.Execute(statement);

	EXPECT_EQ(values->Get("a"), Value(Array(std::vector<Value>{Array(std::vector<Value>{Int(1), Int(5)})})));
}

TEST_F(StatementExecutorTest, Execute_ElemAssignIndexEqualToSize_ThrowsIndexOutOfBounds) {
	values->Set("a", Array(std::vector<Value>{Int(1), Int(2)}));
	auto statement = std::make_shared<ElemAssign>(std::make_shared<Var>("a"),
	                                              std::make_shared<IntLiteral>(2),
	                                              std::make_shared<IntLiteral>(5));

	EXPECT_THROW(executor.Execute(statement), IndexOutOfBounds);
}

TEST_F(StatementExecutorTest, Execute_ElemAssignStringIntoString_ThrowsTypeMismatch) {
	values->Set("s", String("abc"));
	auto statement = std::make_shared<ElemAssign>(std::make_shared<Var>("s"),
	                                              std::make_shared<IntLiteral>(0),
	                                              std::make_shared<StringLiteral>("x"));

	EXPECT_THROW(executor.Execute(statement), TypeMismatch);
}

TEST_F(StatementExecutorTest, Execute_ElemAssignCodeAbove255_ThrowsInvalidCharCode) {
	values->Set("s", String("abc"));
	auto statement = std::make_shared<ElemAssign>(std::make_shared<Var>("s"),
	                                              std::make_shared<IntLiteral>(0),
	                                              std::make_shared<IntLiteral>(256));

	EXPECT_THROW(executor.Execute(statement), InvalidCharCode);
}

TEST_F(StatementExecutorTest, Execute_Read_StoresInputValue) {
	input.str("42");
	auto statement = std::make_shared<Read>("x");

	executor.Execute(statement);

	EXPECT_EQ(values->Get("x"), Value(Int(42)));
}

TEST_F(StatementExecutorTest, Execute_ReadString_StoresString) {
	input.str("\"ab\"");
	auto statement = std::make_shared<Read>("x");

	executor.Execute(statement);

	EXPECT_EQ(values->Get("x"), Value(String("ab")));
}

TEST_F(StatementExecutorTest, Execute_ReadArray_StoresArray) {
	input.str("[1, \"ab\"]");
	auto statement = std::make_shared<Read>("x");

	executor.Execute(statement);

	EXPECT_EQ(values->Get("x"), Value(Array(std::vector<Value>{Int(1), String("ab")})));
}

TEST_F(StatementExecutorTest, Execute_ReadWithoutInput_ThrowsInvalidInput) {
	auto statement = std::make_shared<Read>("x");

	EXPECT_THROW(executor.Execute(statement), InvalidInput);
}

TEST_F(StatementExecutorTest, Execute_Write_WritesExpressionValue) {
	auto sum = std::make_shared<BinOp>(std::make_shared<Add>(),
	                                   std::make_shared<IntLiteral>(2),
	                                   std::make_shared<IntLiteral>(3));
	auto statement = std::make_shared<Write>(sum);

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "5\n");
}

TEST_F(StatementExecutorTest, Execute_WriteString_WritesQuotedText) {
	auto statement = std::make_shared<Write>(std::make_shared<StringLiteral>("ab"));

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "\"ab\"\n");
}

TEST_F(StatementExecutorTest, Execute_WriteArray_WritesElements) {
	auto literal = std::make_shared<ArrayLiteral>(
	    std::vector<IExprPtr>{std::make_shared<IntLiteral>(1), std::make_shared<StringLiteral>("ab")});
	auto statement = std::make_shared<Write>(literal);

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "[1, \"ab\"]\n");
}

TEST_F(StatementExecutorTest, Execute_WriteUndefinedVariable_ThrowsUndefinedVariable) {
	auto statement = std::make_shared<Write>(std::make_shared<Var>("x"));

	EXPECT_THROW(executor.Execute(statement), UndefinedVariable);
}

TEST_F(StatementExecutorTest, Execute_IfWithTrueCondition_ExecutesThenBranch) {
	auto statement = std::make_shared<If>(std::make_shared<IntLiteral>(1),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(2)));

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "1\n");
}

TEST_F(StatementExecutorTest, Execute_IfWithFalseCondition_ExecutesElseBranch) {
	auto statement = std::make_shared<If>(std::make_shared<IntLiteral>(0),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(2)));

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_F(StatementExecutorTest, Execute_IfWithNegativeCondition_ExecutesThenBranch) {
	auto statement = std::make_shared<If>(std::make_shared<IntLiteral>(-1),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(2)));

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "1\n");
}

TEST_F(StatementExecutorTest, Execute_IfWithUndefinedVariableInUntakenBranch_DoesNotThrow) {
	auto statement = std::make_shared<If>(std::make_shared<IntLiteral>(0),
	                                      std::make_shared<Write>(std::make_shared<Var>("missing")),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(2)));

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_F(StatementExecutorTest, Execute_IfWithStringCondition_ThrowsTypeMismatch) {
	auto statement = std::make_shared<If>(std::make_shared<StringLiteral>("1"),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(2)));

	EXPECT_THROW(executor.Execute(statement), TypeMismatch);
}

TEST_F(StatementExecutorTest, Execute_WhileWithFalseCondition_SkipsBody) {
	auto statement = std::make_shared<While>(std::make_shared<IntLiteral>(0),
	                                         std::make_shared<Write>(std::make_shared<IntLiteral>(1)));

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "");
}

TEST_F(StatementExecutorTest, Execute_WhileCountingLoop_RepeatsBodyWhileConditionHolds) {
	values->Set("i", Int(0));
	auto counter = std::make_shared<Var>("i");
	auto condition = std::make_shared<BinOp>(std::make_shared<Lt>(), counter, std::make_shared<IntLiteral>(3));
	auto increment = std::make_shared<VarAssign>(
	    "i",
	    std::make_shared<BinOp>(std::make_shared<Add>(), counter, std::make_shared<IntLiteral>(1)));
	auto body = std::make_shared<Block>(std::vector<IStmtPtr>{std::make_shared<Write>(counter), increment});
	auto statement = std::make_shared<While>(condition, body);

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "0\n1\n2\n");
}

TEST_F(StatementExecutorTest, Execute_WhileWithUndefinedCondition_ThrowsUndefinedVariable) {
	auto statement = std::make_shared<While>(std::make_shared<Var>("missing"), std::make_shared<Skip>());

	EXPECT_THROW(executor.Execute(statement), UndefinedVariable);
}

TEST_F(StatementExecutorTest, Execute_WhileWithArrayCondition_ThrowsTypeMismatch) {
	auto statement =
	    std::make_shared<While>(std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{}), std::make_shared<Skip>());

	EXPECT_THROW(executor.Execute(statement), TypeMismatch);
}

TEST_F(StatementExecutorTest, Execute_DoWhileWithFalseCondition_ExecutesBodyOnce) {
	auto statement = std::make_shared<DoWhile>(std::make_shared<Write>(std::make_shared<IntLiteral>(7)),
	                                           std::make_shared<IntLiteral>(0));

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "7\n");
}

TEST_F(StatementExecutorTest, Execute_DoWhileCountdown_RepeatsBodyWhileConditionHolds) {
	values->Set("n", Int(3));
	auto counter = std::make_shared<Var>("n");
	auto decrement = std::make_shared<VarAssign>(
	    "n",
	    std::make_shared<BinOp>(std::make_shared<Sub>(), counter, std::make_shared<IntLiteral>(1)));
	auto body = std::make_shared<Block>(std::vector<IStmtPtr>{std::make_shared<Write>(counter), decrement});
	auto statement = std::make_shared<DoWhile>(body, counter);

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "3\n2\n1\n");
}

TEST_F(StatementExecutorTest, Execute_DoWhileWithStringCondition_ExecutesBodyBeforeError) {
	auto statement = std::make_shared<DoWhile>(std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                           std::make_shared<StringLiteral>("1"));

	EXPECT_THROW(executor.Execute(statement), TypeMismatch);
	EXPECT_EQ(output.str(), "1\n");
}

TEST_F(StatementExecutorTest, Execute_EmptyBlock_ChangesNothing) {
	auto statement = std::make_shared<Block>(std::vector<IStmtPtr>{});

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "");
}

TEST_F(StatementExecutorTest, Execute_Block_ExecutesStatementsInOrder) {
	auto variable = std::make_shared<Var>("x");
	auto statement = std::make_shared<Block>(
	    std::vector<IStmtPtr>{std::make_shared<VarAssign>("x", std::make_shared<IntLiteral>(1)),
	                          std::make_shared<Write>(variable),
	                          std::make_shared<VarAssign>("x", std::make_shared<StringLiteral>("ab")),
	                          std::make_shared<Write>(variable)});

	executor.Execute(statement);

	EXPECT_EQ(output.str(), "1\n\"ab\"\n");
}

TEST_F(StatementExecutorTest, Execute_BlockWithFailingStatement_KeepsOutputBeforeError) {
	auto statement =
	    std::make_shared<Block>(std::vector<IStmtPtr>{std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                                  std::make_shared<Write>(std::make_shared<Var>("missing")),
	                                                  std::make_shared<Write>(std::make_shared<IntLiteral>(2))});

	EXPECT_THROW(executor.Execute(statement), UndefinedVariable);
	EXPECT_EQ(output.str(), "1\n");
}
