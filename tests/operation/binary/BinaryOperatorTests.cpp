#include <vector>

#include <gtest/gtest.h>

#include "error/DivisionByZero.hpp"
#include "error/TypeMismatch.hpp"
#include "operation/binary/arithmetic/Add.hpp"
#include "operation/binary/arithmetic/Div.hpp"
#include "operation/binary/arithmetic/Mod.hpp"
#include "operation/binary/arithmetic/Mul.hpp"
#include "operation/binary/arithmetic/Sub.hpp"
#include "operation/binary/combinator/Swapped.hpp"
#include "operation/binary/comparison/Eq.hpp"
#include "operation/binary/comparison/Ge.hpp"
#include "operation/binary/comparison/Gt.hpp"
#include "operation/binary/comparison/Le.hpp"
#include "operation/binary/comparison/Lt.hpp"
#include "operation/binary/comparison/Ne.hpp"
#include "operation/binary/logical/And.hpp"
#include "operation/binary/logical/Negated.hpp"
#include "operation/binary/logical/Or.hpp"
#include "value/Value.hpp"

TEST(AddTest, Apply_TwoInts_ReturnsSum) {
	Add add;

	Value result = add.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(10)));
}

TEST(AddTest, Apply_NegativeRhs_ReturnsDifference) {
	Add add;

	Value result = add.Apply(Int(7), Int(-3));

	EXPECT_EQ(result, Value(Int(4)));
}

TEST(AddTest, Apply_TwoStrings_ReturnsConcatenation) {
	Add add;

	Value result = add.Apply(String("ab"), String("cd"));

	EXPECT_EQ(result, Value(String("abcd")));
}

TEST(AddTest, Apply_IntAndString_PrependsNumber) {
	Add add;

	Value result = add.Apply(Int(12), String("ab"));

	EXPECT_EQ(result, Value(String("12ab")));
}

TEST(AddTest, Apply_StringAndInt_AppendsNumber) {
	Add add;

	Value result = add.Apply(String("ab"), Int(12));

	EXPECT_EQ(result, Value(String("ab12")));
}

TEST(AddTest, Apply_StringAndNegativeInt_AppendsMinusSign) {
	Add add;

	Value result = add.Apply(String("x"), Int(-5));

	EXPECT_EQ(result, Value(String("x-5")));
}

TEST(AddTest, Apply_ArrayAndInt_ThrowsTypeMismatch) {
	Add add;
	Array array(std::vector<Value>{Int(1)});

	EXPECT_THROW(add.Apply(array, Int(1)), TypeMismatch);
}

TEST(AddTest, Apply_TwoArrays_ThrowsTypeMismatch) {
	Add add;
	Array lhs(std::vector<Value>{Int(1)});
	Array rhs(std::vector<Value>{Int(2)});

	EXPECT_THROW(add.Apply(lhs, rhs), TypeMismatch);
}

TEST(SubTest, Apply_LargerLhs_ReturnsPositiveDifference) {
	Sub sub;

	Value result = sub.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(4)));
}

TEST(SubTest, Apply_SmallerLhs_ReturnsNegativeDifference) {
	Sub sub;

	Value result = sub.Apply(Int(3), Int(7));

	EXPECT_EQ(result, Value(Int(-4)));
}

TEST(SubTest, Apply_StringLhs_ThrowsTypeMismatch) {
	Sub sub;

	EXPECT_THROW(sub.Apply(String("ab"), Int(1)), TypeMismatch);
}

TEST(SubTest, Apply_ArrayRhs_ThrowsTypeMismatch) {
	Sub sub;

	EXPECT_THROW(sub.Apply(Int(1), Array()), TypeMismatch);
}

TEST(MulTest, Apply_TwoInts_ReturnsProduct) {
	Mul mul;

	Value result = mul.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(21)));
}

TEST(MulTest, Apply_NegativeAndPositive_ReturnsNegative) {
	Mul mul;

	Value result = mul.Apply(Int(-7), Int(3));

	EXPECT_EQ(result, Value(Int(-21)));
}

