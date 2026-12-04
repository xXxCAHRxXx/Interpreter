#include "StreamInput.hpp"

#include <istream>

#include "error/InvalidInput.hpp"

StreamInput::StreamInput(std::istream& in)
: in_(in) { }

Value StreamInput::Read() {
    Value value;
    if (!read_operation_.Apply(in_, value)) {
        throw InvalidInput();
    }

    return value;
}
