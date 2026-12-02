#include "StatementExecutor.hpp"

#include <utility>
#include <variant>

#include "error/TypeMismatch.hpp"
#include "frontend/ast/statement/Block.hpp"
#include "frontend/ast/statement/DoWhile.hpp"
#include "frontend/ast/statement/ElemAssign.hpp"
#include "frontend/ast/statement/If.hpp"
#include "frontend/ast/statement/Read.hpp"
#include "frontend/ast/statement/Skip.hpp"
#include "frontend/ast/statement/VarAssign.hpp"
#include "frontend/ast/statement/While.hpp"
#include "frontend/ast/statement/Write.hpp"

StatementExecutor::StatementExecutor(IValueStorePtr values,
                                     IExpressionEvaluatorFactoryPtr evaluator_factory,
                                     IInputPtr input,
                                     IOutputPtr output)
: values_(std::move(values))
, evaluator_factory_(std::move(evaluator_factory))
, input_(std::move(input))
, output_(std::move(output)) { }

void StatementExecutor::Execute(IStmtPtr statement) {
    statement->Accept(*this);
}

void StatementExecutor::Visit(const Skip&) { }

void StatementExecutor::Visit(const VarAssign& node) {
    values_->Set(node.GetName(), evaluate(node.GetValue()));
}

void StatementExecutor::Visit(const ElemAssign& node) {
    Value container = evaluate(node.GetContainer());
    Value index = evaluate(node.GetIndex());
    Value value = evaluate(node.GetValue());
    std::visit(ElemAssignRules(), container, index, value);
}

void StatementExecutor::Visit(const Read& node) {
    values_->Set(node.GetName(), input_->Read());
}

void StatementExecutor::Visit(const Write& node) {
    output_->Write(evaluate(node.GetExpr()));
}

void StatementExecutor::Visit(const If& node) {
    if (evaluate(node.GetCond())) {
        Execute(node.GetThenBranch());
    } else {
        Execute(node.GetElseBranch());
    }
}

void StatementExecutor::Visit(const While& node) {
    while (evaluate(node.GetCond())) {
        Execute(node.GetBody());
    }
}

void StatementExecutor::Visit(const DoWhile& node) {
    do {
        Execute(node.GetBody());
    } while (evaluate(node.GetCond()));
}

void StatementExecutor::Visit(const Block& node) {
    for (const auto& statement : node.GetStatements()) {
        Execute(statement);
    }
}

Value StatementExecutor::evaluate(IExprPtr expr) const {
    IExpressionEvaluatorPtr evaluator = evaluator_factory_->Create(values_);

    return evaluator->Evaluate(expr);
}

void StatementExecutor::ElemAssignRules::operator()(const String& container, const Int& index, const Int& value) const {
    container[index] = value;
}

template <typename Element>
void StatementExecutor::ElemAssignRules::operator()(const String&, const Int&, const Element&) const {
    throw TypeMismatch("string element must be an integer");
}

template <typename Element>
void StatementExecutor::ElemAssignRules::operator()(const Array& container,
                                                    const Int& index,
                                                    const Element& value) const {
    container[index] = value;
}

template <typename Container, typename Index, typename Element>
void StatementExecutor::ElemAssignRules::operator()(const Container&, const Index&, const Element&) const {
    throw TypeMismatch("element assignment is applied to incompatible operand types");
}
