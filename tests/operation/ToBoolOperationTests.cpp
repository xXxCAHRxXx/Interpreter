#include <gtest/gtest.h>

#include "error/TypeMismatch.hpp"
#include "operation/ToBoolOperation.hpp"
#include "value/Value.hpp"

TEST(ToBoolOperationTest, Apply_Zero_ReturnsFalse) {
	ToBoolOperation operation;

	bool result = operation.Apply(Int(0));

	EXPECT_FALSE(result);
}

TEST(ToBoolOperationTest, Apply_Positive_ReturnsTrue) {
	ToBoolOperation operation;

	bool result = operation.Apply(Int(7));

	EXPECT_TRUE(result);
}

TEST(ToBoolOperationTest, Apply_Negative_ReturnsTrue) {
	ToBoolOperation operation;

	bool result = operation.Apply(Int(-1));

	EXPECT_TRUE(result);
}

TEST(ToBoolOperationTest, Apply_String_ThrowsTypeMismatch) {
	ToBoolOperation operation;

	EXPECT_THROW(operation.Apply(String("0")), TypeMismatch);
}

TEST(ToBoolOperationTest, Apply_Array_ThrowsTypeMismatch) {
	ToBoolOperation operation;

	EXPECT_THROW(operation.Apply(Array()), TypeMismatch);
}
