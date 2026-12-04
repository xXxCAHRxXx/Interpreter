#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "operation/WriteOperation.hpp"
#include "value/Value.hpp"

TEST(WriteOperationTest, Apply_Int_WritesNumber) {
	WriteOperation operation;
	std::ostringstream out;

	operation.Apply(out, Int(-5));

	EXPECT_EQ(out.str(), "-5");
}

TEST(WriteOperationTest, Apply_String_WritesInQuotes) {
	WriteOperation operation;
	std::ostringstream out;

	operation.Apply(out, String("ab"));

	EXPECT_EQ(out.str(), "\"ab\"");
}

TEST(WriteOperationTest, Apply_Array_WritesEveryElement) {
	WriteOperation operation;
	std::ostringstream out;
	Array array(std::vector<Value>{Int(1), String("ab"), Array(std::vector<Value>{Int(2)})});

	operation.Apply(out, array);

	EXPECT_EQ(out.str(), "[1, \"ab\", [2]]");
}

TEST(WriteOperationTest, Apply_ChainedOutput_ContinuesSameStream) {
	WriteOperation operation;
	std::ostringstream out;

	operation.Apply(out, Int(1)) << '!';

	EXPECT_EQ(out.str(), "1!");
}

TEST(WriteOperationTest, Apply_SeveralValues_WritesWithoutSeparator) {
	WriteOperation operation;
	std::ostringstream out;

	operation.Apply(out, Int(1));
	operation.Apply(out, String("ab"));

	EXPECT_EQ(out.str(), "1\"ab\"");
}
