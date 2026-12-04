#include <memory>
#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "backend/bytecode/compiler/Compiler.hpp"
#include "backend/bytecode/machine/Machine.hpp"
#include "backend/runtime/environment/Environment.hpp"
#include "backend/runtime/io/StreamInput.hpp"
#include "backend/runtime/io/StreamOutput.hpp"
#include "error/UndefinedVariable.hpp"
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
#include "operation/binary/arithmetic/Add.hpp"
#include "operation/binary/arithmetic/Mul.hpp"
#include "operation/binary/arithmetic/Sub.hpp"
#include "operation/binary/comparison/Lt.hpp"
#include "value/Value.hpp"

class CompilerTest : public ::testing::Test {
protected:
	CompilerTest()
	: values(std::make_shared<Environment>())
	, machine(values, std::make_shared<StreamInput>(input), std::make_shared<StreamOutput>(output)) { }

	std::istringstream input;
	std::ostringstream output;
	IValueStorePtr values;
	Machine machine;
	Compiler compiler;
};

TEST_F(CompilerTest, Compile_Skip_ProducesEmptyProgram) {
	auto statement = std::make_shared<Skip>();

	ProgramPtr program = compiler.Compile(statement);

	EXPECT_EQ(program->begin(), program->end());
}

TEST_F(CompilerTest, Compile_EmptyBlock_ProducesEmptyProgram) {
	auto statement = std::make_shared<Block>(std::vector<IStmtPtr>{});

	ProgramPtr program = compiler.Compile(statement);

	EXPECT_EQ(program->begin(), program->end());
}

TEST_F(CompilerTest, Compile_WriteIntLiteral_WritesNumber) {
	auto statement = std::make_shared<Write>(std::make_shared<IntLiteral>(42));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "42\n");
}

TEST_F(CompilerTest, Compile_WriteStringLiteral_WritesQuotedText) {
	auto statement = std::make_shared<Write>(std::make_shared<StringLiteral>("ab"));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "\"ab\"\n");
}

TEST_F(CompilerTest, Compile_WriteArrayLiteral_WritesElementsInOrder) {
	auto inner = std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{std::make_shared<IntLiteral>(2)});
	auto literal = std::make_shared<ArrayLiteral>(
	    std::vector<IExprPtr>{std::make_shared<IntLiteral>(1), std::make_shared<StringLiteral>("ab"), inner});
	auto statement = std::make_shared<Write>(literal);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "[1, \"ab\", [2]]\n");
}

TEST_F(CompilerTest, Compile_WriteEmptyArrayLiteral_WritesBrackets) {
	auto statement = std::make_shared<Write>(std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{}));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "[]\n");
}

TEST_F(CompilerTest, Compile_VarAssignThenWrite_WritesAssignedValue) {
	auto sum = std::make_shared<BinOp>(std::make_shared<Add>(),
	                                   std::make_shared<IntLiteral>(2),
	                                   std::make_shared<IntLiteral>(3));
	auto statement =
	    std::make_shared<Block>(std::vector<IStmtPtr>{std::make_shared<VarAssign>("x", sum),
	                                                  std::make_shared<Write>(std::make_shared<Var>("x"))});

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "5\n");
}

TEST_F(CompilerTest, Compile_NonCommutativeBinOp_KeepsOperandOrder) {
	auto difference = std::make_shared<BinOp>(std::make_shared<Sub>(),
	                                          std::make_shared<IntLiteral>(10),
	                                          std::make_shared<IntLiteral>(3));
	auto statement = std::make_shared<Write>(difference);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "7\n");
}

TEST_F(CompilerTest, Compile_Read_StoresInputValue) {
	input.str("[1, 2]");
	auto statement = std::make_shared<Read>("x");

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(values->Get("x"), Value(Array(std::vector<Value>{Int(1), Int(2)})));
}

