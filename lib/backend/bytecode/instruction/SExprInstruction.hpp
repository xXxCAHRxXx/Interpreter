#pragma once

#include <cstddef>
#include <string>

#include "IInstruction.hpp"

class SExprInstruction final : public IInstruction {
public:
	SExprInstruction(std::string name, std::size_t arity);

	void Execute(IExecutionContext& context) const override;

private:
	std::string name_;
	std::size_t arity_;
};
