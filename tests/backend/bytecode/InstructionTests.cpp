#include <memory>
#include <sstream>
#include <variant>
#include <vector>

#include <gtest/gtest.h>

#include "backend/bytecode/instruction/ArrayInstruction.hpp"
#include "backend/bytecode/instruction/BinaryOperationInstruction.hpp"
#include "backend/bytecode/instruction/ConstantInstruction.hpp"
#include "backend/bytecode/instruction/ElemInstruction.hpp"
#include "backend/bytecode/instruction/JumpInstruction.hpp"
#include "backend/bytecode/instruction/JumpNotZeroInstruction.hpp"
#include "backend/bytecode/instruction/JumpZeroInstruction.hpp"
#include "backend/bytecode/instruction/Label.hpp"
#include "backend/bytecode/instruction/LengthInstruction.hpp"
#include "backend/bytecode/instruction/LoadInstruction.hpp"
#include "backend/bytecode/instruction/ReadInstruction.hpp"
#include "backend/bytecode/instruction/SetInstruction.hpp"
#include "backend/bytecode/instruction/StoreInstruction.hpp"
#include "backend/bytecode/instruction/StringInstruction.hpp"
#include "backend/bytecode/instruction/WriteInstruction.hpp"
#include "backend/bytecode/machine/ExecutionContext.hpp"
#include "backend/bytecode/program/Program.hpp"
#include "backend/runtime/environment/Environment.hpp"
#include "backend/runtime/io/StreamInput.hpp"
#include "backend/runtime/io/StreamOutput.hpp"
#include "error/DivisionByZero.hpp"
#include "error/IndexOutOfBounds.hpp"
#include "error/InvalidInput.hpp"
#include "error/LogicError.hpp"
#include "error/StackUnderflow.hpp"
#include "error/TypeMismatch.hpp"
#include "error/UndefinedVariable.hpp"
#include "operation/binary/arithmetic/Div.hpp"
#include "operation/binary/arithmetic/Sub.hpp"
#include "value/Value.hpp"

class InstructionTest : public ::testing::Test {
protected:
	InstructionTest()
	: values(std::make_shared<Environment>())
	, context(CreateProgram(), values, std::make_shared<StreamInput>(input), std::make_shared<StreamOutput>(output)) { }

	static ProgramPtr CreateProgram() {
		Program::Builder builder;
		builder.AddInstruction(std::make_shared<ConstantInstruction>(1))
		    .AddLabel(Label("target"))
		    .AddInstruction(std::make_shared<ConstantInstruction>(2));

		return std::make_shared<const Program>(builder.Build());
	}

	Value ExecuteNextInstruction() {
		context.Next()->Execute(context);

		return context.PopFromStack();
	}

	std::istringstream input;
	std::ostringstream output;
	IValueStorePtr values;
	ExecutionContext context;
};

using ConstantInstructionTest = InstructionTest;
using StringInstructionTest = InstructionTest;
using ArrayInstructionTest = InstructionTest;
using LoadInstructionTest = InstructionTest;
using StoreInstructionTest = InstructionTest;
using ReadInstructionTest = InstructionTest;
using WriteInstructionTest = InstructionTest;
using ElemInstructionTest = InstructionTest;
using LengthInstructionTest = InstructionTest;
using SetInstructionTest = InstructionTest;
using BinaryOperationInstructionTest = InstructionTest;
using JumpInstructionTest = InstructionTest;
using JumpZeroInstructionTest = InstructionTest;
using JumpNotZeroInstructionTest = InstructionTest;

TEST_F(ConstantInstructionTest, Execute_Number_PushesInt) {
	ConstantInstruction instruction(5);

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(5)));
}

TEST_F(ConstantInstructionTest, Execute_Twice_PushesValueTwice) {
	ConstantInstruction instruction(5);

	instruction.Execute(context);
	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(5)));
	EXPECT_EQ(context.PopFromStack(), Value(Int(5)));
}

TEST_F(StringInstructionTest, Execute_Text_PushesString) {
	StringInstruction instruction("ab");

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(String("ab")));
}

TEST_F(StringInstructionTest, Execute_AfterFirstStringChanged_PushesOriginalText) {
	StringInstruction instruction("abc");
	instruction.Execute(context);
	Value first = context.PopFromStack();
	std::get<String>(first)[Int(0)] = Int(120);

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(String("abc")));
}

TEST_F(ArrayInstructionTest, Execute_ZeroSize_PushesEmptyArray) {
	ArrayInstruction instruction(0);

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Array()));
}

TEST_F(ArrayInstructionTest, Execute_ThreeValues_PushesArrayInPushOrder) {
	context.PushToStack(Int(1));
	context.PushToStack(String("ab"));
	context.PushToStack(Array(std::vector<Value>{Int(2)}));
	ArrayInstruction instruction(3);

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(),
	          Value(Array(std::vector<Value>{Int(1), String("ab"), Array(std::vector<Value>{Int(2)})})));
}

