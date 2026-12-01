add_library(binary_operator
	arithmetic/Add.cpp
	arithmetic/Sub.cpp
	arithmetic/Mul.cpp
	arithmetic/Div.cpp
	arithmetic/Mod.cpp
	comparison/Eq.cpp
	comparison/Lt.cpp
	logical/And.cpp
	logical/Or.cpp
	registry/BinaryOperatorRegistry.cpp
	registry/factory/BinaryOperatorRegistryFactory.cpp
)

target_include_directories(binary_operator PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(binary_operator PUBLIC value error Microsoft.GSL::GSL)
