#pragma once

#include <iosfwd>

#include "backend/runtime/io/IOutput.hpp"
#include "operation/WriteOperation.hpp"

class StreamOutput final : public IOutput {
public:
    StreamOutput(std::ostream& out);

    void Write(const Value& value) override;

private:
    std::ostream& out_;
    WriteOperation write_operation_;
};