TEST(MulTest, Apply_ZeroOperand_ReturnsZero) {
	Mul mul;

	Value result = mul.Apply(Int(0), Int(3));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(MulTest, Apply_StringAndInt_ThrowsTypeMismatch) {
	Mul mul;

	EXPECT_THROW(mul.Apply(String("ab"), Int(2)), TypeMismatch);
}

TEST(DivTest, Apply_ZeroDivisor_ThrowsDivisionByZero) {
	Div div;

	EXPECT_THROW(div.Apply(Int(7), Int(0)), DivisionByZero);
}

TEST(DivTest, Apply_NotDivisible_TruncatesResult) {
	Div div;

	Value result = div.Apply(Int(7), Int(2));

	EXPECT_EQ(result, Value(Int(3)));
}

TEST(DivTest, Apply_NegativeDividend_TruncatesTowardZero) {
	Div div;

	Value result = div.Apply(Int(-7), Int(2));

	EXPECT_EQ(result, Value(Int(-3)));
}

TEST(DivTest, Apply_StringDividend_ThrowsTypeMismatch) {
	Div div;

	EXPECT_THROW(div.Apply(String("ab"), Int(2)), TypeMismatch);
}

TEST(DivTest, Apply_StringDividendAndZeroDivisor_ThrowsTypeMismatch) {
	Div div;

	EXPECT_THROW(div.Apply(String("ab"), Int(0)), TypeMismatch);
}

TEST(ModTest, Apply_ZeroDivisor_ThrowsDivisionByZero) {
	Mod mod;

	EXPECT_THROW(mod.Apply(Int(7), Int(0)), DivisionByZero);
}

TEST(ModTest, Apply_NotDivisible_ReturnsRemainder) {
	Mod mod;

	Value result = mod.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(ModTest, Apply_NegativeDividend_KeepsDividendSign) {
	Mod mod;

	Value result = mod.Apply(Int(-7), Int(3));

	EXPECT_EQ(result, Value(Int(-1)));
}

TEST(ModTest, Apply_ArrayDivisor_ThrowsTypeMismatch) {
	Mod mod;

	EXPECT_THROW(mod.Apply(Int(7), Array()), TypeMismatch);
}

TEST(EqTest, Apply_EqualInts_ReturnsOne) {
	Eq eq;

	Value result = eq.Apply(Int(5), Int(5));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(EqTest, Apply_DifferentInts_ReturnsZero) {
	Eq eq;

	Value result = eq.Apply(Int(5), Int(6));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(EqTest, Apply_EqualStrings_ReturnsOne) {
	Eq eq;

	Value result = eq.Apply(String("ab"), String("ab"));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(EqTest, Apply_DifferentStrings_ReturnsZero) {
	Eq eq;

	Value result = eq.Apply(String("ab"), String("abc"));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(EqTest, Apply_EqualArrays_ReturnsOne) {
	Eq eq;
	Array lhs(std::vector<Value>{Int(1), String("ab")});
	Array rhs(std::vector<Value>{Int(1), String("ab")});

	Value result = eq.Apply(lhs, rhs);

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(EqTest, Apply_ArraysWithDifferentElements_ReturnsZero) {
	Eq eq;
	Array lhs(std::vector<Value>{Int(1), Int(2)});
	Array rhs(std::vector<Value>{Int(1), Int(3)});

	Value result = eq.Apply(lhs, rhs);

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(EqTest, Apply_IntAndStringWithSameText_ReturnsZero) {
	Eq eq;

	Value result = eq.Apply(Int(1), String("1"));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(NeTest, Apply_EqualInts_ReturnsZero) {
	Ne ne;

	Value result = ne.Apply(Int(5), Int(5));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(NeTest, Apply_DifferentInts_ReturnsOne) {
	Ne ne;

	Value result = ne.Apply(Int(5), Int(6));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(NeTest, Apply_EqualStrings_ReturnsZero) {
	Ne ne;

	Value result = ne.Apply(String("ab"), String("ab"));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(NeTest, Apply_DifferentKinds_ReturnsOne) {
	Ne ne;

	Value result = ne.Apply(Int(1), String("1"));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LtTest, Apply_SmallerInt_ReturnsOne) {
	Lt lt;

	Value result = lt.Apply(Int(3), Int(7));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LtTest, Apply_EqualInts_ReturnsZero) {
	Lt lt;

	Value result = lt.Apply(Int(7), Int(7));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(LtTest, Apply_LargerInt_ReturnsZero) {
	Lt lt;

	Value result = lt.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(LtTest, Apply_LexicographicallySmallerString_ReturnsOne) {
	Lt lt;

	Value result = lt.Apply(String("ab"), String("b"));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LtTest, Apply_PrefixString_ReturnsOne) {
	Lt lt;

	Value result = lt.Apply(String("a"), String("ab"));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LtTest, Apply_EqualStrings_ReturnsZero) {
	Lt lt;

	Value result = lt.Apply(String("ab"), String("ab"));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(LtTest, Apply_ShorterArrayWithLargerElements_ReturnsOne) {
	Lt lt;
	Array lhs(std::vector<Value>{Int(9)});
	Array rhs(std::vector<Value>{Int(1), Int(1)});

	Value result = lt.Apply(lhs, rhs);

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LtTest, Apply_SameSizeArrays_ComparesFirstDifferentElement) {
	Lt lt;
	Array lhs(std::vector<Value>{Int(1), Int(2), Int(9)});
	Array rhs(std::vector<Value>{Int(1), Int(3), Int(0)});

	Value result = lt.Apply(lhs, rhs);

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LtTest, Apply_EqualArrays_ReturnsZero) {
	Lt lt;
	Array lhs(std::vector<Value>{Int(1), String("ab")});
	Array rhs(std::vector<Value>{Int(1), String("ab")});

	Value result = lt.Apply(lhs, rhs);

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(LtTest, Apply_EmptyArrays_ReturnsZero) {
	Lt lt;

	Value result = lt.Apply(Array(), Array());

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(LtTest, Apply_NestedArrays_ComparesInnerElements) {
	Lt lt;
	Array lhs(std::vector<Value>{Array(std::vector<Value>{Int(1)})});
	Array rhs(std::vector<Value>{Array(std::vector<Value>{Int(2)})});

	Value result = lt.Apply(lhs, rhs);

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LtTest, Apply_ArraysWithDifferentElementKinds_ThrowsTypeMismatch) {
	Lt lt;
	Array lhs(std::vector<Value>{Int(1)});
	Array rhs(std::vector<Value>{String("1")});

	EXPECT_THROW(lt.Apply(lhs, rhs), TypeMismatch);
}

TEST(LtTest, Apply_IntAndString_ThrowsTypeMismatch) {
	Lt lt;

	EXPECT_THROW(lt.Apply(Int(1), String("1")), TypeMismatch);
}

TEST(GtTest, Apply_LargerInt_ReturnsOne) {
	Gt gt;

	Value result = gt.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(GtTest, Apply_EqualInts_ReturnsZero) {
	Gt gt;

	Value result = gt.Apply(Int(7), Int(7));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(GtTest, Apply_SmallerInt_ReturnsZero) {
	Gt gt;

	Value result = gt.Apply(Int(3), Int(7));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(GtTest, Apply_LexicographicallyLargerString_ReturnsOne) {
	Gt gt;

	Value result = gt.Apply(String("b"), String("ab"));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(GtTest, Apply_StringAndInt_ThrowsTypeMismatch) {
	Gt gt;

	EXPECT_THROW(gt.Apply(String("1"), Int(1)), TypeMismatch);
}

TEST(LeTest, Apply_SmallerInt_ReturnsOne) {
	Le le;

	Value result = le.Apply(Int(3), Int(7));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LeTest, Apply_EqualInts_ReturnsOne) {
	Le le;

	Value result = le.Apply(Int(7), Int(7));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LeTest, Apply_LargerInt_ReturnsZero) {
	Le le;

	Value result = le.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(LeTest, Apply_EqualStrings_ReturnsOne) {
	Le le;

	Value result = le.Apply(String("ab"), String("ab"));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(LeTest, Apply_IntAndArray_ThrowsTypeMismatch) {
	Le le;

	EXPECT_THROW(le.Apply(Int(1), Array()), TypeMismatch);
}

TEST(GeTest, Apply_LargerInt_ReturnsOne) {
	Ge ge;

	Value result = ge.Apply(Int(7), Int(3));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(GeTest, Apply_EqualInts_ReturnsOne) {
	Ge ge;

	Value result = ge.Apply(Int(7), Int(7));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(GeTest, Apply_SmallerInt_ReturnsZero) {
	Ge ge;

	Value result = ge.Apply(Int(3), Int(7));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(GeTest, Apply_EqualArrays_ReturnsOne) {
	Ge ge;
	Array lhs(std::vector<Value>{Int(1), Int(2)});
	Array rhs(std::vector<Value>{Int(1), Int(2)});

	Value result = ge.Apply(lhs, rhs);

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(GeTest, Apply_ArrayAndString_ThrowsTypeMismatch) {
	Ge ge;

	EXPECT_THROW(ge.Apply(Array(), String("")), TypeMismatch);
}

TEST(AndTest, Apply_BothNonZero_ReturnsOne) {
	And conjunction;

	Value result = conjunction.Apply(Int(1), Int(1));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(AndTest, Apply_OneZero_ReturnsZero) {
	And conjunction;

	Value result = conjunction.Apply(Int(1), Int(0));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(AndTest, Apply_NonOneValues_ReturnsOne) {
	And conjunction;

	Value result = conjunction.Apply(Int(2), Int(-3));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(AndTest, Apply_StringOperand_ThrowsTypeMismatch) {
	And conjunction;

	EXPECT_THROW(conjunction.Apply(String("ab"), Int(1)), TypeMismatch);
}

TEST(AndTest, Apply_ZeroAndString_ThrowsTypeMismatch) {
	And conjunction;

	EXPECT_THROW(conjunction.Apply(Int(0), String("ab")), TypeMismatch);
}

TEST(OrTest, Apply_BothZero_ReturnsZero) {
	Or disjunction;

	Value result = disjunction.Apply(Int(0), Int(0));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(OrTest, Apply_OneNonZero_ReturnsOne) {
	Or disjunction;

	Value result = disjunction.Apply(Int(0), Int(1));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(OrTest, Apply_NonOneValue_ReturnsOne) {
	Or disjunction;

	Value result = disjunction.Apply(Int(0), Int(-5));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(OrTest, Apply_ArrayOperand_ThrowsTypeMismatch) {
	Or disjunction;

	EXPECT_THROW(disjunction.Apply(Array(), Int(0)), TypeMismatch);
}

TEST(OrTest, Apply_NonZeroAndString_ThrowsTypeMismatch) {
	Or disjunction;

	EXPECT_THROW(disjunction.Apply(Int(1), String("ab")), TypeMismatch);
}

TEST(SwappedTest, Apply_NonCommutativeOperator_SwapsOperands) {
	Swapped<Sub> swapped;

	Value result = swapped.Apply(Int(10), Int(3));

	EXPECT_EQ(result, Value(Int(-7)));
}

TEST(SwappedTest, Apply_StringConcatenation_SwapsOperands) {
	Swapped<Add> swapped;

	Value result = swapped.Apply(String("ab"), String("cd"));

	EXPECT_EQ(result, Value(String("cdab")));
}

TEST(SwappedTest, Apply_ZeroLhsWithDivision_ThrowsDivisionByZero) {
	Swapped<Div> swapped;

	EXPECT_THROW(swapped.Apply(Int(0), Int(5)), DivisionByZero);
}

TEST(NegatedTest, Apply_TrueInnerResult_ReturnsZero) {
	Negated<Eq> negated;

	Value result = negated.Apply(Int(5), Int(5));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(NegatedTest, Apply_FalseInnerResult_ReturnsOne) {
	Negated<Eq> negated;

	Value result = negated.Apply(Int(5), Int(6));

	EXPECT_EQ(result, Value(Int(1)));
}

TEST(NegatedTest, Apply_NonBooleanInnerResult_ReturnsZero) {
	Negated<Sub> negated;

	Value result = negated.Apply(Int(5), Int(2));

	EXPECT_EQ(result, Value(Int(0)));
}

TEST(NegatedTest, Apply_StringInnerResult_ThrowsTypeMismatch) {
	Negated<Add> negated;

	EXPECT_THROW(negated.Apply(String("ab"), String("cd")), TypeMismatch);
}

TEST(NegatedTest, Apply_InnerOperatorThrows_PropagatesError) {
	Negated<Div> negated;

	EXPECT_THROW(negated.Apply(Int(1), Int(0)), DivisionByZero);
}
