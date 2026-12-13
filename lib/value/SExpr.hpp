#pragma once

#include <iosfwd>
#include <string>

#include "Array.hpp"

class SExpr final {
public:
	SExpr();
	SExpr(std::string name, Array fields);

	const std::string& GetName() const noexcept;
	const Array& GetFields() const noexcept;

	bool operator==(const SExpr& other) const = default;
	friend std::ostream& operator<<(std::ostream& out, const SExpr& value);
	friend std::istream& operator>>(std::istream& in, SExpr& value);

private:
	std::string name_;
	Array fields_;
};
