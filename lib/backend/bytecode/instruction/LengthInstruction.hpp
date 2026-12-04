#pragma once

#include "IInstruction.hpp"
#include "operation/LengthOperation.hpp"

class LengthInstruction final : public IInstruction {
public:
    void Execute(IExecutionContext& context) const override;

private:
    LengthOperation operation_;
};
