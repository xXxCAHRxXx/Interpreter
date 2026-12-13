#pragma once

#include <iosfwd>

#include "backend/runtime/io/IInput.hpp"
#include "operation/ReadOperation.hpp"

class StreamInput final : public IInput {
public:
	StreamInput(std::istream& in);

	Value Read() override;

private:
	std::istream& in_;
	ReadOperation read_operation_;
	bool has_read_value_ = false;
};
