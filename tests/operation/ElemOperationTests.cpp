#include <variant>
#include <vector>

#include <gtest/gtest.h>

#include "error/IndexOutOfBounds.hpp"
#include "error/TypeMismatch.hpp"
#include "operation/ElemOperation.hpp"
#include "value/Value.hpp"

TEST(ElemOperationTest, Apply_StringAndValidIndex_ReturnsCharacterCode) {
	ElemOperation operation;
	String text("abc");

	Value result = operation.Apply(text, Int(1));

	EXPECT_EQ(result, Value(Int(98)));
}

TEST(ElemOperationTest, Apply_StringIndexEqualToSize_ThrowsIndexOutOfBounds) {
	ElemOperation operation;
	String text("abc");

	EXPECT_THROW(operation.Apply(text, Int(3)), IndexOutOfBounds);
}

TEST(ElemOperationTest, Apply_ArrayAndValidIndex_ReturnsElement) {
	ElemOperation operation;
	Array array(std::vector<Value>{Int(1), String("ab")});

	Value result = operation.Apply(array, Int(1));

	EXPECT_EQ(result, Value(String("ab")));
}

TEST(ElemOperationTest, Apply_ArrayNegativeIndex_ThrowsIndexOutOfBounds) {
	ElemOperation operation;
	Array array(std::vector<Value>{Int(1), Int(2)});

	EXPECT_THROW(operation.Apply(array, Int(-1)), IndexOutOfBounds);
}

TEST(ElemOperationTest, Apply_NestedArray_ResultSharesElementsWithContainer) {
	ElemOperation operation;
	Array inner(std::vector<Value>{Int(1)});
	Array outer(std::vector<Value>{inner});
	Value result = operation.Apply(outer, Int(0));

	std::get<Array>(result)[Int(0)] = Int(5);

	EXPECT_EQ(inner[Int(0)], Value(Int(5)));
}

TEST(ElemOperationTest, Apply_IntContainer_ThrowsTypeMismatch) {
	ElemOperation operation;

	EXPECT_THROW(operation.Apply(Int(5), Int(0)), TypeMismatch);
}

TEST(ElemOperationTest, Apply_StringIndex_ThrowsTypeMismatch) {
	ElemOperation operation;
	Array array(std::vector<Value>{Int(1)});

	EXPECT_THROW(operation.Apply(array, String("0")), TypeMismatch);
}

TEST(ElemOperationTest, Apply_ArrayIndex_ThrowsTypeMismatch) {
	ElemOperation operation;
	String text("abc");

	EXPECT_THROW(operation.Apply(text, Array()), TypeMismatch);
}
