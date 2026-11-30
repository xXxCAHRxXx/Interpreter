#include "Int.hpp"

#include <istream>
#include <ostream>

#include "error/DivisionByZero.hpp"

Int::Int() noexcept
: value_(0) { }

Int::Int(int32_t value) noexcept
: value_(value) { }

int32_t Int::GetValue() const noexcept {
    return value_;
}

Int Int::operator+(const Int& other) const noexcept {
    return Int(value_ + other.value_);
}

Int Int::operator-(const Int& other) const noexcept {
    return Int(value_ - other.value_);
}

Int Int::operator*(const Int& other) const noexcept {
    return Int(value_ * other.value_);
}

Int Int::operator/(const Int& other) const {
    if (other.value_ == 0) {
        throw DivisionByZero();
    }

    return Int(value_ / other.value_);
}

Int Int::operator%(const Int& other) const {
    if (other.value_ == 0) {
        throw DivisionByZero();
    }

    return Int(value_ % other.value_);
}

std::ostream& operator<<(std::ostream& out, const Int& other) {
    return out << other.GetValue();
}

std::istream& operator>>(std::istream& in, Int& other) {
    in >> std::ws;
    if (in.peek() != '\'') {
        int32_t value = 0;
        if (in >> value) {
            other = Int(value);
        }

        return in;
    }

    in.get();
    int symbol = in.get();
    if (symbol == '\\' && in.peek() == 'n') {
        in.get();
        symbol = '\n';
    } else if (symbol == '\\' && in.peek() == 't') {
        in.get();
        symbol = '\t';
    } else if (symbol == '\'' && in.peek() == '\'') {
        in.get();
    }

    if (in.get() != '\'') {
        in.setstate(std::ios::failbit);

        return in;
    }

    other = Int(symbol);

    return in;
}
