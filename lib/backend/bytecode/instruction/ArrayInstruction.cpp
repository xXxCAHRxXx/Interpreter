#include "ArrayInstruction.hpp"

#include <utility>
#include <vector>

#include "value/Array.hpp"
#include "value/Value.hpp"

ArrayInstruction::ArrayInstruction(std::size_t size)
: size_(size) { }

void ArrayInstruction::Execute(IExecutionContext& context) const {
    std::vector<Value> elements(size_);
    for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
        *it = context.PopFromStack();
    }

    context.PushToStack(Array(std::move(elements)));
}
