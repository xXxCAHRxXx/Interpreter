#include "StreamInput.hpp"

#include <istream>

#include "error/InvalidInput.hpp"

StreamInput::StreamInput(std::istream& in)
: in_(in) { }

Value StreamInput::Read() {
	if (has_read_value_ && (in_ >> std::ws).peek() == ',') {
		in_.get();
	}

	Value value;
	if (!read_operation_.Apply(in_, value)) {
		throw InvalidInput();
	}

	has_read_value_ = true;
	return value;
}
