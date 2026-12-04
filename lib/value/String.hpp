#pragma once

#include <compare>
#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>

#include "Int.hpp"

class String final {
public:
    class Reference final {
    public:
        Reference(std::shared_ptr<std::string> value, std::size_t pos);

        Reference& operator=(const Int& code);
        Reference& operator=(const Reference& other) = delete;

        explicit operator Int() const;

    private:
        std::shared_ptr<std::string> value_;
        std::size_t pos_;
    };

    String();
    String(std::string value);

    Reference operator[](const Int& index) const;

    std::size_t Size() const noexcept;

    const std::string& GetValue() const noexcept;

    String operator+(const String& other) const;

    bool operator==(const String& other) const noexcept;
    std::strong_ordering operator<=>(const String& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const String& other);
    friend std::istream& operator>>(std::istream& in, String& other);

private:
    std::shared_ptr<std::string> value_;
};
