#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "operation/ReadOperation.hpp"
#include "value/Value.hpp"

TEST(ReadOperationTest, Apply_Number_ReadsInt) {
	ReadOperation operation;
	std::istringstream in("42");
	Value value;

	operation.Apply(in, value);

	EXPECT_EQ(value, Value(Int(42)));
}

TEST(ReadOperationTest, Apply_CharacterLiteral_ReadsCharacterCode) {
	ReadOperation operation;
	std::istringstream in("'a'");
	Value value;

	operation.Apply(in, value);

	EXPECT_EQ(value, Value(Int(97)));
}

TEST(ReadOperationTest, Apply_QuotedText_ReadsString) {
	ReadOperation operation;
	std::istringstream in("\"ab\"");
	Value value;

	operation.Apply(in, value);

	EXPECT_EQ(value, Value(String("ab")));
}

TEST(ReadOperationTest, Apply_Brackets_ReadsArray) {
	ReadOperation operation;
	std::istringstream in("[1, \"ab\"]");
	Value value;

	operation.Apply(in, value);

	EXPECT_EQ(value, Value(Array(std::vector<Value>{Int(1), String("ab")})));
}

TEST(ReadOperationTest, Apply_SpacesBeforeQuotedText_ReadsString) {
	ReadOperation operation;
	std::istringstream in(" \n \"ab\"");
	Value value;

	operation.Apply(in, value);

	EXPECT_EQ(value, Value(String("ab")));
}

TEST(ReadOperationTest, Apply_SeveralValues_ReadsThemInOrder) {
	ReadOperation operation;
	std::istringstream in("1 \"ab\"\n[2]");
	Value first;
	Value second;
	Value third;

	operation.Apply(in, first);
	operation.Apply(in, second);
	operation.Apply(in, third);

	EXPECT_EQ(first, Value(Int(1)));
	EXPECT_EQ(second, Value(String("ab")));
	EXPECT_EQ(third, Value(Array(std::vector<Value>{Int(2)})));
}

TEST(ReadOperationTest, Apply_BareSExpr_StopsAtTheLineBreak) {
	ReadOperation operation;
	std::istringstream in("Nil \t\n42");
	Value value;

	ASSERT_TRUE(operation.Apply(in, value));
	EXPECT_EQ(value, Value(SExpr("Nil", Array())));
	EXPECT_EQ(in.peek(), '\n');

	ASSERT_TRUE(operation.Apply(in, value));
	EXPECT_EQ(value, Value(Int(42)));
}

TEST(ReadOperationTest, Apply_Word_SetsFailState) {
	ReadOperation operation;
	std::istringstream in("abc");
	Value value;

	operation.Apply(in, value);

	EXPECT_TRUE(in.fail());
}

TEST(ReadOperationTest, Apply_EmptyStream_SetsFailState) {
	ReadOperation operation;
	std::istringstream in("");
	Value value;

	operation.Apply(in, value);

	EXPECT_TRUE(in.fail());
}

TEST(ReadOperationTest, Apply_UnclosedQuote_SetsFailState) {
	ReadOperation operation;
	std::istringstream in("\"ab");
	Value value;

	operation.Apply(in, value);

	EXPECT_TRUE(in.fail());
}

TEST(ReadOperationTest, Apply_FailedRead_KeepsPreviousValue) {
	ReadOperation operation;
	std::istringstream in("[1, 2");
	Value value = String("old");

	operation.Apply(in, value);

	EXPECT_EQ(value, Value(String("old")));
}

TEST(ReadOperationTest, Apply_ArrayWithInvalidSeparator_LeavesItInTheStream) {
	ReadOperation operation;
	std::istringstream in("[1 x");
	Value value;

	EXPECT_FALSE(operation.Apply(in, value));
	in.clear();
	EXPECT_EQ(in.peek(), 'x');
}
