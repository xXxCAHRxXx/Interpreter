#pragma once

#include "IInstruction.hpp"
#include "operation/ElemAssignOperation.hpp"

class SetInstruction final : public IInstruction {
public:
    void Execute(IExecutionContext& context) const override;

private:
    ElemAssignOperation operation_;
};
