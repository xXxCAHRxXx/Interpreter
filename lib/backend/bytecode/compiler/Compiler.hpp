#pragma once

#include <cstddef>

#include "ICompiler.hpp"
#include "backend/bytecode/instruction/Label.hpp"
#include "backend/bytecode/program/Program.hpp"
#include "frontend/ast/expression/ArrayLiteral.hpp"
#include "frontend/ast/expression/BinOp.hpp"
#include "frontend/ast/expression/Elem.hpp"
#include "frontend/ast/expression/IntLiteral.hpp"
#include "frontend/ast/expression/Length.hpp"
#include "frontend/ast/expression/SExprLiteral.hpp"
#include "frontend/ast/expression/StringLiteral.hpp"
#include "frontend/ast/expression/Var.hpp"
#include "frontend/ast/expression/visitor/IExprVisitor.hpp"
#include "frontend/ast/statement/Block.hpp"
#include "frontend/ast/statement/DoWhile.hpp"
#include "frontend/ast/statement/ElemAssign.hpp"
#include "frontend/ast/statement/IStmt.hpp"
#include "frontend/ast/statement/If.hpp"
#include "frontend/ast/statement/Read.hpp"
#include "frontend/ast/statement/Skip.hpp"
#include "frontend/ast/statement/VarAssign.hpp"
#include "frontend/ast/statement/While.hpp"
#include "frontend/ast/statement/Write.hpp"
#include "frontend/ast/statement/visitor/IStmtVisitor.hpp"

class Compiler final : public ICompiler, public IExprVisitor, public IStmtVisitor {
public:
	Compiler();

	ProgramPtr Compile(IStmtPtr statement) override;

	void Visit(const Var& node) override;
	void Visit(const Elem& node) override;
	void Visit(const IntLiteral& node) override;
	void Visit(const StringLiteral& node) override;
	void Visit(const ArrayLiteral& node) override;
	void Visit(const SExprLiteral& node) override;
	void Visit(const BinOp& node) override;
	void Visit(const Length& node) override;

	void Visit(const Skip& node) override;
	void Visit(const VarAssign& node) override;
	void Visit(const ElemAssign& node) override;
	void Visit(const Read& node) override;
	void Visit(const Write& node) override;
	void Visit(const If& node) override;
	void Visit(const While& node) override;
	void Visit(const DoWhile& node) override;
	void Visit(const Block& node) override;

private:
	Label NewLabel();

	Program::Builder builder_;
	std::size_t label_count_;
};
