#include "Value.hpp"

#include <istream>
#include <ostream>

#include "error/TypeMismatch.hpp"

Value::operator bool() const {
    if (!std::holds_alternative<Int>(*this)) {
        throw TypeMismatch("integer value expected");
    }

    return std::get<Int>(*this) != Int(0);
}

std::ostream& operator<<(std::ostream& out, const Value& other) {
    if (std::holds_alternative<Int>(other)) {
        return out << std::get<Int>(other);
    }

    if (std::holds_alternative<String>(other)) {
        return out << std::get<String>(other);
    }

    return out << std::get<Array>(other);
}

std::istream& operator>>(std::istream& in, Value& other) {
    in >> std::ws;
    if (in.peek() == '"') {
        String value;
        if (in >> value) {
            other = value;
        }

        return in;
    }

    if (in.peek() == '[') {
        Array value;
        if (in >> value) {
            other = value;
        }

        return in;
    }

    Int value;
    if (in >> value) {
        other = value;
    }

    return in;
}
