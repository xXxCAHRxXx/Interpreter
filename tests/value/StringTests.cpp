#include <compare>
#include <sstream>

#include <gtest/gtest.h>

#include "error/IndexOutOfBounds.hpp"
#include "error/InvalidCharCode.hpp"
#include "value/Int.hpp"
#include "value/String.hpp"

TEST(StringTest, Size_DefaultConstructed_ReturnsZero) {
	String text;

	std::size_t result = text.Size();

	EXPECT_EQ(result, 0u);
}

TEST(StringTest, Size_ConstructedFromText_ReturnsCharacterCount) {
	String text("abc");

	std::size_t result = text.Size();

	EXPECT_EQ(result, 3u);
}

TEST(StringTest, Size_MultibyteCharacter_CountsBytes) {
	String text("\xd0\xb4");

	std::size_t result = text.Size();

	EXPECT_EQ(result, 2u);
}

TEST(StringTest, OperatorIndex_ValidIndex_ReturnsCharacterCode) {
	String text("abc");

	Int result(text[Int(1)]);

	EXPECT_EQ(result, Int(98));
}

TEST(StringTest, OperatorIndex_ByteAbove127_ReturnsUnsignedCode) {
	String text("\xff");

	Int result(text[Int(0)]);

	EXPECT_EQ(result, Int(255));
}

TEST(StringTest, OperatorIndex_NegativeIndex_ThrowsIndexOutOfBounds) {
	String text("abc");

	EXPECT_THROW(text[Int(-1)], IndexOutOfBounds);
}

TEST(StringTest, OperatorIndex_IndexEqualToSize_ThrowsIndexOutOfBounds) {
	String text("abc");

	EXPECT_THROW(text[Int(3)], IndexOutOfBounds);
}

TEST(StringTest, OperatorIndex_EmptyString_ThrowsIndexOutOfBounds) {
	String text;

	EXPECT_THROW(text[Int(0)], IndexOutOfBounds);
}

TEST(StringTest, ReferenceAssign_ValidCode_ChangesCharacter) {
	String text("abc");

	text[Int(0)] = Int(120);

	EXPECT_EQ(text.GetValue(), "xbc");
}

TEST(StringTest, ReferenceAssign_MaximalCode_StoresByte) {
	String text("abc");

	text[Int(0)] = Int(255);

	EXPECT_EQ(text.GetValue()[0], '\xff');
}

TEST(StringTest, ReferenceAssign_CodeAbove255_ThrowsInvalidCharCode) {
	String text("abc");

	EXPECT_THROW(text[Int(0)] = Int(256), InvalidCharCode);
}

TEST(StringTest, ReferenceAssign_NegativeCode_ThrowsInvalidCharCode) {
	String text("abc");

	EXPECT_THROW(text[Int(0)] = Int(-1), InvalidCharCode);
}

TEST(StringTest, ReferenceAssign_CopyOfString_ChangesCopyToo) {
	String text("abc");
	String copy = text;

	text[Int(0)] = Int(120);

	EXPECT_EQ(copy.GetValue(), "xbc");
}

TEST(StringTest, OperatorPlus_TwoTexts_ReturnsConcatenation) {
	String lhs("ab");
	String rhs("cd");

	String result = lhs + rhs;

	EXPECT_EQ(result.GetValue(), "abcd");
}

TEST(StringTest, OperatorPlus_EmptyRhs_ReturnsSameText) {
	String lhs("ab");
	String rhs;

	String result = lhs + rhs;

	EXPECT_EQ(result.GetValue(), "ab");
}

TEST(StringTest, OperatorPlus_ChangeResult_KeepsOperandsUnchanged) {
	String lhs("ab");
	String rhs("cd");
	String result = lhs + rhs;

	result[Int(0)] = Int(120);

	EXPECT_EQ(lhs.GetValue(), "ab");
}

TEST(StringTest, OperatorEqual_SameTextDifferentBuffers_ReturnsTrue) {
	String lhs("abc");
	String rhs("abc");

	bool result = lhs == rhs;

	EXPECT_TRUE(result);
}

