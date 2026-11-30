#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <vector>

#include "Int.hpp"

class Value;

class Array final {
public:
    Array();
    Array(std::vector<Value> value);

    Value& operator[](const Int& index) const;

    std::size_t Size() const noexcept;

    const std::vector<Value>& GetValue() const noexcept;

    std::vector<Value>::const_iterator begin() const noexcept;
    std::vector<Value>::const_iterator end() const noexcept;

    bool operator==(const Array& other) const noexcept;

private:
    std::shared_ptr<std::vector<Value>> value_;
};

std::ostream& operator<<(std::ostream& out, const Array& other);
std::istream& operator>>(std::istream& in, Array& other);
