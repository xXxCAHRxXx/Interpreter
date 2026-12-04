#include "Array.hpp"

#include <istream>
#include <ostream>
#include <string_view>
#include <utility>

#include "Value.hpp"
#include "error/IndexOutOfBounds.hpp"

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
    std::string_view separator;
    out << '[';
    for (const auto& item : other) {
        out << separator;
        other.write_operation_.Apply(out, item);
        separator = ", ";
    }

    return out << ']';
}

std::istream& operator>>(std::istream& in, Array& other) {
    in >> std::ws;
    if (in.peek() != '[') {
        in.setstate(std::ios::failbit);

        return in;
    }

    in.get();
    in >> std::ws;
    if (in.peek() == ']') {
        in.get();
        other = Array();

        return in;
    }

    std::vector<Value> result;
    Value item;
    while (other.read_operation_.Apply(in, item)) {
        result.push_back(item);
        in >> std::ws;
        if (in.peek() == ']') {
            in.get();
            other = Array(std::move(result));

            return in;
        }

        if (in.peek() != ',') {
            break;
        }

        in.get();
    }

    in.setstate(std::ios::failbit);

    return in;
}
