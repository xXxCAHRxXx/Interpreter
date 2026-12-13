#include "SExpr.hpp"

#include <cctype>
#include <istream>
#include <utility>
#include <vector>

#include "Value.hpp"
#include "operation/ReadOperation.hpp"
#include "operation/WriteOperation.hpp"

namespace {

std::istream& readList(std::istream& in, SExpr& value) {
	in.get();
	std::vector<Value> fields;
	if (ReadOperation().ReadFields(in, '}', fields)) {
		SExpr list;
		for (auto it = fields.rbegin(); it != fields.rend(); ++it) {
			list = SExpr("cons", Array(std::vector<Value>{std::move(*it), std::move(list)}));
		}
		value = std::move(list);
	}
	return in;
}

}

SExpr::SExpr()
: SExpr("nil", Array()) { }

SExpr::SExpr(std::string name, Array fields)
: name_(std::move(name))
, fields_(std::move(fields)) { }

const std::string& SExpr::GetName() const noexcept {
	return name_;
}

const Array& SExpr::GetFields() const noexcept {
	return fields_;
}

std::ostream& operator<<(std::ostream& out, const SExpr& value) {
	return WriteOperation().Apply(out, value);
}

std::istream& operator>>(std::istream& in, SExpr& value) {
	in >> std::ws;
	int next = in.peek();
	if (next == '{') {
		return readList(in, value);
	}
	if (next < 'A' || next > 'Z') {
		in.setstate(std::ios::failbit);
		return in;
	}

	std::string name;
	do {
		name.push_back(static_cast<char>(in.get()));
		next = in.peek();
	} while (std::isalnum(next) || next == '_' || next == '\'');

	while (next == ' ' || next == '\t') {
		in.get();
		next = in.peek();
	}

	std::vector<Value> fields;
	if (next == '(') {
		in.get();
		if (!ReadOperation().ReadFields(in, ')', fields) || fields.empty()) {
			in.setstate(std::ios::failbit);
			return in;
		}
	}
	if (in) {
		value = SExpr(std::move(name), Array(std::move(fields)));
	}
	return in;
}
