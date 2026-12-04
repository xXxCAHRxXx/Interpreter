#include "WriteOperation.hpp"

#include <ostream>
#include <variant>

#include "value/Value.hpp"

std::ostream& WriteOperation::Apply(std::ostream& out, const Value& value) const {
    std::visit(Rules(out), value);

    return out;
}

WriteOperation::Rules::Rules(std::ostream& out)
: out_(out) { }

template <typename Kind>
void WriteOperation::Rules::operator()(const Kind& value) const {
    out_ << value;
}
