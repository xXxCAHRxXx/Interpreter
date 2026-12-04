#include <memory>
#include <variant>
#include <vector>

#include <gtest/gtest.h>

#include "backend/runtime/environment/Environment.hpp"
#include "backend/tree/evaluator/ExpressionEvaluator.hpp"
#include "error/DivisionByZero.hpp"
#include "error/IndexOutOfBounds.hpp"
#include "error/TypeMismatch.hpp"
#include "error/UndefinedVariable.hpp"
#include "frontend/ast/expression/ArrayLiteral.hpp"
#include "frontend/ast/expression/BinOp.hpp"
#include "frontend/ast/expression/Elem.hpp"
#include "frontend/ast/expression/IntLiteral.hpp"
#include "frontend/ast/expression/Length.hpp"
#include "frontend/ast/expression/StringLiteral.hpp"
#include "frontend/ast/expression/Var.hpp"
#include "operation/binary/arithmetic/Add.hpp"
#include "operation/binary/arithmetic/Div.hpp"
#include "operation/binary/arithmetic/Mul.hpp"
#include "operation/binary/arithmetic/Sub.hpp"
#include "value/Value.hpp"

class ExpressionEvaluatorTest : public ::testing::Test {
protected:
	ExpressionEvaluatorTest()
	: values(std::make_shared<Environment>())
	, evaluator(values) { }

	IValueStorePtr values;
	ExpressionEvaluator evaluator;
};

TEST_F(ExpressionEvaluatorTest, Evaluate_IntLiteral_ReturnsInt) {
	auto literal = std::make_shared<IntLiteral>(17);

	Value value = evaluator.Evaluate(literal);

	EXPECT_EQ(value, Value(Int(17)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_StringLiteral_ReturnsString) {
	auto literal = std::make_shared<StringLiteral>("ab");

	Value value = evaluator.Evaluate(literal);

	EXPECT_EQ(value, Value(String("ab")));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_SameStringLiteralTwice_ReturnsIndependentStrings) {
	auto literal = std::make_shared<StringLiteral>("abc");
	Value first = evaluator.Evaluate(literal);
	std::get<String>(first)[Int(0)] = Int(120);

	Value second = evaluator.Evaluate(literal);

	EXPECT_EQ(second, Value(String("abc")));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_ArrayLiteral_ReturnsElementsInOrder) {
	values->Set("x", Int(2));
	auto literal = std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{std::make_shared<IntLiteral>(1),
	                                                                    std::make_shared<StringLiteral>("ab"),
	                                                                    std::make_shared<Var>("x")});

	Value value = evaluator.Evaluate(literal);

	EXPECT_EQ(value, Value(Array(std::vector<Value>{Int(1), String("ab"), Int(2)})));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_EmptyArrayLiteral_ReturnsEmptyArray) {
	auto literal = std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{});

	Value value = evaluator.Evaluate(literal);

	EXPECT_EQ(value, Value(Array()));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_NestedArrayLiteral_ReturnsNestedArray) {
	auto inner = std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{std::make_shared<IntLiteral>(1)});
	auto outer = std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{inner});

	Value value = evaluator.Evaluate(outer);

	EXPECT_EQ(value, Value(Array(std::vector<Value>{Array(std::vector<Value>{Int(1)})})));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_SameArrayLiteralTwice_ReturnsIndependentArrays) {
	auto literal = std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{std::make_shared<IntLiteral>(1)});
	Value first = evaluator.Evaluate(literal);
	std::get<Array>(first)[Int(0)] = Int(5);

	Value second = evaluator.Evaluate(literal);

	EXPECT_EQ(second, Value(Array(std::vector<Value>{Int(1)})));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_DefinedVar_ReturnsVariableValue) {
	values->Set("x", String("ab"));
	auto variable = std::make_shared<Var>("x");

	Value value = evaluator.Evaluate(variable);

	EXPECT_EQ(value, Value(String("ab")));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_UndefinedVar_ThrowsUndefinedVariable) {
	auto variable = std::make_shared<Var>("x");

	EXPECT_THROW(evaluator.Evaluate(variable), UndefinedVariable);
}

