#pragma once

#include "IInstruction.hpp"
#include "value/Value.hpp"

class LengthInstruction final : public IInstruction {
public:
    void Execute(IExecutionContext& context) const override;

private:
    struct Rules final {
        Value operator()(const String& container) const;
        Value operator()(const Array& container) const;

        template <typename Container>
        Value operator()(const Container& container) const;
    };
};
