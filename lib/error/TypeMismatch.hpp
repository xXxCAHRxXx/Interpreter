#pragma once

#include "RuntimeError.hpp"

class TypeMismatch final : public RuntimeError {
public:
	using RuntimeError::RuntimeError;
};
