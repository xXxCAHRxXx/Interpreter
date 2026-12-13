#pragma once

#include <iosfwd>

class Value;

class WriteOperation final {
public:
	std::ostream& Apply(std::ostream& out, const Value& value) const;
};
