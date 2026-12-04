#include <memory>
#include <sstream>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "backend/bytecode/instruction/ConstantInstruction.hpp"
#include "backend/bytecode/instruction/Label.hpp"
#include "backend/bytecode/machine/ExecutionContext.hpp"
#include "backend/bytecode/program/Program.hpp"
#include "backend/runtime/environment/Environment.hpp"
#include "backend/runtime/io/StreamInput.hpp"
#include "backend/runtime/io/StreamOutput.hpp"
#include "error/InvalidInput.hpp"
#include "error/LogicError.hpp"
#include "error/StackUnderflow.hpp"
#include "error/UndefinedVariable.hpp"
#include "value/Value.hpp"

class ExecutionContextTest : public ::testing::Test {
protected:
	ExecutionContextTest()
	: values(std::make_shared<Environment>()) { }

	ExecutionContext CreateContext(ProgramPtr program) {
		return ExecutionContext(std::move(program),
		                        values,
		                        std::make_shared<StreamInput>(input),
		                        std::make_shared<StreamOutput>(output));
	}

	std::istringstream input;
	std::ostringstream output;
	IValueStorePtr values;
};

TEST_F(ExecutionContextTest, HasNext_EmptyProgram_ReturnsFalse) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));

	bool result = context.HasNext();

	EXPECT_FALSE(result);
}

TEST_F(ExecutionContextTest, HasNext_NotStartedProgram_ReturnsTrue) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(1));
	ExecutionContext context = CreateContext(std::make_shared<const Program>(builder.Build()));

	bool result = context.HasNext();

	EXPECT_TRUE(result);
}

TEST_F(ExecutionContextTest, HasNext_AfterLastInstruction_ReturnsFalse) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(1));
	ExecutionContext context = CreateContext(std::make_shared<const Program>(builder.Build()));
	context.Next();

	bool result = context.HasNext();

	EXPECT_FALSE(result);
}

TEST_F(ExecutionContextTest, Next_TwoInstructions_ReturnsThemInProgramOrder) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(1))
	    .AddInstruction(std::make_shared<ConstantInstruction>(2));
	ExecutionContext context = CreateContext(std::make_shared<const Program>(builder.Build()));

	context.Next()->Execute(context);
	context.Next()->Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(2)));
	EXPECT_EQ(context.PopFromStack(), Value(Int(1)));
}

TEST_F(ExecutionContextTest, PopFromStack_EmptyStack_ThrowsStackUnderflow) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));

	EXPECT_THROW(context.PopFromStack(), StackUnderflow);
}

TEST_F(ExecutionContextTest, PopFromStack_AfterPush_ReturnsPushedValue) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));
	context.PushToStack(Int(5));

	Value value = context.PopFromStack();

	EXPECT_EQ(value, Value(Int(5)));
}

TEST_F(ExecutionContextTest, PopFromStack_SeveralPushes_ReturnsValuesInReverseOrder) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));
	context.PushToStack(Int(1));
	context.PushToStack(String("ab"));
	context.PushToStack(Array(std::vector<Value>{Int(2)}));

	Value first = context.PopFromStack();
	Value second = context.PopFromStack();
	Value third = context.PopFromStack();

	EXPECT_EQ(first, Value(Array(std::vector<Value>{Int(2)})));
	EXPECT_EQ(second, Value(String("ab")));
	EXPECT_EQ(third, Value(Int(1)));
}

TEST_F(ExecutionContextTest, PopFromStack_MorePopsThanPushes_ThrowsStackUnderflow) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));
	context.PushToStack(Int(1));
	context.PopFromStack();

	EXPECT_THROW(context.PopFromStack(), StackUnderflow);
}

TEST_F(ExecutionContextTest, LoadVariable_StoredVariable_ReturnsValue) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));
	context.StoreVariable("x", Int(9));

	Value value = context.LoadVariable("x");

	EXPECT_EQ(value, Value(Int(9)));
}

TEST_F(ExecutionContextTest, LoadVariable_UndefinedVariable_ThrowsUndefinedVariable) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));

	EXPECT_THROW(context.LoadVariable("x"), UndefinedVariable);
}

TEST_F(ExecutionContextTest, StoreVariable_ExistingVariable_OverwritesValue) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));
	context.StoreVariable("x", Int(1));

	context.StoreVariable("x", String("ab"));

	EXPECT_EQ(values->Get("x"), Value(String("ab")));
}

TEST_F(ExecutionContextTest, ReadInput_AvailableValue_ReturnsValue) {
	input.str("\"ab\"");
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));

	Value value = context.ReadInput();

	EXPECT_EQ(value, Value(String("ab")));
}

TEST_F(ExecutionContextTest, ReadInput_EmptyInput_ThrowsInvalidInput) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));

	EXPECT_THROW(context.ReadInput(), InvalidInput);
}

TEST_F(ExecutionContextTest, WriteOutput_Value_WritesValueToOutput) {
	ExecutionContext context = CreateContext(std::make_shared<const Program>(Program::Builder().Build()));

	context.WriteOutput(Array(std::vector<Value>{Int(7)}));

	EXPECT_EQ(output.str(), "[7]\n");
}

TEST_F(ExecutionContextTest, Jump_UnknownLabel_ThrowsLogicError) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(1));
	ExecutionContext context = CreateContext(std::make_shared<const Program>(builder.Build()));

	EXPECT_THROW(context.Jump(Label("missing")), LogicError);
}

TEST_F(ExecutionContextTest, Jump_LabelAfterLastInstruction_FinishesProgram) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(1)).AddLabel(Label("end"));
	ExecutionContext context = CreateContext(std::make_shared<const Program>(builder.Build()));

	context.Jump(Label("end"));

	EXPECT_FALSE(context.HasNext());
}

TEST_F(ExecutionContextTest, Jump_BackwardLabel_ContinuesFromLabel) {
	Program::Builder builder;
	builder.AddLabel(Label("start")).AddInstruction(std::make_shared<ConstantInstruction>(7));
	ExecutionContext context = CreateContext(std::make_shared<const Program>(builder.Build()));
	context.Next();

	context.Jump(Label("start"));

	ASSERT_TRUE(context.HasNext());
	context.Next()->Execute(context);
	EXPECT_EQ(context.PopFromStack(), Value(Int(7)));
}
