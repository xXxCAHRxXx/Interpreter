#pragma once

#include <cstdint>

#include "IInstruction.hpp"

class ConstantInstruction final : public IInstruction {
public:
    ConstantInstruction(std::int32_t value);

    void Execute(IExecutionContext& context) const override;

private:
    std::int32_t value_;
};
