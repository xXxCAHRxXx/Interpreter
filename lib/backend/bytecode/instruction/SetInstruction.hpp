#pragma once

#include "IInstruction.hpp"
#include "value/Value.hpp"

class SetInstruction final : public IInstruction {
public:
	void Execute(IExecutionContext& context) const override;

private:
	struct Rules final {
		void operator()(const String& container, const Int& index, const Int& value) const;

		template <typename Element>
		void operator()(const String& container, const Int& index, const Element& value) const;

		template <typename Element>
		void operator()(const Array& container, const Int& index, const Element& value) const;

		template <typename Container, typename Index, typename Element>
		void operator()(const Container& container, const Index& index, const Element& value) const;
	};
};
