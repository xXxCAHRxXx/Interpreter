add_library(ast
	expression/ArrayLiteral.cpp
	expression/BinOp.cpp
	expression/Elem.cpp
	expression/IntLiteral.cpp
	expression/Length.cpp
	expression/SExprLiteral.cpp
	expression/StringLiteral.cpp
	expression/Var.cpp

	statement/Block.cpp
	statement/DoWhile.cpp
	statement/ElemAssign.cpp
	statement/If.cpp
	statement/Read.cpp
	statement/Skip.cpp
	statement/VarAssign.cpp
	statement/While.cpp
	statement/Write.cpp
)

target_include_directories(ast PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(ast PUBLIC value operation Microsoft.GSL::GSL)
