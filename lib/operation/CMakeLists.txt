add_library(operation
	ElemOperation.cpp
	ElemAssignOperation.cpp
	LengthOperation.cpp
	ToBoolOperation.cpp
	ReadOperation.cpp
	WriteOperation.cpp

	binary/arithmetic/Add.cpp
	binary/arithmetic/Sub.cpp
	binary/arithmetic/Mul.cpp
	binary/arithmetic/Div.cpp
	binary/arithmetic/Mod.cpp
	binary/comparison/Eq.cpp
	binary/comparison/Lt.cpp
	binary/logical/And.cpp
	binary/logical/Or.cpp
	binary/registry/BinaryOperatorRegistry.cpp
	binary/registry/factory/BinaryOperatorRegistryFactory.cpp
)

target_include_directories(operation PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(operation PUBLIC value error Microsoft.GSL::GSL)
