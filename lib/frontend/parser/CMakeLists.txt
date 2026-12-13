add_library(parser
	json/JsonParser.cpp
	json/JsonUtils.cpp

	json/statement_parser/JsonStatementParserRegistry.cpp
	json/statement_parser/DoWhileParser.cpp
	json/statement_parser/ElemAssignParser.cpp
	json/statement_parser/IfParser.cpp
	json/statement_parser/ReadParser.cpp
	json/statement_parser/SeqParser.cpp
	json/statement_parser/SkipParser.cpp
	json/statement_parser/VarAssignParser.cpp
	json/statement_parser/WhileParser.cpp
	json/statement_parser/WriteParser.cpp

	json/expression_parser/JsonExpressionParserRegistry.cpp
	json/expression_parser/ArrayLiteralParser.cpp
	json/expression_parser/BinOpParser.cpp
	json/expression_parser/ElemParser.cpp
	json/expression_parser/IntLiteralParser.cpp
	json/expression_parser/LengthParser.cpp
	json/expression_parser/SExprLiteralParser.cpp
	json/expression_parser/StringLiteralParser.cpp
	json/expression_parser/VarParser.cpp

	json/statement_parser/factory/JsonStatementParserRegistryFactory.cpp
	json/expression_parser/factory/JsonExpressionParserRegistryFactory.cpp
)

target_include_directories(parser PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(parser
	PUBLIC ast value error operation nlohmann_json::nlohmann_json Microsoft.GSL::GSL
)
