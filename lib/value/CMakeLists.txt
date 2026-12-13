add_library(value
	Int.cpp
	String.cpp
	Array.cpp
	SExpr.cpp
)

target_include_directories(value PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(value PUBLIC operation error)
