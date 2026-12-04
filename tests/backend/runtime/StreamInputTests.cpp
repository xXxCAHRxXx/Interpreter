#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "backend/runtime/io/StreamInput.hpp"
#include "error/InvalidInput.hpp"
#include "value/Value.hpp"

TEST(StreamInputTest, Read_Number_ReturnsInt) {
	std::istringstream stream("42");
	StreamInput input(stream);

	Value value = input.Read();

	EXPECT_EQ(value, Value(Int(42)));
}

TEST(StreamInputTest, Read_NegativeNumber_ReturnsNegativeInt) {
	std::istringstream stream("-17");
	StreamInput input(stream);

	Value value = input.Read();

	EXPECT_EQ(value, Value(Int(-17)));
}

TEST(StreamInputTest, Read_CharacterLiteral_ReturnsCharacterCode) {
	std::istringstream stream("'z'");
	StreamInput input(stream);

	Value value = input.Read();

	EXPECT_EQ(value, Value(Int(122)));
}

TEST(StreamInputTest, Read_QuotedText_ReturnsString) {
	std::istringstream stream("\"a b\"");
	StreamInput input(stream);

	Value value = input.Read();

	EXPECT_EQ(value, Value(String("a b")));
}

TEST(StreamInputTest, Read_Brackets_ReturnsArray) {
	std::istringstream stream("[1, \"ab\", [2]]");
	StreamInput input(stream);

	Value value = input.Read();

	EXPECT_EQ(value, Value(Array(std::vector<Value>{Int(1), String("ab"), Array(std::vector<Value>{Int(2)})})));
}

TEST(StreamInputTest, Read_SeveralValues_ReturnsThemInOrder) {
	std::istringstream stream("1\n\"ab\" [2]");
	StreamInput input(stream);

	Value first = input.Read();
	Value second = input.Read();
	Value third = input.Read();

	EXPECT_EQ(first, Value(Int(1)));
	EXPECT_EQ(second, Value(String("ab")));
	EXPECT_EQ(third, Value(Array(std::vector<Value>{Int(2)})));
}

TEST(StreamInputTest, Read_Word_ThrowsInvalidInput) {
	std::istringstream stream("abc");
	StreamInput input(stream);

	EXPECT_THROW(input.Read(), InvalidInput);
}

TEST(StreamInputTest, Read_EmptyStream_ThrowsInvalidInput) {
	std::istringstream stream("");
	StreamInput input(stream);

	EXPECT_THROW(input.Read(), InvalidInput);
}

TEST(StreamInputTest, Read_AfterLastValue_ThrowsInvalidInput) {
	std::istringstream stream("5");
	StreamInput input(stream);
	input.Read();

	EXPECT_THROW(input.Read(), InvalidInput);
}

TEST(StreamInputTest, Read_OutOfRangeNumber_ThrowsInvalidInput) {
	std::istringstream stream("2147483648");
	StreamInput input(stream);

	EXPECT_THROW(input.Read(), InvalidInput);
}

TEST(StreamInputTest, Read_UnclosedArray_ThrowsInvalidInput) {
	std::istringstream stream("[1, 2");
	StreamInput input(stream);

	EXPECT_THROW(input.Read(), InvalidInput);
}
