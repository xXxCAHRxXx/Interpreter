#include <memory>
#include <sstream>

#include <gtest/gtest.h>

#include "backend/bytecode/instruction/ArrayInstruction.hpp"
#include "backend/bytecode/instruction/BinaryOperationInstruction.hpp"
#include "backend/bytecode/instruction/ConstantInstruction.hpp"
#include "backend/bytecode/instruction/JumpInstruction.hpp"
#include "backend/bytecode/instruction/JumpNotZeroInstruction.hpp"
#include "backend/bytecode/instruction/Label.hpp"
#include "backend/bytecode/instruction/LoadInstruction.hpp"
#include "backend/bytecode/instruction/ReadInstruction.hpp"
#include "backend/bytecode/instruction/SetInstruction.hpp"
#include "backend/bytecode/instruction/StoreInstruction.hpp"
#include "backend/bytecode/instruction/StringInstruction.hpp"
#include "backend/bytecode/instruction/WriteInstruction.hpp"
#include "backend/bytecode/machine/Machine.hpp"
#include "backend/bytecode/program/Program.hpp"
#include "backend/runtime/environment/Environment.hpp"
#include "backend/runtime/io/StreamInput.hpp"
#include "backend/runtime/io/StreamOutput.hpp"
#include "error/LogicError.hpp"
#include "error/StackUnderflow.hpp"
#include "operation/binary/arithmetic/Sub.hpp"
#include "value/Value.hpp"

class MachineTest : public ::testing::Test {
protected:
	MachineTest()
	: values(std::make_shared<Environment>())
	, machine(values, std::make_shared<StreamInput>(input), std::make_shared<StreamOutput>(output)) { }

	std::istringstream input;
	std::ostringstream output;
	IValueStorePtr values;
	Machine machine;
};

TEST_F(MachineTest, Execute_EmptyProgram_WritesNothing) {
	auto program = std::make_shared<const Program>(Program::Builder().Build());

	machine.Execute(program);

	EXPECT_EQ(output.str(), "");
}

TEST_F(MachineTest, Execute_ConstantAndWrite_WritesConstant) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(42))
	    .AddInstruction(std::make_shared<WriteInstruction>());
	auto program = std::make_shared<const Program>(builder.Build());

	machine.Execute(program);

	EXPECT_EQ(output.str(), "42\n");
}

TEST_F(MachineTest, Execute_ReadStoreLoadWrite_EchoesInput) {
	input.str("\"ab\"");
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ReadInstruction>())
	    .AddInstruction(std::make_shared<StoreInstruction>("x"))
	    .AddInstruction(std::make_shared<LoadInstruction>("x"))
	    .AddInstruction(std::make_shared<WriteInstruction>());
	auto program = std::make_shared<const Program>(builder.Build());

	machine.Execute(program);

	EXPECT_EQ(output.str(), "\"ab\"\n");
	EXPECT_EQ(values->Get("x"), Value(String("ab")));
}

TEST_F(MachineTest, Execute_SetElementOfStoredArray_WritesChangedArray) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(1))
	    .AddInstruction(std::make_shared<StringInstruction>("ab"))
	    .AddInstruction(std::make_shared<ArrayInstruction>(2))
	    .AddInstruction(std::make_shared<StoreInstruction>("a"))
	    .AddInstruction(std::make_shared<LoadInstruction>("a"))
	    .AddInstruction(std::make_shared<ConstantInstruction>(0))
	    .AddInstruction(std::make_shared<ConstantInstruction>(9))
	    .AddInstruction(std::make_shared<SetInstruction>())
	    .AddInstruction(std::make_shared<LoadInstruction>("a"))
	    .AddInstruction(std::make_shared<WriteInstruction>());
	auto program = std::make_shared<const Program>(builder.Build());

	machine.Execute(program);

	EXPECT_EQ(output.str(), "[9, \"ab\"]\n");
}

TEST_F(MachineTest, Execute_JumpOverInstructions_SkipsThem) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<JumpInstruction>(Label("skip")))
	    .AddInstruction(std::make_shared<ConstantInstruction>(1))
	    .AddInstruction(std::make_shared<WriteInstruction>())
	    .AddLabel(Label("skip"))
	    .AddInstruction(std::make_shared<ConstantInstruction>(2))
	    .AddInstruction(std::make_shared<WriteInstruction>());
	auto program = std::make_shared<const Program>(builder.Build());

	machine.Execute(program);

	EXPECT_EQ(output.str(), "2\n");
}

TEST_F(MachineTest, Execute_JumpToEnd_StopsExecution) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<JumpInstruction>(Label("end")))
	    .AddInstruction(std::make_shared<ConstantInstruction>(1))
	    .AddInstruction(std::make_shared<WriteInstruction>())
	    .AddLabel(Label("end"));
	auto program = std::make_shared<const Program>(builder.Build());

	machine.Execute(program);

	EXPECT_EQ(output.str(), "");
}

TEST_F(MachineTest, Execute_CountdownLoop_WritesEveryIteration) {
	values->Set("n", Int(3));
	Program::Builder builder;
	builder.AddLabel(Label("loop"))
	    .AddInstruction(std::make_shared<LoadInstruction>("n"))
	    .AddInstruction(std::make_shared<WriteInstruction>())
	    .AddInstruction(std::make_shared<LoadInstruction>("n"))
	    .AddInstruction(std::make_shared<ConstantInstruction>(1))
	    .AddInstruction(std::make_shared<BinaryOperationInstruction>(std::make_shared<Sub>()))
	    .AddInstruction(std::make_shared<StoreInstruction>("n"))
	    .AddInstruction(std::make_shared<LoadInstruction>("n"))
	    .AddInstruction(std::make_shared<JumpNotZeroInstruction>(Label("loop")));
	auto program = std::make_shared<const Program>(builder.Build());

	machine.Execute(program);

	EXPECT_EQ(output.str(), "3\n2\n1\n");
}

TEST_F(MachineTest, Execute_SameProgramTwice_StartsFromBeginningEachTime) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<ConstantInstruction>(7))
	    .AddInstruction(std::make_shared<WriteInstruction>());
	auto program = std::make_shared<const Program>(builder.Build());

	machine.Execute(program);
	machine.Execute(program);

	EXPECT_EQ(output.str(), "7\n7\n");
}

TEST_F(MachineTest, Execute_ProgramAfterOneLeavingValue_StartsWithEmptyStack) {
	Program::Builder first;
	first.AddInstruction(std::make_shared<ConstantInstruction>(7));
	Program::Builder second;
	second.AddInstruction(std::make_shared<WriteInstruction>());
	machine.Execute(std::make_shared<const Program>(first.Build()));

	EXPECT_THROW(machine.Execute(std::make_shared<const Program>(second.Build())), StackUnderflow);
}

TEST_F(MachineTest, Execute_WriteWithEmptyStack_ThrowsStackUnderflow) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<WriteInstruction>());
	auto program = std::make_shared<const Program>(builder.Build());

	EXPECT_THROW(machine.Execute(program), StackUnderflow);
}

TEST_F(MachineTest, Execute_JumpToUnknownLabel_ThrowsLogicError) {
	Program::Builder builder;
	builder.AddInstruction(std::make_shared<JumpInstruction>(Label("missing")));
	auto program = std::make_shared<const Program>(builder.Build());

	EXPECT_THROW(machine.Execute(program), LogicError);
}