TEST_F(ArrayInstructionTest, Execute_MoreValuesThanSize_KeepsLowerValues) {
	context.PushToStack(Int(7));
	context.PushToStack(Int(1));
	context.PushToStack(Int(2));
	ArrayInstruction instruction(2);

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Array(std::vector<Value>{Int(1), Int(2)})));
	EXPECT_EQ(context.PopFromStack(), Value(Int(7)));
}

TEST_F(ArrayInstructionTest, Execute_FewerValuesThanSize_ThrowsStackUnderflow) {
	context.PushToStack(Int(1));
	ArrayInstruction instruction(2);

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(LoadInstructionTest, Execute_DefinedVariable_PushesVariableValue) {
	values->Set("x", Int(9));
	LoadInstruction instruction("x");

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(9)));
}

TEST_F(LoadInstructionTest, Execute_UndefinedVariable_ThrowsUndefinedVariable) {
	LoadInstruction instruction("x");

	EXPECT_THROW(instruction.Execute(context), UndefinedVariable);
}

TEST_F(StoreInstructionTest, Execute_ValueOnStack_StoresVariable) {
	context.PushToStack(String("ab"));
	StoreInstruction instruction("x");

	instruction.Execute(context);

	EXPECT_EQ(values->Get("x"), Value(String("ab")));
}

TEST_F(StoreInstructionTest, Execute_ValueOnStack_PopsValue) {
	context.PushToStack(Int(4));
	StoreInstruction instruction("x");

	instruction.Execute(context);

	EXPECT_THROW(context.PopFromStack(), StackUnderflow);
}

TEST_F(StoreInstructionTest, Execute_EmptyStack_ThrowsStackUnderflow) {
	StoreInstruction instruction("x");

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(ReadInstructionTest, Execute_NumberInput_PushesInt) {
	input.str("42");
	ReadInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(42)));
}

TEST_F(ReadInstructionTest, Execute_ArrayInput_PushesArray) {
	input.str("[1, \"ab\"]");
	ReadInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Array(std::vector<Value>{Int(1), String("ab")})));
}

TEST_F(ReadInstructionTest, Execute_EmptyInput_ThrowsInvalidInput) {
	ReadInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), InvalidInput);
}

TEST_F(WriteInstructionTest, Execute_IntOnStack_WritesNumber) {
	context.PushToStack(Int(7));
	WriteInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(output.str(), "7\n");
}

TEST_F(WriteInstructionTest, Execute_StringOnStack_WritesQuotedText) {
	context.PushToStack(String("ab"));
	WriteInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(output.str(), "\"ab\"\n");
}

TEST_F(WriteInstructionTest, Execute_ValueOnStack_PopsValue) {
	context.PushToStack(Int(7));
	WriteInstruction instruction;

	instruction.Execute(context);

	EXPECT_THROW(context.PopFromStack(), StackUnderflow);
}

TEST_F(WriteInstructionTest, Execute_EmptyStack_ThrowsStackUnderflow) {
	WriteInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(ElemInstructionTest, Execute_ArrayAndIndex_PushesElement) {
	context.PushToStack(Array(std::vector<Value>{Int(10), Int(20)}));
	context.PushToStack(Int(1));
	ElemInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(20)));
}

TEST_F(ElemInstructionTest, Execute_StringAndIndex_PushesCharacterCode) {
	context.PushToStack(String("abc"));
	context.PushToStack(Int(2));
	ElemInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(99)));
}

TEST_F(ElemInstructionTest, Execute_IndexEqualToSize_ThrowsIndexOutOfBounds) {
	context.PushToStack(Array(std::vector<Value>{Int(10), Int(20)}));
	context.PushToStack(Int(2));
	ElemInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), IndexOutOfBounds);
}

TEST_F(ElemInstructionTest, Execute_IntContainer_ThrowsTypeMismatch) {
	context.PushToStack(Int(5));
	context.PushToStack(Int(0));
	ElemInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), TypeMismatch);
}

TEST_F(ElemInstructionTest, Execute_OnlyIndexOnStack_ThrowsStackUnderflow) {
	context.PushToStack(Int(0));
	ElemInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(LengthInstructionTest, Execute_String_PushesCharacterCount) {
	context.PushToStack(String("abc"));
	LengthInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(3)));
}

TEST_F(LengthInstructionTest, Execute_Array_PushesElementCount) {
	context.PushToStack(Array(std::vector<Value>{Int(1), Int(2)}));
	LengthInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(2)));
}

TEST_F(LengthInstructionTest, Execute_Int_ThrowsTypeMismatch) {
	context.PushToStack(Int(5));
	LengthInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), TypeMismatch);
}

