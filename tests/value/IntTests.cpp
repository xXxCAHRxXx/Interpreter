#include <compare>
#include <cstdint>
#include <sstream>

#include <gtest/gtest.h>

#include "error/DivisionByZero.hpp"
#include "value/Int.hpp"

TEST(IntTest, Constructor_Default_HoldsZero) {
	Int number;

	int32_t result = number.GetValue();

	EXPECT_EQ(result, 0);
}

TEST(IntTest, OperatorPlus_TwoPositives_ReturnsSum) {
	Int lhs(7);
	Int rhs(3);

	Int result = lhs + rhs;

	EXPECT_EQ(result, Int(10));
}

TEST(IntTest, OperatorPlus_PositiveAndNegative_ReturnsDifference) {
	Int lhs(7);
	Int rhs(-10);

	Int result = lhs + rhs;

	EXPECT_EQ(result, Int(-3));
}

TEST(IntTest, OperatorPlus_Zero_ReturnsSameNumber) {
	Int lhs(5);
	Int rhs(0);

	Int result = lhs + rhs;

	EXPECT_EQ(result, Int(5));
}

TEST(IntTest, OperatorMinus_LargerLhs_ReturnsPositive) {
	Int lhs(7);
	Int rhs(3);

	Int result = lhs - rhs;

	EXPECT_EQ(result, Int(4));
}

TEST(IntTest, OperatorMinus_SmallerLhs_ReturnsNegative) {
	Int lhs(3);
	Int rhs(7);

	Int result = lhs - rhs;

	EXPECT_EQ(result, Int(-4));
}

TEST(IntTest, OperatorMinus_SameNumbers_ReturnsZero) {
	Int lhs(7);
	Int rhs(7);

	Int result = lhs - rhs;

	EXPECT_EQ(result, Int(0));
}

TEST(IntTest, OperatorMultiply_TwoPositives_ReturnsProduct) {
	Int lhs(7);
	Int rhs(3);

	Int result = lhs * rhs;

	EXPECT_EQ(result, Int(21));
}

TEST(IntTest, OperatorMultiply_NegativeAndPositive_ReturnsNegative) {
	Int lhs(-7);
	Int rhs(3);

	Int result = lhs * rhs;

	EXPECT_EQ(result, Int(-21));
}

TEST(IntTest, OperatorMultiply_ByZero_ReturnsZero) {
	Int lhs(7);
	Int rhs(0);

	Int result = lhs * rhs;

	EXPECT_EQ(result, Int(0));
}

TEST(IntTest, OperatorDivide_ZeroDivisor_ThrowsDivisionByZero) {
	Int lhs(7);
	Int rhs(0);

	EXPECT_THROW(lhs / rhs, DivisionByZero);
}

TEST(IntTest, OperatorDivide_ExactDivision_ReturnsQuotient) {
	Int lhs(21);
	Int rhs(7);

	Int result = lhs / rhs;

	EXPECT_EQ(result, Int(3));
}

TEST(IntTest, OperatorDivide_NotDivisible_TruncatesTowardZero) {
	Int lhs(7);
	Int rhs(2);

	Int result = lhs / rhs;

	EXPECT_EQ(result, Int(3));
}

TEST(IntTest, OperatorDivide_NegativeDividend_TruncatesTowardZero) {
	Int lhs(-7);
	Int rhs(2);

	Int result = lhs / rhs;

	EXPECT_EQ(result, Int(-3));
}

TEST(IntTest, OperatorModulo_ZeroDivisor_ThrowsDivisionByZero) {
	Int lhs(7);
	Int rhs(0);

	EXPECT_THROW(lhs % rhs, DivisionByZero);
}

TEST(IntTest, OperatorModulo_ExactDivision_ReturnsZero) {
	Int lhs(21);
	Int rhs(7);

	Int result = lhs % rhs;

	EXPECT_EQ(result, Int(0));
}

TEST(IntTest, OperatorModulo_NotDivisible_ReturnsRemainder) {
	Int lhs(7);
	Int rhs(3);

	Int result = lhs % rhs;

	EXPECT_EQ(result, Int(1));
}

TEST(IntTest, OperatorModulo_NegativeDividend_KeepsDividendSign) {
	Int lhs(-7);
	Int rhs(2);

	Int result = lhs % rhs;

	EXPECT_EQ(result, Int(-1));
}

TEST(IntTest, OperatorEqual_SameNumbers_ReturnsTrue) {
	Int lhs(3);
	Int rhs(3);

	bool result = lhs == rhs;

	EXPECT_TRUE(result);
}

