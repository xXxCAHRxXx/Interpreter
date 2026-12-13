#pragma once

#include <string>
#include <vector>

#include "IExpr.hpp"

class SExprLiteral final : public IExpr {
public:
	SExprLiteral(std::string name, std::vector<IExprPtr> fields);

	const std::string& GetName() const noexcept;
	const std::vector<IExprPtr>& GetFields() const noexcept;

	void Accept(IExprVisitor& visitor) const override;

private:
	std::string name_;
	std::vector<IExprPtr> fields_;
};
