#include <variant>
#include <vector>

#include <gtest/gtest.h>

#include "backend/runtime/environment/Environment.hpp"
#include "error/UndefinedVariable.hpp"
#include "value/Value.hpp"

TEST(EnvironmentTest, Get_StoredVariable_ReturnsValue) {
	Environment environment;
	environment.Set("x", Int(41));

	Value value = environment.Get("x");

	EXPECT_EQ(value, Value(Int(41)));
}

TEST(EnvironmentTest, Get_UndefinedVariable_ThrowsUndefinedVariable) {
	Environment environment;

	EXPECT_THROW(environment.Get("missing"), UndefinedVariable);
}

TEST(EnvironmentTest, Get_NameInDifferentCase_ThrowsUndefinedVariable) {
	Environment environment;
	environment.Set("x", Int(1));

	EXPECT_THROW(environment.Get("X"), UndefinedVariable);
}

TEST(EnvironmentTest, Get_ArrayChangedThroughReturnedValue_ChangesStoredArray) {
	Environment environment;
	environment.Set("a", Array(std::vector<Value>{Int(1), Int(2)}));
	Value value = environment.Get("a");

	std::get<Array>(value)[Int(0)] = Int(5);

	EXPECT_EQ(environment.Get("a"), Value(Array(std::vector<Value>{Int(5), Int(2)})));
}

TEST(EnvironmentTest, Set_ExistingVariable_OverwritesValue) {
	Environment environment;
	environment.Set("x", Int(41));

	environment.Set("x", Int(42));

	EXPECT_EQ(environment.Get("x"), Value(Int(42)));
}

TEST(EnvironmentTest, Set_ValueOfOtherKind_ReplacesValue) {
	Environment environment;
	environment.Set("x", Int(41));

	environment.Set("x", String("ab"));

	EXPECT_EQ(environment.Get("x"), Value(String("ab")));
}

TEST(EnvironmentTest, Set_TwoVariables_KeepsBothValues) {
	Environment environment;

	environment.Set("x", Int(1));
	environment.Set("y", Int(2));

	EXPECT_EQ(environment.Get("x"), Value(Int(1)));
	EXPECT_EQ(environment.Get("y"), Value(Int(2)));
}

TEST(EnvironmentTest, Set_EmptyName_StoresValue) {
	Environment environment;

	environment.Set("", Int(7));

	EXPECT_EQ(environment.Get(""), Value(Int(7)));
}
