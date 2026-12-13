#pragma once

class Var;
class IntLiteral;
class StringLiteral;
class ArrayLiteral;
class SExprLiteral;
class BinOp;
class Elem;
class Length;

class IExprVisitor {
public:
	IExprVisitor(const IExprVisitor&) = delete;
	IExprVisitor& operator=(const IExprVisitor&) = delete;

	virtual void Visit(const Var& node) = 0;
	virtual void Visit(const IntLiteral& node) = 0;
	virtual void Visit(const StringLiteral& node) = 0;
	virtual void Visit(const ArrayLiteral& node) = 0;
	virtual void Visit(const SExprLiteral& node) = 0;
	virtual void Visit(const BinOp& node) = 0;
	virtual void Visit(const Elem& node) = 0;
	virtual void Visit(const Length& node) = 0;

	virtual ~IExprVisitor() = default;

protected:
	IExprVisitor() = default;
};
