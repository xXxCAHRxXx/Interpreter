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

    friend std::ostream& operator<<(std::ostream& out, const Int& other);
    friend std::istream& operator>>(std::istream& in, Int& other);

private:
    int32_t value_;
};
