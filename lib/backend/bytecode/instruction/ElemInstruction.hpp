#pragma once

#include "IInstruction.hpp"
#include "operation/ElemOperation.hpp"

class ElemInstruction final : public IInstruction {
public:
    void Execute(IExecutionContext& context) const override;

private:
    ElemOperation operation_;
};
