#include "ReadOperation.hpp"

#include <istream>
#include <utility>

#include "value/Value.hpp"

std::istream& ReadOperation::Apply(std::istream& in, Value& value) const {
	in >> std::ws;

	if (in.peek() == '"') {
		return read<String>(in, value);
	}

	if (in.peek() == '[') {
		return read<Array>(in, value);
	}

	const int first = in.peek();
	if (first == '{' || (first >= 'A' && first <= 'Z')) {
		return read<SExpr>(in, value);
	}

	return read<Int>(in, value);
}

bool ReadOperation::ReadFields(std::istream& in, char end, std::vector<Value>& fields) const {
	in >> std::ws;
	if (in.peek() == end) {
		in.get();
		return true;
	}

	Value field;
	while (Apply(in, field)) {
		fields.push_back(std::move(field));
		in >> std::ws;
		const int separator = in.peek();
		if (separator == end) {
			in.get();
			return true;
		}
		if (separator != ',') {
			break;
		}
		in.get();
	}

	in.setstate(std::ios::failbit);
	return false;
}

template <typename Kind>
std::istream& ReadOperation::read(std::istream& in, Value& value) const {
	Kind result;
	if (in >> result) {
		value = result;
	}

	return in;
}
