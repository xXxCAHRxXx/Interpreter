#pragma once

#include <variant>

#include "Array.hpp"
#include "Int.hpp"
#include "String.hpp"

class Value final : public std::variant<Int, String, Array> {
public:
    using variant::variant;
};