TEST_F(ExpressionEvaluatorTest, Evaluate_NestedBinOp_ReturnsResult) {
	values->Set("x", Int(4));
	auto product =
	    std::make_shared<BinOp>(std::make_shared<Mul>(), std::make_shared<Var>("x"), std::make_shared<IntLiteral>(3));
	auto sum = std::make_shared<BinOp>(std::make_shared<Add>(), std::make_shared<IntLiteral>(2), product);

	Value value = evaluator.Evaluate(sum);

	EXPECT_EQ(value, Value(Int(14)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_NonCommutativeBinOp_KeepsOperandOrder) {
	auto difference = std::make_shared<BinOp>(std::make_shared<Sub>(),
	                                          std::make_shared<IntLiteral>(10),
	                                          std::make_shared<IntLiteral>(3));

	Value value = evaluator.Evaluate(difference);

	EXPECT_EQ(value, Value(Int(7)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_BinOpOnStrings_ReturnsConcatenation) {
	auto sum = std::make_shared<BinOp>(std::make_shared<Add>(),
	                                   std::make_shared<StringLiteral>("ab"),
	                                   std::make_shared<StringLiteral>("cd"));

	Value value = evaluator.Evaluate(sum);

	EXPECT_EQ(value, Value(String("abcd")));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_DivisionByZero_ThrowsDivisionByZero) {
	auto quotient = std::make_shared<BinOp>(std::make_shared<Div>(),
	                                        std::make_shared<IntLiteral>(1),
	                                        std::make_shared<IntLiteral>(0));

	EXPECT_THROW(evaluator.Evaluate(quotient), DivisionByZero);
}

TEST_F(ExpressionEvaluatorTest, Evaluate_BinOpOnArrayAndInt_ThrowsTypeMismatch) {
	auto difference = std::make_shared<BinOp>(std::make_shared<Sub>(),
	                                          std::make_shared<ArrayLiteral>(std::vector<IExprPtr>{}),
	                                          std::make_shared<IntLiteral>(1));

	EXPECT_THROW(evaluator.Evaluate(difference), TypeMismatch);
}

TEST_F(ExpressionEvaluatorTest, Evaluate_ElemOfString_ReturnsCharacterCode) {
	auto element = std::make_shared<Elem>(std::make_shared<StringLiteral>("abc"), std::make_shared<IntLiteral>(1));

	Value value = evaluator.Evaluate(element);

	EXPECT_EQ(value, Value(Int(98)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_ElemOfArrayVariable_ReturnsElement) {
	values->Set("a", Array(std::vector<Value>{Int(10), Int(20)}));
	auto element = std::make_shared<Elem>(std::make_shared<Var>("a"), std::make_shared<IntLiteral>(1));

	Value value = evaluator.Evaluate(element);

	EXPECT_EQ(value, Value(Int(20)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_NestedElem_ReturnsInnerElement) {
	values->Set(
	    "a",
	    Array(std::vector<Value>{Array(std::vector<Value>{Int(1), Int(2)}), Array(std::vector<Value>{Int(3)})}));
	auto row = std::make_shared<Elem>(std::make_shared<Var>("a"), std::make_shared<IntLiteral>(0));
	auto element = std::make_shared<Elem>(row, std::make_shared<IntLiteral>(1));

	Value value = evaluator.Evaluate(element);

	EXPECT_EQ(value, Value(Int(2)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_ElemWithIndexEqualToSize_ThrowsIndexOutOfBounds) {
	values->Set("a", Array(std::vector<Value>{Int(10), Int(20)}));
	auto element = std::make_shared<Elem>(std::make_shared<Var>("a"), std::make_shared<IntLiteral>(2));

	EXPECT_THROW(evaluator.Evaluate(element), IndexOutOfBounds);
}

TEST_F(ExpressionEvaluatorTest, Evaluate_ElemOfInt_ThrowsTypeMismatch) {
	auto element = std::make_shared<Elem>(std::make_shared<IntLiteral>(5), std::make_shared<IntLiteral>(0));

	EXPECT_THROW(evaluator.Evaluate(element), TypeMismatch);
}

TEST_F(ExpressionEvaluatorTest, Evaluate_LengthOfString_ReturnsCharacterCount) {
	auto length = std::make_shared<Length>(std::make_shared<StringLiteral>("abc"));

	Value value = evaluator.Evaluate(length);

	EXPECT_EQ(value, Value(Int(3)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_LengthOfArrayVariable_ReturnsElementCount) {
	values->Set("a", Array(std::vector<Value>{Int(10), Int(20)}));
	auto length = std::make_shared<Length>(std::make_shared<Var>("a"));

	Value value = evaluator.Evaluate(length);

	EXPECT_EQ(value, Value(Int(2)));
}

TEST_F(ExpressionEvaluatorTest, Evaluate_LengthOfInt_ThrowsTypeMismatch) {
	auto length = std::make_shared<Length>(std::make_shared<IntLiteral>(5));

	EXPECT_THROW(evaluator.Evaluate(length), TypeMismatch);
}

TEST_F(ExpressionEvaluatorTest, Evaluate_SameEvaluatorTwice_ReturnsIndependentResults) {
	auto sum = std::make_shared<BinOp>(std::make_shared<Add>(),
	                                   std::make_shared<IntLiteral>(1),
	                                   std::make_shared<IntLiteral>(2));
	evaluator.Evaluate(sum);

	Value value = evaluator.Evaluate(std::make_shared<IntLiteral>(5));

	EXPECT_EQ(value, Value(Int(5)));
}
