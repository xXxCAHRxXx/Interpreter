#include "Block.hpp"

#include "error/LogicError.hpp"
#include "frontend/ast/statement/visitor/IStmtVisitor.hpp"

Block::Block(std::vector<IStmtPtr> statements)
: statements_(std::move(statements)) { }

const std::vector<IStmtPtr>& Block::GetStatements() const noexcept {
	return statements_;
}

void Block::Accept(IStmtVisitor& visitor) const {
	visitor.Visit(*this);
}
