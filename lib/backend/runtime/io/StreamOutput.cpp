#include "StreamOutput.hpp"

#include <ostream>

StreamOutput::StreamOutput(std::ostream& out)
: out_(out) { }

void StreamOutput::Write(const Value& value) {
    write_operation_.Apply(out_, value) << '\n';
}
