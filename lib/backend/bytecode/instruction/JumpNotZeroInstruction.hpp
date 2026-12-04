#pragma once

#include "IInstruction.hpp"
#include "Label.hpp"
#include "operation/ToBoolOperation.hpp"

class JumpNotZeroInstruction final : public IInstruction {
public:
    JumpNotZeroInstruction(Label label);

    void Execute(IExecutionContext& context) const override;

private:
    Label label_;
    ToBoolOperation to_bool_operation_;
};
