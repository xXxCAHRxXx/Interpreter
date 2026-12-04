#include <vector>

#include <gtest/gtest.h>

#include "error/IndexOutOfBounds.hpp"
#include "error/InvalidCharCode.hpp"
#include "error/TypeMismatch.hpp"
#include "operation/ElemAssignOperation.hpp"
#include "value/Value.hpp"

TEST(ElemAssignOperationTest, Apply_StringAndCharacterCode_ChangesCharacter) {
	ElemAssignOperation operation;
	String text("abc");

	operation.Apply(text, Int(0), Int(120));

	EXPECT_EQ(text.GetValue(), "xbc");
}

TEST(ElemAssignOperationTest, Apply_StringAndCodeAbove255_ThrowsInvalidCharCode) {
	ElemAssignOperation operation;
	String text("abc");

	EXPECT_THROW(operation.Apply(text, Int(0), Int(256)), InvalidCharCode);
}

TEST(ElemAssignOperationTest, Apply_StringIndexEqualToSize_ThrowsIndexOutOfBounds) {
	ElemAssignOperation operation;
	String text("abc");

	EXPECT_THROW(operation.Apply(text, Int(3), Int(120)), IndexOutOfBounds);
}

TEST(ElemAssignOperationTest, Apply_StringAndStringValue_ThrowsTypeMismatch) {
	ElemAssignOperation operation;
	String text("abc");

	EXPECT_THROW(operation.Apply(text, Int(0), String("x")), TypeMismatch);
}

TEST(ElemAssignOperationTest, Apply_ArrayAndInt_ChangesElement) {
	ElemAssignOperation operation;
	Array array(std::vector<Value>{Int(1), Int(2)});

	operation.Apply(array, Int(1), Int(5));

	EXPECT_EQ(array, Array(std::vector<Value>{Int(1), Int(5)}));
}

TEST(ElemAssignOperationTest, Apply_ArrayAndString_ReplacesElementKind) {
	ElemAssignOperation operation;
	Array array(std::vector<Value>{Int(1), Int(2)});

	operation.Apply(array, Int(0), String("ab"));

	EXPECT_EQ(array, Array(std::vector<Value>{String("ab"), Int(2)}));
}

TEST(ElemAssignOperationTest, Apply_ArrayAndArray_StoresNestedArray) {
	ElemAssignOperation operation;
	Array array(std::vector<Value>{Int(1)});

	operation.Apply(array, Int(0), Array(std::vector<Value>{Int(7)}));

	EXPECT_EQ(array, Array(std::vector<Value>{Array(std::vector<Value>{Int(7)})}));
}

TEST(ElemAssignOperationTest, Apply_ArrayIndexEqualToSize_ThrowsIndexOutOfBounds) {
	ElemAssignOperation operation;
	Array array(std::vector<Value>{Int(1), Int(2)});

	EXPECT_THROW(operation.Apply(array, Int(2), Int(5)), IndexOutOfBounds);
}

TEST(ElemAssignOperationTest, Apply_NonIntIndex_ThrowsTypeMismatch) {
	ElemAssignOperation operation;
	Array array(std::vector<Value>{Int(1), Int(2)});

	EXPECT_THROW(operation.Apply(array, String("0"), Int(5)), TypeMismatch);
}

TEST(ElemAssignOperationTest, Apply_IntContainer_ThrowsTypeMismatch) {
	ElemAssignOperation operation;

	EXPECT_THROW(operation.Apply(Int(5), Int(0), Int(1)), TypeMismatch);
}
