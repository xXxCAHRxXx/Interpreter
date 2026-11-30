#pragma once

#include <cstdint>
#include <string>

#include "RuntimeError.hpp"

class InvalidCharCode final : public RuntimeError {
public:
	InvalidCharCode(int32_t code)
	: RuntimeError("character code " + std::to_string(code) + " is out of range [0, 255]")
	{ }
};
