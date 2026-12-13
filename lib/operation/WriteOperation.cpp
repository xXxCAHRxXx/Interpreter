#include "WriteOperation.hpp"

#include <ostream>
#include <string_view>
#include <unordered_set>
#include <variant>
#include <vector>

#include "error/RuntimeError.hpp"
#include "value/Value.hpp"

namespace {

bool isCons(const SExpr& value) {
	return value.GetName() == "cons" && value.GetFields().Size() == 2;
}

bool isNil(const SExpr& value) {
	return value.GetName() == "nil" && value.GetFields().Size() == 0;
}

class Writer final {
public:
	Writer(std::ostream& out)
	: out_(out) { }

	void Write(const Value& value) {
		std::visit(*this, value);
	}

	template <typename Kind>
	void operator()(const Kind& value) {
		out_ << value;
	}

	void operator()(const Array& value) {
		writeFields(value, '[', ']');
	}

	void operator()(const SExpr& value) {
		if (isCons(value) || isNil(value)) {
			writeList(value);
		} else {
			out_ << value.GetName();
			if (value.GetFields().Size() != 0) {
				out_ << ' ';
				writeFields(value.GetFields(), '(', ')');
			}
		}
	}

private:
	using Fields = std::vector<Value>;

	void enter(const Fields& fields) {
		if (!active_.insert(&fields).second) {
			throw RuntimeError("write: cyclic value");
		}
	}

	void writeField(const Value& value, std::string_view& separator) {
		out_ << separator;
		Write(value);
		separator = ", ";
	}

	void writeFields(const Array& array, char open, char close) {
		const Fields& fields = array.GetValue();
		enter(fields);
		out_ << open;
		std::string_view separator;
		for (const Value& field : fields) {
			writeField(field, separator);
		}
		out_ << close;
		active_.erase(&fields);
	}

	void writeList(const SExpr& list) {
		std::vector<const Fields*> cells;
		const SExpr* current = &list;
		std::string_view separator;
		out_ << '{';
		while (current && isCons(*current)) {
			const Fields& fields = current->GetFields().GetValue();
			enter(fields);
			cells.push_back(&fields);
			writeField(fields[0], separator);
			current = std::get_if<SExpr>(&fields[1]);
		}

		if (!current || !isNil(*current)) {
			throw RuntimeError("non-wellformed list encountered");
		}
		out_ << '}';
		for (const Fields* fields : cells) {
			active_.erase(fields);
		}
	}

	std::ostream& out_;
	std::unordered_set<const Fields*> active_;
};

}

std::ostream& WriteOperation::Apply(std::ostream& out, const Value& value) const {
	Writer(out).Write(value);
	return out;
}
