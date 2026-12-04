#include "BinaryOperatorRegistryFactory.hpp"

#include <memory>

#include "operation/binary/arithmetic/Add.hpp"
#include "operation/binary/arithmetic/Div.hpp"
#include "operation/binary/arithmetic/Mod.hpp"
#include "operation/binary/arithmetic/Mul.hpp"
#include "operation/binary/arithmetic/Sub.hpp"
#include "operation/binary/comparison/Eq.hpp"
#include "operation/binary/comparison/Ge.hpp"
#include "operation/binary/comparison/Gt.hpp"
#include "operation/binary/comparison/Le.hpp"
#include "operation/binary/comparison/Lt.hpp"
#include "operation/binary/comparison/Ne.hpp"
#include "operation/binary/logical/And.hpp"
#include "operation/binary/logical/Or.hpp"

BinaryOperatorRegistry BinaryOperatorRegistryFactory::Create() const {
    BinaryOperatorRegistry::Builder builder;

    builder.Add("+", std::make_shared<Add>())
        .Add("-", std::make_shared<Sub>())
        .Add("*", std::make_shared<Mul>())
        .Add("/", std::make_shared<Div>())
        .Add("%", std::make_shared<Mod>())
        .Add("<", std::make_shared<Lt>())
        .Add("<=", std::make_shared<Le>())
        .Add(">", std::make_shared<Gt>())
        .Add(">=", std::make_shared<Ge>())
        .Add("==", std::make_shared<Eq>())
        .Add("!=", std::make_shared<Ne>())
        .Add("&&", std::make_shared<And>())
        .Add("!!", std::make_shared<Or>());

    return builder.Build();
}
