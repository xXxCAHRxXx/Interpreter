#pragma once

#include "IInstruction.hpp"
#include "value/Value.hpp"

class ElemInstruction final : public IInstruction {
public:
    void Execute(IExecutionContext& context) const override;

private:
    struct Rules final {
        Value operator()(const String& container, const Int& index) const;
        Value operator()(const Array& container, const Int& index) const;

        template <typename Container, typename Index>
        Value operator()(const Container& container, const Index& index) const;
    };
};
