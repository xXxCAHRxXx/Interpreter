#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "RuntimeError.hpp"

class IndexOutOfBounds final : public RuntimeError {
public:
	IndexOutOfBounds(int32_t index, std::size_t size)
	: RuntimeError("index " + std::to_string(index) + " is out of bounds [0, " + std::to_string(size) + ")")
	{ }
};
