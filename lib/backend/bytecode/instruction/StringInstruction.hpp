#pragma once

#include <string>

#include "IInstruction.hpp"

class StringInstruction final : public IInstruction {
public:
	StringInstruction(std::string value);

	void Execute(IExecutionContext& context) const override;

private:
	std::string value_;
};
