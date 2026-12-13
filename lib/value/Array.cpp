#include "Array.hpp"

#include <istream>
#include <ostream>
#include <utility>

#include "Value.hpp"
#include "error/IndexOutOfBounds.hpp"
#include "operation/ReadOperation.hpp"
#include "operation/WriteOperation.hpp"

Array::Array()
: value_(std::make_shared<std::vector<Value>>()) { }

Array::Array(std::vector<Value> value)
: value_(std::make_shared<std::vector<Value>>(std::move(value))) { }

Value& Array::operator[](const Int& index) const {
	if (index < Int(0) || index >= Int(Size())) {
		throw IndexOutOfBounds(index.GetValue(), Size());
	}

	return (*value_)[index.GetValue()];
}

std::size_t Array::Size() const noexcept {
	return value_->size();
}

const std::vector<Value>& Array::GetValue() const noexcept {
	return *value_;
}

std::vector<Value>::const_iterator Array::begin() const noexcept {
	return value_->cbegin();
}

std::vector<Value>::const_iterator Array::end() const noexcept {
	return value_->cend();
}

bool Array::operator==(const Array& other) const noexcept {
	return *value_ == *other.value_;
}

std::ostream& operator<<(std::ostream& out, const Array& other) {
	return WriteOperation().Apply(out, other);
}

std::istream& operator>>(std::istream& in, Array& other) {
	in >> std::ws;
	if (in.peek() != '[') {
		in.setstate(std::ios::failbit);
		return in;
	}

	in.get();
	std::vector<Value> result;
	if (ReadOperation().ReadFields(in, ']', result)) {
		other = Array(std::move(result));
	}
	return in;
}
