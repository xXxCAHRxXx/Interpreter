#pragma once

#include <iosfwd>
#include <variant>

#include "Array.hpp"
#include "Int.hpp"
#include "String.hpp"

class Value final : public std::variant<Int, String, Array> {
public:
    using variant::variant;

    explicit operator bool() const;
};

std::ostream& operator<<(std::ostream& out, const Value& other);
std::istream& operator>>(std::istream& in, Value& other);