TEST_F(CompilerTest, Compile_UndefinedVariable_ThrowsOnlyOnExecution) {
	auto statement = std::make_shared<Write>(std::make_shared<Var>("missing"));

	ProgramPtr program = compiler.Compile(statement);

	EXPECT_THROW(machine.Execute(program), UndefinedVariable);
}

TEST_F(CompilerTest, Compile_ElemOfArrayVariable_WritesElement) {
	values->Set("a", Array(std::vector<Value>{Int(10), Int(20)}));
	auto element = std::make_shared<Elem>(std::make_shared<Var>("a"), std::make_shared<IntLiteral>(1));
	auto statement = std::make_shared<Write>(element);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "20\n");
}

TEST_F(CompilerTest, Compile_ElemOfStringLiteral_WritesCharacterCode) {
	auto element = std::make_shared<Elem>(std::make_shared<StringLiteral>("abc"), std::make_shared<IntLiteral>(2));
	auto statement = std::make_shared<Write>(element);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "99\n");
}

TEST_F(CompilerTest, Compile_Length_WritesSize) {
	auto statement = std::make_shared<Write>(std::make_shared<Length>(std::make_shared<StringLiteral>("abc")));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "3\n");
}

TEST_F(CompilerTest, Compile_ElemAssign_ChangesVariable) {
	values->Set("a", Array(std::vector<Value>{Int(1), Int(2)}));
	auto statement = std::make_shared<ElemAssign>(std::make_shared<Var>("a"),
	                                              std::make_shared<IntLiteral>(0),
	                                              std::make_shared<StringLiteral>("ab"));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(values->Get("a"), Value(Array(std::vector<Value>{String("ab"), Int(2)})));
}

TEST_F(CompilerTest, Compile_ElemAssignNestedArray_ChangesInnerArray) {
	values->Set("a", Array(std::vector<Value>{Array(std::vector<Value>{Int(1), Int(2)})}));
	auto row = std::make_shared<Elem>(std::make_shared<Var>("a"), std::make_shared<IntLiteral>(0));
	auto statement =
	    std::make_shared<ElemAssign>(row, std::make_shared<IntLiteral>(1), std::make_shared<IntLiteral>(5));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(values->Get("a"), Value(Array(std::vector<Value>{Array(std::vector<Value>{Int(1), Int(5)})})));
}

TEST_F(CompilerTest, Compile_IfWithTrueCondition_ExecutesThenBranch) {
	auto statement = std::make_shared<If>(std::make_shared<IntLiteral>(1),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(2)));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "1\n");
}

TEST_F(CompilerTest, Compile_IfWithFalseCondition_ExecutesElseBranch) {
	auto statement = std::make_shared<If>(std::make_shared<IntLiteral>(0),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                      std::make_shared<Write>(std::make_shared<IntLiteral>(2)));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_F(CompilerTest, Compile_NestedIfs_ExecutesInnerElseBranch) {
	auto inner_then = std::make_shared<If>(std::make_shared<IntLiteral>(0),
	                                       std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                       std::make_shared<Write>(std::make_shared<IntLiteral>(2)));
	auto inner_else = std::make_shared<If>(std::make_shared<IntLiteral>(1),
	                                       std::make_shared<Write>(std::make_shared<IntLiteral>(3)),
	                                       std::make_shared<Write>(std::make_shared<IntLiteral>(4)));
	auto statement = std::make_shared<If>(std::make_shared<IntLiteral>(1), inner_then, inner_else);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_F(CompilerTest, Compile_WhileWithFalseCondition_SkipsBody) {
	auto statement = std::make_shared<While>(std::make_shared<IntLiteral>(0),
	                                         std::make_shared<Write>(std::make_shared<IntLiteral>(1)));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "");
}

TEST_F(CompilerTest, Compile_WhileCountingLoop_RepeatsBodyWhileConditionHolds) {
	values->Set("i", Int(0));
	auto counter = std::make_shared<Var>("i");
	auto condition = std::make_shared<BinOp>(std::make_shared<Lt>(), counter, std::make_shared<IntLiteral>(3));
	auto increment = std::make_shared<VarAssign>(
	    "i",
	    std::make_shared<BinOp>(std::make_shared<Add>(), counter, std::make_shared<IntLiteral>(1)));
	auto body = std::make_shared<Block>(std::vector<IStmtPtr>{std::make_shared<Write>(counter), increment});
	auto statement = std::make_shared<While>(condition, body);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "0\n1\n2\n");
}