TEST_F(LengthInstructionTest, Execute_EmptyStack_ThrowsStackUnderflow) {
	LengthInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(SetInstructionTest, Execute_ArrayIndexAndValue_ChangesArray) {
	Array array(std::vector<Value>{Int(1), Int(2)});
	context.PushToStack(array);
	context.PushToStack(Int(1));
	context.PushToStack(String("ab"));
	SetInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(array, Array(std::vector<Value>{Int(1), String("ab")}));
}

TEST_F(SetInstructionTest, Execute_StringIndexAndCode_ChangesString) {
	String text("abc");
	context.PushToStack(text);
	context.PushToStack(Int(0));
	context.PushToStack(Int(120));
	SetInstruction instruction;

	instruction.Execute(context);

	EXPECT_EQ(text.GetValue(), "xbc");
}

TEST_F(SetInstructionTest, Execute_ThreeOperands_PopsAllOperands) {
	context.PushToStack(Array(std::vector<Value>{Int(1)}));
	context.PushToStack(Int(0));
	context.PushToStack(Int(5));
	SetInstruction instruction;

	instruction.Execute(context);

	EXPECT_THROW(context.PopFromStack(), StackUnderflow);
}

TEST_F(SetInstructionTest, Execute_TwoOperands_ThrowsStackUnderflow) {
	context.PushToStack(Int(0));
	context.PushToStack(Int(5));
	SetInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(SetInstructionTest, Execute_StringIntoString_ThrowsTypeMismatch) {
	context.PushToStack(String("abc"));
	context.PushToStack(Int(0));
	context.PushToStack(String("x"));
	SetInstruction instruction;

	EXPECT_THROW(instruction.Execute(context), TypeMismatch);
}

TEST_F(BinaryOperationInstructionTest, Execute_TwoValues_PushesResultInOperandOrder) {
	context.PushToStack(Int(10));
	context.PushToStack(Int(3));
	BinaryOperationInstruction instruction(std::make_shared<Sub>());

	instruction.Execute(context);

	EXPECT_EQ(context.PopFromStack(), Value(Int(7)));
}

TEST_F(BinaryOperationInstructionTest, Execute_OneValue_ThrowsStackUnderflow) {
	context.PushToStack(Int(10));
	BinaryOperationInstruction instruction(std::make_shared<Sub>());

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(BinaryOperationInstructionTest, Execute_ZeroDivisor_ThrowsDivisionByZero) {
	context.PushToStack(Int(10));
	context.PushToStack(Int(0));
	BinaryOperationInstruction instruction(std::make_shared<Div>());

	EXPECT_THROW(instruction.Execute(context), DivisionByZero);
}

TEST_F(JumpInstructionTest, Execute_KnownLabel_ContinuesFromLabel) {
	JumpInstruction instruction(Label("target"));

	instruction.Execute(context);

	EXPECT_EQ(ExecuteNextInstruction(), Value(Int(2)));
}

TEST_F(JumpInstructionTest, Execute_UnknownLabel_ThrowsLogicError) {
	JumpInstruction instruction(Label("missing"));

	EXPECT_THROW(instruction.Execute(context), LogicError);
}

TEST_F(JumpZeroInstructionTest, Execute_Zero_ContinuesFromLabel) {
	context.PushToStack(Int(0));
	JumpZeroInstruction instruction(Label("target"));

	instruction.Execute(context);

	EXPECT_EQ(ExecuteNextInstruction(), Value(Int(2)));
}

TEST_F(JumpZeroInstructionTest, Execute_NonZero_ContinuesWithNextInstruction) {
	context.PushToStack(Int(1));
	JumpZeroInstruction instruction(Label("target"));

	instruction.Execute(context);

	EXPECT_EQ(ExecuteNextInstruction(), Value(Int(1)));
}

TEST_F(JumpZeroInstructionTest, Execute_Negative_ContinuesWithNextInstruction) {
	context.PushToStack(Int(-1));
	JumpZeroInstruction instruction(Label("target"));

	instruction.Execute(context);

	EXPECT_EQ(ExecuteNextInstruction(), Value(Int(1)));
}

TEST_F(JumpZeroInstructionTest, Execute_String_ThrowsTypeMismatch) {
	context.PushToStack(String(""));
	JumpZeroInstruction instruction(Label("target"));

	EXPECT_THROW(instruction.Execute(context), TypeMismatch);
}

TEST_F(JumpZeroInstructionTest, Execute_EmptyStack_ThrowsStackUnderflow) {
	JumpZeroInstruction instruction(Label("target"));

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}

TEST_F(JumpNotZeroInstructionTest, Execute_NonZero_ContinuesFromLabel) {
	context.PushToStack(Int(5));
	JumpNotZeroInstruction instruction(Label("target"));

	instruction.Execute(context);

	EXPECT_EQ(ExecuteNextInstruction(), Value(Int(2)));
}

TEST_F(JumpNotZeroInstructionTest, Execute_Zero_ContinuesWithNextInstruction) {
	context.PushToStack(Int(0));
	JumpNotZeroInstruction instruction(Label("target"));

	instruction.Execute(context);

	EXPECT_EQ(ExecuteNextInstruction(), Value(Int(1)));
}

TEST_F(JumpNotZeroInstructionTest, Execute_Array_ThrowsTypeMismatch) {
	context.PushToStack(Array());
	JumpNotZeroInstruction instruction(Label("target"));

	EXPECT_THROW(instruction.Execute(context), TypeMismatch);
}

TEST_F(JumpNotZeroInstructionTest, Execute_EmptyStack_ThrowsStackUnderflow) {
	JumpNotZeroInstruction instruction(Label("target"));

	EXPECT_THROW(instruction.Execute(context), StackUnderflow);
}
