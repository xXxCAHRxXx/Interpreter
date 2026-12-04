#include <sstream>
#include <variant>
#include <vector>

#include <gtest/gtest.h>

#include "error/IndexOutOfBounds.hpp"
#include "value/Value.hpp"

TEST(ArrayTest, Size_DefaultConstructed_ReturnsZero) {
	Array array;

	std::size_t result = array.Size();

	EXPECT_EQ(result, 0u);
}

TEST(ArrayTest, Size_ConstructedFromElements_ReturnsElementCount) {
	Array array(std::vector<Value>{Int(1), String("ab"), Array()});

	std::size_t result = array.Size();

	EXPECT_EQ(result, 3u);
}

TEST(ArrayTest, OperatorIndex_ValidIndex_ReturnsElement) {
	Array array(std::vector<Value>{Int(1), String("ab")});

	Value result = array[Int(1)];

	EXPECT_EQ(std::get<String>(result), String("ab"));
}

TEST(ArrayTest, OperatorIndex_NegativeIndex_ThrowsIndexOutOfBounds) {
	Array array(std::vector<Value>{Int(1), Int(2)});

	EXPECT_THROW(array[Int(-1)], IndexOutOfBounds);
}

TEST(ArrayTest, OperatorIndex_IndexEqualToSize_ThrowsIndexOutOfBounds) {
	Array array(std::vector<Value>{Int(1), Int(2)});

	EXPECT_THROW(array[Int(2)], IndexOutOfBounds);
}

TEST(ArrayTest, OperatorIndex_EmptyArray_ThrowsIndexOutOfBounds) {
	Array array;

	EXPECT_THROW(array[Int(0)], IndexOutOfBounds);
}

TEST(ArrayTest, OperatorIndex_AssignThroughResult_ChangesElement) {
	Array array(std::vector<Value>{Int(1), Int(2)});

	array[Int(0)] = Int(5);

	EXPECT_EQ(std::get<Int>(array[Int(0)]), Int(5));
}

TEST(ArrayTest, OperatorIndex_AssignOtherKind_ReplacesElement) {
	Array array(std::vector<Value>{Int(1), Int(2)});

	array[Int(0)] = String("x");

	EXPECT_TRUE(std::holds_alternative<String>(array[Int(0)]));
}

TEST(ArrayTest, OperatorIndex_CopyOfArray_ChangesCopyToo) {
	Array array(std::vector<Value>{Int(1), Int(2)});
	Array copy = array;

	array[Int(0)] = Int(5);

	EXPECT_EQ(std::get<Int>(copy[Int(0)]), Int(5));
}

TEST(ArrayTest, Begin_Elements_IteratesInOrder) {
	Array array(std::vector<Value>{Int(1), Int(2), Int(3)});
	std::vector<Value> elements;

	for (const auto& element : array) {
		elements.push_back(element);
	}

	EXPECT_EQ(elements, (std::vector<Value>{Int(1), Int(2), Int(3)}));
}

TEST(ArrayTest, Begin_EmptyArray_EqualsEnd) {
	Array array;

	bool result = array.begin() == array.end();

	EXPECT_TRUE(result);
}

TEST(ArrayTest, OperatorEqual_SameElementsDifferentBuffers_ReturnsTrue) {
	Array lhs(std::vector<Value>{Int(1), String("ab")});
	Array rhs(std::vector<Value>{Int(1), String("ab")});

	bool result = lhs == rhs;

	EXPECT_TRUE(result);
}

TEST(ArrayTest, OperatorEqual_DifferentSizes_ReturnsFalse) {
	Array lhs(std::vector<Value>{Int(1)});
	Array rhs(std::vector<Value>{Int(1), Int(2)});

	bool result = lhs == rhs;

	EXPECT_FALSE(result);
}

TEST(ArrayTest, OperatorEqual_DifferentElementKinds_ReturnsFalse) {
	Array lhs(std::vector<Value>{Int(1)});
	Array rhs(std::vector<Value>{String("1")});

	bool result = lhs == rhs;

	EXPECT_FALSE(result);
}

TEST(ArrayTest, OperatorEqual_EqualNestedArrays_ReturnsTrue) {
	Array lhs(std::vector<Value>{Array(std::vector<Value>{Int(1)})});
	Array rhs(std::vector<Value>{Array(std::vector<Value>{Int(1)})});

	bool result = lhs == rhs;

	EXPECT_TRUE(result);
}

TEST(ArrayTest, OperatorOutput_Empty_WritesBrackets) {
	Array array;
	std::ostringstream out;

	out << array;

	EXPECT_EQ(out.str(), "[]");
}

TEST(ArrayTest, OperatorOutput_Numbers_WritesCommaSeparated) {
	Array array(std::vector<Value>{Int(1), Int(2)});
	std::ostringstream out;

	out << array;

	EXPECT_EQ(out.str(), "[1, 2]");
}

TEST(ArrayTest, OperatorOutput_NestedAndMixed_WritesEveryElement) {
	Array array(std::vector<Value>{Int(1), String("ab"), Array(std::vector<Value>{Int(2)})});
	std::ostringstream out;

	out << array;

	EXPECT_EQ(out.str(), "[1, \"ab\", [2]]");
}

TEST(ArrayTest, OperatorInput_EmptyBrackets_ReadsEmptyArray) {
	std::istringstream in("[]");
	Array array(std::vector<Value>{Int(1)});

	in >> array;

	EXPECT_EQ(array, Array());
}

TEST(ArrayTest, OperatorInput_Numbers_ReadsElements) {
	std::istringstream in("[1, 2]");
	Array array;

	in >> array;

	EXPECT_EQ(array, Array(std::vector<Value>{Int(1), Int(2)}));
}

TEST(ArrayTest, OperatorInput_SpacesAroundElements_ReadsElements) {
	std::istringstream in("  [ -1 ,2 ]  ");
	Array array;

	in >> array;

	EXPECT_EQ(array, Array(std::vector<Value>{Int(-1), Int(2)}));
}

TEST(ArrayTest, OperatorInput_NestedAndMixed_ReadsElements) {
	std::istringstream in("[1, \"ab\", [2, 'c']]");
	Array array;

	in >> array;

	EXPECT_EQ(array, Array(std::vector<Value>{Int(1), String("ab"), Array(std::vector<Value>{Int(2), Int(99)})}));
}

TEST(ArrayTest, OperatorInput_MissingComma_SetsFailState) {
	std::istringstream in("[1 2]");
	Array array;

	in >> array;

	EXPECT_TRUE(in.fail());
}

TEST(ArrayTest, OperatorInput_TrailingComma_SetsFailState) {
	std::istringstream in("[1,]");
	Array array;

	in >> array;

	EXPECT_TRUE(in.fail());
}

TEST(ArrayTest, OperatorInput_Unclosed_SetsFailState) {
	std::istringstream in("[1");
	Array array;

	in >> array;

	EXPECT_TRUE(in.fail());
}

TEST(ArrayTest, OperatorInput_NoOpeningBracket_SetsFailState) {
	std::istringstream in("1]");
	Array array;

	in >> array;

	EXPECT_TRUE(in.fail());
}

TEST(ArrayTest, OperatorInput_FailedRead_KeepsPreviousValue) {
	std::istringstream in("[1 2]");
	Array array(std::vector<Value>{Int(7)});

	in >> array;

	EXPECT_EQ(array, Array(std::vector<Value>{Int(7)}));
}
