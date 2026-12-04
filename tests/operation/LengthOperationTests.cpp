#include <vector>

#include <gtest/gtest.h>

#include "error/TypeMismatch.hpp"
#include "operation/LengthOperation.hpp"
#include "value/Value.hpp"

TEST(LengthOperationTest, Apply_String_ReturnsCharacterCount) {
	LengthOperation operation;
	String text("abc");

	Int result = operation.Apply(text);

	EXPECT_EQ(result, Int(3));
}

TEST(LengthOperationTest, Apply_EmptyString_ReturnsZero) {
	LengthOperation operation;
	String text;

	Int result = operation.Apply(text);

	EXPECT_EQ(result, Int(0));
}

TEST(LengthOperationTest, Apply_Array_ReturnsElementCount) {
	LengthOperation operation;
	Array array(std::vector<Value>{Int(1), String("ab"), Array()});

	Int result = operation.Apply(array);

	EXPECT_EQ(result, Int(3));
}

TEST(LengthOperationTest, Apply_EmptyArray_ReturnsZero) {
	LengthOperation operation;
	Array array;

	Int result = operation.Apply(array);

	EXPECT_EQ(result, Int(0));
}

TEST(LengthOperationTest, Apply_NestedArrays_CountsOnlyOuterElements) {
	LengthOperation operation;
	Array array(std::vector<Value>{Array(std::vector<Value>{Int(1), Int(2)}), Array(std::vector<Value>{Int(3)})});

	Int result = operation.Apply(array);

	EXPECT_EQ(result, Int(2));
}

TEST(LengthOperationTest, Apply_Int_ThrowsTypeMismatch) {
	LengthOperation operation;

	EXPECT_THROW(operation.Apply(Int(5)), TypeMismatch);
}