TEST(StringTest, OperatorEqual_DifferentTexts_ReturnsFalse) {
	String lhs("abc");
	String rhs("abd");

	bool result = lhs == rhs;

	EXPECT_FALSE(result);
}

TEST(StringTest, OperatorEqual_PrefixAndLongerText_ReturnsFalse) {
	String lhs("ab");
	String rhs("abc");

	bool result = lhs == rhs;

	EXPECT_FALSE(result);
}

TEST(StringTest, OperatorThreeWay_LexicographicallySmaller_ReturnsLess) {
	String lhs("ab");
	String rhs("b");

	std::strong_ordering result = lhs <=> rhs;

	EXPECT_EQ(result, std::strong_ordering::less);
}

TEST(StringTest, OperatorThreeWay_Prefix_ReturnsLess) {
	String lhs("a");
	String rhs("ab");

	std::strong_ordering result = lhs <=> rhs;

	EXPECT_EQ(result, std::strong_ordering::less);
}

TEST(StringTest, OperatorThreeWay_SameText_ReturnsEqual) {
	String lhs("abc");
	String rhs("abc");

	std::strong_ordering result = lhs <=> rhs;

	EXPECT_EQ(result, std::strong_ordering::equal);
}

TEST(StringTest, OperatorThreeWay_ByteAbove127_ComparesAsUnsigned) {
	String lhs("\xff");
	String rhs("a");

	std::strong_ordering result = lhs <=> rhs;

	EXPECT_EQ(result, std::strong_ordering::greater);
}

TEST(StringTest, OperatorOutput_Text_WritesInQuotes) {
	String text("abc");
	std::ostringstream out;

	out << text;

	EXPECT_EQ(out.str(), "\"abc\"");
}

TEST(StringTest, OperatorOutput_Empty_WritesTwoQuotes) {
	String text;
	std::ostringstream out;

	out << text;

	EXPECT_EQ(out.str(), "\"\"");
}

TEST(StringTest, OperatorOutput_TextWithQuote_WritesQuoteAsIs) {
	String text("say \"hi\"");
	std::ostringstream out;

	out << text;

	EXPECT_EQ(out.str(), "\"say \"hi\"\"");
}

TEST(StringTest, OperatorInput_QuotedText_ReadsText) {
	std::istringstream in("\"abc\"");
	String text;

	in >> text;

	EXPECT_EQ(text.GetValue(), "abc");
}

TEST(StringTest, OperatorInput_TextWithSpaces_ReadsWholeText) {
	std::istringstream in("  \"a b\"");
	String text;

	in >> text;

	EXPECT_EQ(text.GetValue(), "a b");
}

TEST(StringTest, OperatorInput_EmptyQuotes_ReadsEmptyText) {
	std::istringstream in("\"\"");
	String text("old");

	in >> text;

	EXPECT_EQ(text.GetValue(), "");
}

TEST(StringTest, OperatorInput_DoubledQuotes_ReadsSingleQuote) {
	std::istringstream in("\"say \"\"hi\"\"\"");
	String text;

	in >> text;

	EXPECT_EQ(text.GetValue(), "say \"hi\"");
}

TEST(StringTest, OperatorInput_Backslash_KeepsBackslash) {
	std::istringstream in("\"a\\nb\"");
	String text;

	in >> text;

	EXPECT_EQ(text.GetValue(), "a\\nb");
}

TEST(StringTest, OperatorInput_UnclosedQuote_SetsFailState) {
	std::istringstream in("\"abc");
	String text;

	in >> text;

	EXPECT_TRUE(in.fail());
}

TEST(StringTest, OperatorInput_NoOpeningQuote_SetsFailState) {
	std::istringstream in("abc");
	String text;

	in >> text;

	EXPECT_TRUE(in.fail());
}

TEST(StringTest, OperatorInput_FailedRead_KeepsPreviousValue) {
	std::istringstream in("\"abc");
	String text("old");

	in >> text;

	EXPECT_EQ(text.GetValue(), "old");
}

TEST(StringTest, OperatorInput_CopyOfString_KeepsCopyUnchanged) {
	std::istringstream in("\"new\"");
	String text("old");
	String copy = text;

	in >> text;

	EXPECT_EQ(copy.GetValue(), "old");
}
