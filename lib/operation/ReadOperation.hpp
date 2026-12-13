#pragma once

#include <iosfwd>
#include <vector>

class Value;

class ReadOperation final {
public:
	std::istream& Apply(std::istream& in, Value& value) const;
	bool ReadFields(std::istream& in, char end, std::vector<Value>& fields) const;

private:
	template <typename Kind>
	std::istream& read(std::istream& in, Value& value) const;
};
