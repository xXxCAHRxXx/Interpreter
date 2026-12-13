#include "Compiler.hpp"

#include <memory>
#include <string>

#include "backend/bytecode/instruction/ArrayInstruction.hpp"
#include "backend/bytecode/instruction/BinaryOperationInstruction.hpp"
#include "backend/bytecode/instruction/ConstantInstruction.hpp"
#include "backend/bytecode/instruction/ElemInstruction.hpp"
#include "backend/bytecode/instruction/JumpInstruction.hpp"
#include "backend/bytecode/instruction/JumpNotZeroInstruction.hpp"
#include "backend/bytecode/instruction/JumpZeroInstruction.hpp"
#include "backend/bytecode/instruction/LengthInstruction.hpp"
#include "backend/bytecode/instruction/LoadInstruction.hpp"
#include "backend/bytecode/instruction/ReadInstruction.hpp"
#include "backend/bytecode/instruction/SExprInstruction.hpp"
#include "backend/bytecode/instruction/SetInstruction.hpp"
#include "backend/bytecode/instruction/StoreInstruction.hpp"
#include "backend/bytecode/instruction/StringInstruction.hpp"
#include "backend/bytecode/instruction/WriteInstruction.hpp"

Compiler::Compiler()
: label_count_(0) { }

ProgramPtr Compiler::Compile(IStmtPtr statement) {
	builder_ = Program::Builder();
	label_count_ = 0;

	statement->Accept(*this);

	return std::make_shared<const Program>(builder_.Build());
}

void Compiler::Visit(const Var& node) {
	builder_.AddInstruction(std::make_shared<LoadInstruction>(node.GetName()));
}

void Compiler::Visit(const Elem& node) {
	node.GetContainer()->Accept(*this);
	node.GetIndex()->Accept(*this);
	builder_.AddInstruction(std::make_shared<ElemInstruction>());
}

void Compiler::Visit(const IntLiteral& node) {
	builder_.AddInstruction(std::make_shared<ConstantInstruction>(node.GetValue()));
}

void Compiler::Visit(const StringLiteral& node) {
	builder_.AddInstruction(std::make_shared<StringInstruction>(node.GetValue()));
}

void Compiler::Visit(const ArrayLiteral& node) {
	for (const auto& element : node.GetElements()) {
		element->Accept(*this);
	}

	builder_.AddInstruction(std::make_shared<ArrayInstruction>(node.GetElements().size()));
}

void Compiler::Visit(const SExprLiteral& node) {
	for (const auto& field : node.GetFields()) {
		field->Accept(*this);
	}

	builder_.AddInstruction(std::make_shared<SExprInstruction>(node.GetName(), node.GetFields().size()));
}

void Compiler::Visit(const BinOp& node) {
	node.GetLhs()->Accept(*this);
	node.GetRhs()->Accept(*this);
	builder_.AddInstruction(std::make_shared<BinaryOperationInstruction>(node.GetOperator()));
}

void Compiler::Visit(const Length& node) {
	node.GetExpr()->Accept(*this);
	builder_.AddInstruction(std::make_shared<LengthInstruction>());
}

void Compiler::Visit(const Skip&) { }

void Compiler::Visit(const VarAssign& node) {
	node.GetValue()->Accept(*this);
	builder_.AddInstruction(std::make_shared<StoreInstruction>(node.GetName()));
}

void Compiler::Visit(const ElemAssign& node) {
	node.GetContainer()->Accept(*this);
	node.GetIndex()->Accept(*this);
	node.GetValue()->Accept(*this);
	builder_.AddInstruction(std::make_shared<SetInstruction>());
}

void Compiler::Visit(const Read& node) {
	builder_.AddInstruction(std::make_shared<ReadInstruction>());
	builder_.AddInstruction(std::make_shared<StoreInstruction>(node.GetName()));
}

void Compiler::Visit(const Write& node) {
	node.GetExpr()->Accept(*this);
	builder_.AddInstruction(std::make_shared<WriteInstruction>());
}

void Compiler::Visit(const If& node) {
	Label else_label = NewLabel();
	Label end_label = NewLabel();

	node.GetCond()->Accept(*this);
	builder_.AddInstruction(std::make_shared<JumpZeroInstruction>(else_label));
	node.GetThenBranch()->Accept(*this);
	builder_.AddInstruction(std::make_shared<JumpInstruction>(end_label));
	builder_.AddLabel(else_label);
	node.GetElseBranch()->Accept(*this);
	builder_.AddLabel(end_label);
}

void Compiler::Visit(const While& node) {
	Label start_label = NewLabel();
	Label end_label = NewLabel();

	builder_.AddLabel(start_label);
	node.GetCond()->Accept(*this);
	builder_.AddInstruction(std::make_shared<JumpZeroInstruction>(end_label));
	node.GetBody()->Accept(*this);
	builder_.AddInstruction(std::make_shared<JumpInstruction>(start_label));
	builder_.AddLabel(end_label);
}

void Compiler::Visit(const DoWhile& node) {
	Label start_label = NewLabel();

	builder_.AddLabel(start_label);
	node.GetBody()->Accept(*this);
	node.GetCond()->Accept(*this);
	builder_.AddInstruction(std::make_shared<JumpNotZeroInstruction>(start_label));
}

void Compiler::Visit(const Block& node) {
	for (const auto& statement : node.GetStatements()) {
		statement->Accept(*this);
	}
}

Label Compiler::NewLabel() {
	return Label("L" + std::to_string(label_count_++));
}
