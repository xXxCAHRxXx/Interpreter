#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "backend/runtime/io/StreamOutput.hpp"
#include "value/Value.hpp"

TEST(StreamOutputTest, Write_Int_WritesNumberWithNewline) {
	std::ostringstream stream;
	StreamOutput output(stream);

	output.Write(Int(42));

	EXPECT_EQ(stream.str(), "42\n");
}

TEST(StreamOutputTest, Write_NegativeInt_WritesMinusSign) {
	std::ostringstream stream;
	StreamOutput output(stream);

	output.Write(Int(-7));

	EXPECT_EQ(stream.str(), "-7\n");
}

TEST(StreamOutputTest, Write_String_WritesQuotedTextWithNewline) {
	std::ostringstream stream;
	StreamOutput output(stream);

	output.Write(String("ab"));

	EXPECT_EQ(stream.str(), "\"ab\"\n");
}

TEST(StreamOutputTest, Write_Array_WritesElementsWithNewline) {
	std::ostringstream stream;
	StreamOutput output(stream);

	output.Write(Array(std::vector<Value>{Int(1), String("ab")}));

	EXPECT_EQ(stream.str(), "[1, \"ab\"]\n");
}

TEST(StreamOutputTest, Write_SeveralValues_WritesEachOnOwnLine) {
	std::ostringstream stream;
	StreamOutput output(stream);

	output.Write(Int(1));
	output.Write(String("ab"));
	output.Write(Array());

	EXPECT_EQ(stream.str(), "1\n\"ab\"\n[]\n");
}
