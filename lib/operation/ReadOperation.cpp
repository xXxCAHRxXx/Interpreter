#include "ReadOperation.hpp"

#include <istream>

#include "value/Value.hpp"

std::istream& ReadOperation::Apply(std::istream& in, Value& value) const {
	in >> std::ws;

	if (in.peek() == '"') {
		return read<String>(in, value);
	}

	if (in.peek() == '[') {
		return read<Array>(in, value);
	}

	return read<Int>(in, value);
}

template <typename Kind>
std::istream& ReadOperation::read(std::istream& in, Value& value) const {
	Kind result;
	if (in >> result) {
		value = result;
	}

	return in;
}