TEST_F(CompilerTest, Compile_NestedWhileLoops_RunsInnerLoopForEachOuterIteration) {
	values->Set("i", Int(0));
	auto row = std::make_shared<Var>("i");
	auto column = std::make_shared<Var>("j");
	auto one = std::make_shared<IntLiteral>(1);
	auto two = std::make_shared<IntLiteral>(2);
	auto cell =
	    std::make_shared<BinOp>(std::make_shared<Add>(),
	                            std::make_shared<BinOp>(std::make_shared<Mul>(), row, std::make_shared<IntLiteral>(10)),
	                            column);
	auto inner_body = std::make_shared<Block>(std::vector<IStmtPtr>{
	    std::make_shared<Write>(cell),
	    std::make_shared<VarAssign>("j", std::make_shared<BinOp>(std::make_shared<Add>(), column, one))});
	auto inner = std::make_shared<While>(std::make_shared<BinOp>(std::make_shared<Lt>(), column, two), inner_body);
	auto outer_body = std::make_shared<Block>(std::vector<IStmtPtr>{
	    std::make_shared<VarAssign>("j", std::make_shared<IntLiteral>(0)),
	    inner,
	    std::make_shared<VarAssign>("i", std::make_shared<BinOp>(std::make_shared<Add>(), row, one))});
	auto statement = std::make_shared<While>(std::make_shared<BinOp>(std::make_shared<Lt>(), row, two), outer_body);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "0\n1\n10\n11\n");
}

TEST_F(CompilerTest, Compile_DoWhileWithFalseCondition_ExecutesBodyOnce) {
	auto statement = std::make_shared<DoWhile>(std::make_shared<Write>(std::make_shared<IntLiteral>(7)),
	                                           std::make_shared<IntLiteral>(0));

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "7\n");
}

TEST_F(CompilerTest, Compile_DoWhileCountdown_RepeatsBodyWhileConditionHolds) {
	values->Set("n", Int(3));
	auto counter = std::make_shared<Var>("n");
	auto decrement = std::make_shared<VarAssign>(
	    "n",
	    std::make_shared<BinOp>(std::make_shared<Sub>(), counter, std::make_shared<IntLiteral>(1)));
	auto body = std::make_shared<Block>(std::vector<IStmtPtr>{std::make_shared<Write>(counter), decrement});
	auto statement = std::make_shared<DoWhile>(body, counter);

	ProgramPtr program = compiler.Compile(statement);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "3\n2\n1\n");
}

TEST_F(CompilerTest, Compile_SameCompilerTwice_ProducesIndependentPrograms) {
	auto first = std::make_shared<If>(std::make_shared<IntLiteral>(1),
	                                  std::make_shared<Write>(std::make_shared<IntLiteral>(1)),
	                                  std::make_shared<Write>(std::make_shared<IntLiteral>(2)));
	auto second = std::make_shared<If>(std::make_shared<IntLiteral>(0),
	                                   std::make_shared<Write>(std::make_shared<IntLiteral>(3)),
	                                   std::make_shared<Write>(std::make_shared<IntLiteral>(4)));

	ProgramPtr first_program = compiler.Compile(first);
	ProgramPtr second_program = compiler.Compile(second);
	machine.Execute(first_program);
	machine.Execute(second_program);

	EXPECT_EQ(output.str(), "1\n4\n");
}
