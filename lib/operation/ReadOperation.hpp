#pragma once

#include <iosfwd>

class Value;

class ReadOperation final {
public:
	std::istream& Apply(std::istream& in, Value& value) const;

private:
	template <typename Kind>
	std::istream& read(std::istream& in, Value& value) const;
};
