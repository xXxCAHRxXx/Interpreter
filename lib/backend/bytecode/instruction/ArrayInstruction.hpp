#pragma once

#include <cstddef>

#include "IInstruction.hpp"

class ArrayInstruction final : public IInstruction {
public:
	ArrayInstruction(std::size_t size);

	void Execute(IExecutionContext& context) const override;

private:
	std::size_t size_;
};
