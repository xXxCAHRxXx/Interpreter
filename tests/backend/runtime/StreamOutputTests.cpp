#include <sstream>
#include <vector>

#include <gtest/gtest.h>

#include "backend/runtime/io/StreamOutput.hpp"
#include "error/RuntimeError.hpp"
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

TEST(StreamOutputTest, Write_ArrayCycle_ThrowsAndClearsPath) {
	std::ostringstream stream;
	StreamOutput output(stream);
	Array array(std::vector<Value>{Int(7)});
	array[Int(0)] = array;

	EXPECT_THROW(output.Write(array), RuntimeError);
	array[Int(0)] = Int(7);
	stream.str("");

	output.Write(Array(std::vector<Value>{array, array}));
	EXPECT_EQ(stream.str(), "[[7], [7]]\n");
}

TEST(StreamOutputTest, Write_ListCycleThroughArray_Throws) {
	std::ostringstream stream;
	StreamOutput output(stream);
	Array head(std::vector<Value>{Int(1)});
	SExpr list("cons", Array(std::vector<Value>{head, SExpr()}));
	head[Int(0)] = list;

	EXPECT_THROW(output.Write(list), RuntimeError);
	head[Int(0)] = Int(1);
}

TEST(StreamOutputTest, Write_ListCycleThroughTail_Throws) {
	std::ostringstream stream;
	StreamOutput output(stream);
	Array fields(std::vector<Value>{Int(1), SExpr()});
	SExpr list("cons", fields);
	fields[Int(1)] = list;

	EXPECT_THROW(output.Write(list), RuntimeError);
	fields[Int(1)] = SExpr();
}

TEST(StreamOutputTest, Write_SharedList_WritesEachOccurrence) {
	std::ostringstream stream;
	StreamOutput output(stream);
	SExpr list("cons", Array(std::vector<Value>{Int(1), SExpr()}));

	output.Write(Array(std::vector<Value>{list, list}));

	EXPECT_EQ(stream.str(), "[{1}, {1}]\n");
}
