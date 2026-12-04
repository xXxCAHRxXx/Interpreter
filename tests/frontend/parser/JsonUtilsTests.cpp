#include <string>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include "error/SyntaxError.hpp"
#include "frontend/parser/json/JsonUtils.hpp"

TEST(JsonUtilsTest, GetField_ExistingKey_ReturnsField) {
	nlohmann::json node = nlohmann::json::parse(R"({"dst": "x", "src": 5})");

	nlohmann::json field = GetField(node, "src");

	EXPECT_EQ(field, nlohmann::json(5));
}

TEST(JsonUtilsTest, GetField_NullValue_ReturnsNullField) {
	nlohmann::json node = nlohmann::json::parse(R"({"src": null})");

	nlohmann::json field = GetField(node, "src");

	EXPECT_TRUE(field.is_null());
}

TEST(JsonUtilsTest, GetField_MissingKey_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"dst": "x"})");

	EXPECT_THROW(GetField(node, "src"), SyntaxError);
}

TEST(JsonUtilsTest, GetField_Array_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse("[1, 2, 3]");

	EXPECT_THROW(GetField(node, "src"), SyntaxError);
}

TEST(JsonUtilsTest, GetField_StringEqualToKey_ThrowsSyntaxError) {
	nlohmann::json node = "src";

	EXPECT_THROW(GetField(node, "src"), SyntaxError);
}

TEST(JsonUtilsTest, GetName_String_ReturnsName) {
	nlohmann::json node = "counter";

	std::string name = GetName(node);

	EXPECT_EQ(name, "counter");
}

TEST(JsonUtilsTest, GetName_EmptyString_ReturnsEmptyName) {
	nlohmann::json node = "";

	std::string name = GetName(node);

	EXPECT_EQ(name, "");
}

TEST(JsonUtilsTest, GetName_Number_ThrowsSyntaxError) {
	nlohmann::json node = 42;

	EXPECT_THROW(GetName(node), SyntaxError);
}

TEST(JsonUtilsTest, GetName_VariableNode_ThrowsSyntaxError) {
	nlohmann::json node = nlohmann::json::parse(R"({"var": "x"})");

	EXPECT_THROW(GetName(node), SyntaxError);
}
