#include "SExprInstruction.hpp"

#include <utility>
#include <vector>

#include "value/Value.hpp"

SExprInstruction::SExprInstruction(std::string name, std::size_t arity)
: name_(std::move(name))
, arity_(arity) { }

void SExprInstruction::Execute(IExecutionContext& context) const {
	std::vector<Value> fields(arity_);
	for (auto it = fields.rbegin(); it != fields.rend(); ++it) {
		*it = context.PopFromStack();
	}

	context.PushToStack(SExpr(name_, Array(std::move(fields))));
}
