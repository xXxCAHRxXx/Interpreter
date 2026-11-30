#pragma once

#include <compare>
#include <cstdint>
#include <iosfwd>

class Int final {
public:
    Int() noexcept;
    Int(int32_t value) noexcept;

    int32_t GetValue() const noexcept;

    Int operator+(const Int& other) const noexcept;
    Int operator-(const Int& other) const noexcept;
    Int operator*(const Int& other) const noexcept;
    Int operator/(const Int& other) const;
    Int operator%(const Int& other) const;

    bool operator==(const Int& other) const noexcept = default;
    std::strong_ordering operator<=>(const Int& other) const noexcept = default;

private:
    int32_t value_;
};

std::ostream& operator<<(std::ostream& out, const Int& number);
std::istream& operator>>(std::istream& in, Int& number);
