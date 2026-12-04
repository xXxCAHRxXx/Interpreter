#pragma once

#include <iosfwd>

class Value;

class WriteOperation final {
public:
    std::ostream& Apply(std::ostream& out, const Value& value) const;

private:
    class Rules final {
    public:
        Rules(std::ostream& out);

        template <typename Kind>
        void operator()(const Kind& value) const;

    private:
        std::ostream& out_;
    };
};
