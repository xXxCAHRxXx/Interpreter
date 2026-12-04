#include "String.hpp"

#include <istream>
#include <ostream>
#include <utility>

#include "error/IndexOutOfBounds.hpp"
#include "error/InvalidCharCode.hpp"

String::Reference::Reference(std::shared_ptr<std::string> value, std::size_t pos)
: value_(std::move(value))
, pos_(pos) { }

String::Reference& String::Reference::operator=(const Int& code) {
    if (code < Int(0) || code > Int(255)) {
        throw InvalidCharCode(code.GetValue());
    }

    (*value_)[pos_] = code.GetValue();

    return *this;
}

String::Reference::operator Int() const {
    unsigned char symbol = (*value_)[pos_];

    return Int(symbol);
}

String::String()
: value_(std::make_shared<std::string>()) { }

String::String(std::string value)
: value_(std::make_shared<std::string>(std::move(value))) { }

String::Reference String::operator[](const Int& index) const {
    if (index < Int(0) || index >= Int(Size())) {
        throw IndexOutOfBounds(index.GetValue(), Size());
    }

    return Reference(value_, index.GetValue());
}

std::size_t String::Size() const noexcept {
    return value_->size();
}

const std::string& String::GetValue() const noexcept {
    return *value_;
}

String String::operator+(const String& other) const {
    return String(*value_ + *other.value_);
}

bool String::operator==(const String& other) const noexcept {
    return *value_ == *other.value_;
}

std::strong_ordering String::operator<=>(const String& other) const noexcept {
    return *value_ <=> *other.value_;
}

std::ostream& operator<<(std::ostream& out, const String& other) {
    return out << '"' << *other.value_ << '"';
}

std::istream& operator>>(std::istream& in, String& other) {
    in >> std::ws;
    if (in.peek() != '"') {
        in.setstate(std::ios::failbit);

        return in;
    }

    in.get();
    std::string result;
    std::string part;
    while (std::getline(in, part, '"') && !in.eof()) {
        result += part;
        if (in.peek() != '"') {
            other = String(std::move(result));

            return in;
        }

        in.get();
        result += '"';
    }

    in.setstate(std::ios::failbit);

    return in;
}
