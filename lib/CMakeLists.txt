add_subdirectory(error)
add_subdirectory(value)
add_subdirectory(operation)
add_subdirectory(frontend)
add_subdirectory(backend)
add_subdirectory(interpreter)

add_library(lib INTERFACE)
target_link_libraries(lib INTERFACE
	error
	value
	operation
	ast
	parser
	runtime
	tree
	bytecode
	interpreter_lib
)