TEST(IntTest, OperatorEqual_DifferentNumbers_ReturnsFalse) {
	Int lhs(3);
	Int rhs(4);

	bool result = lhs == rhs;

	EXPECT_FALSE(result);
}

TEST(IntTest, OperatorEqual_OppositeSigns_ReturnsFalse) {
	Int lhs(3);
	Int rhs(-3);

	bool result = lhs == rhs;

	EXPECT_FALSE(result);
}

TEST(IntTest, OperatorThreeWay_SmallerLhs_ReturnsLess) {
	Int lhs(-1);
	Int rhs(0);

	std::strong_ordering result = lhs <=> rhs;

	EXPECT_EQ(result, std::strong_ordering::less);
}

TEST(IntTest, OperatorThreeWay_SameNumbers_ReturnsEqual) {
	Int lhs(3);
	Int rhs(3);

	std::strong_ordering result = lhs <=> rhs;

	EXPECT_EQ(result, std::strong_ordering::equal);
}

TEST(IntTest, OperatorThreeWay_LargerLhs_ReturnsGreater) {
	Int lhs(7);
	Int rhs(3);

	std::strong_ordering result = lhs <=> rhs;

	EXPECT_EQ(result, std::strong_ordering::greater);
}

TEST(IntTest, OperatorOutput_Positive_WritesNumber) {
	Int number(42);
	std::ostringstream out;

	out << number;

	EXPECT_EQ(out.str(), "42");
}

TEST(IntTest, OperatorOutput_Negative_WritesMinusSign) {
	Int number(-42);
	std::ostringstream out;

	out << number;

	EXPECT_EQ(out.str(), "-42");
}

TEST(IntTest, OperatorOutput_Zero_WritesZeroDigit) {
	Int number;
	std::ostringstream out;

	out << number;

	EXPECT_EQ(out.str(), "0");
}

TEST(IntTest, OperatorInput_Number_ReadsNumber) {
	std::istringstream in("42");
	Int number;

	in >> number;

	EXPECT_EQ(number, Int(42));
}

TEST(IntTest, OperatorInput_NegativeWithLeadingSpaces_ReadsNumber) {
	std::istringstream in("   -17");
	Int number;

	in >> number;

	EXPECT_EQ(number, Int(-17));
}

TEST(IntTest, OperatorInput_ExplicitPlusSign_ReadsNumber) {
	std::istringstream in("+5");
	Int number;

	in >> number;

	EXPECT_EQ(number, Int(5));
}

TEST(IntTest, OperatorInput_CharacterLiteral_ReadsCharacterCode) {
	std::istringstream in("'a'");
	Int number;

	in >> number;

	EXPECT_EQ(number, Int(97));
}

TEST(IntTest, OperatorInput_NewlineEscape_ReadsNewlineCode) {
	std::istringstream in("'\\n'");
	Int number;

	in >> number;

	EXPECT_EQ(number, Int(10));
}

TEST(IntTest, OperatorInput_TabEscape_ReadsTabCode) {
	std::istringstream in("'\\t'");
	Int number;

	in >> number;

	EXPECT_EQ(number, Int(9));
}

TEST(IntTest, OperatorInput_DoubledQuote_ReadsQuoteCode) {
	std::istringstream in("''''");
	Int number;

	in >> number;

	EXPECT_EQ(number, Int(39));
}

TEST(IntTest, OperatorInput_TwoCharactersInQuotes_SetsFailState) {
	std::istringstream in("'ab'");
	Int number;

	in >> number;

	EXPECT_TRUE(in.fail());
}

TEST(IntTest, OperatorInput_UnclosedCharacterLiteral_SetsFailState) {
	std::istringstream in("'a");
	Int number;

	in >> number;

	EXPECT_TRUE(in.fail());
}

TEST(IntTest, OperatorInput_NotANumber_SetsFailState) {
	std::istringstream in("abc");
	Int number;

	in >> number;

	EXPECT_TRUE(in.fail());
}

TEST(IntTest, OperatorInput_NotANumber_KeepsPreviousValue) {
	std::istringstream in("abc");
	Int number(5);

	in >> number;

	EXPECT_EQ(number, Int(5));
}

TEST(IntTest, OperatorInput_OutOfRangeNumber_SetsFailState) {
	std::istringstream in("2147483648");
	Int number;

	in >> number;

	EXPECT_TRUE(in.fail());
}

TEST(IntTest, OperatorInput_EmptyStream_SetsFailState) {
	std::istringstream in("");
	Int number;

	in >> number;

	EXPECT_TRUE(in.fail());
}
